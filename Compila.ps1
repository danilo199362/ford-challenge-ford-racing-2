[CmdletBinding()]param()
$ErrorActionPreference='Stop'
$src=Join-Path $PSScriptRoot 'Sorgenti'
$vswhere=Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if(!$vs){throw 'Servono Visual Studio Build Tools con C++ x86.'}
$vc=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat'
$tmp=Join-Path ([IO.Path]::GetTempPath()) ('FordChallengeBuild-'+[guid]::NewGuid().ToString('N'))
[IO.Directory]::CreateDirectory($tmp) | Out-Null
try{
    $cars=@(Import-Csv "$src/auto.tsv" -Delimiter ([char]9));$tracks=@(Import-Csv "$src/piste.tsv" -Delimiter ([char]9));$races=@(Import-Csv "$src/sfide.tsv" -Delimiter ([char]9))
    $groups=@('','CLASSIC','MODERN','OFFROAD','PERFORMANCE','STOCK','VINTAGE');$themes=@('LIVING_LEGENDS','MOVIE_STARS','SVT','CONCEPT','CUSTOM','OFFROAD','STOCK','HIST','USA','TRUCK','COUPE','WORLD','FOCUSGT','RALLY','SIZE','GT')
    $modes=@('CATCH','DRIVING_SKILLS','ELIMINATION','RACELINE','RACING','SMASH','TIMEATTACK','VERSUS','TURBO','OVERTAKE','RELAY','DRIFT')
    function indexOf($list,$x){$i=[array]::IndexOf($list,$x);if($i -lt 0){throw "Voce non riconosciuta $x"};$i}
    function literal($s){'"'+$s.Replace('\','\\').Replace('"','\"')+'"'}
    $lines=@('static const Car cars[]={')
    foreach($c in $cars){$lines+=('{'+(literal $c.id)+',L'+(literal $c.nome)+','+(literal $c.base)+','+(indexOf $groups $c.classe)+','+(indexOf $themes $c.tema)+'},')}
    $lines+='};','static const Track tracks[]={'
    foreach($t in $tracks){$base=if($t.indice -eq '0'){$t.id}elseif($t.fondo -eq 'OFFROAD'){'DESA'}elseif($t.fondo -eq 'OVAL'){'OVAL2'}else{'BAYA'};$lines+=('{'+(literal $t.id)+',L'+(literal $t.nome)+','+(literal $base)+','+$t.indice+','+[int]($t.fondo -eq 'OFFROAD')+'},')}
    $lines+='};','static const Race races[]={'
    foreach($r in $races){$lines+=('{'+(indexOf $cars.id $r.auto)+','+(indexOf $tracks.id $r.pista)+','+(indexOf $modes $r.modalita)+','+$r.inverso+','+$r.giri+','+$r.avversari+'},')}
    $lines+='};'
    $eventThemes=foreach($r in $races){
        $theme=if($r.tema){$r.tema}else{$cars[(indexOf $cars.id $r.auto)].tema}
        indexOf $themes $theme
    }
    $lines+='static const int eventThemes[]={'+($eventThemes -join ',')+'};'
    if($races.Count -ne 73 -or $cars.Count -ne 59 -or $tracks.Count -ne 30){throw 'Catalogo incompleto'}
    [IO.File]::WriteAllLines((Join-Path $tmp 'catalog.h'),$lines,[Text.UTF8Encoding]::new($true))
    Copy-Item "$src/*.c","$src/*.h" -Destination $tmp
    $batch="@echo off"+[Environment]::NewLine+'call "'+$vc+'" >nul'+[Environment]::NewLine+'if not "%errorlevel%"=="0" exit /b 1'+[Environment]::NewLine+'cl /nologo /utf-8 /O2 /MT /LD /D_CRT_SECURE_NO_WARNINGS Mod.c winmm.lib user32.lib /link /OUT:FordChallenge02.asi /Brepro'+[Environment]::NewLine+'if not "%errorlevel%"=="0" exit /b 1'+[Environment]::NewLine+'cl /nologo /utf-8 /O2 /MT /D_CRT_SECURE_NO_WARNINGS Test.c /link /OUT:Test.exe'+[Environment]::NewLine+'if not "%errorlevel%"=="0" exit /b 1'+[Environment]::NewLine+'Test.exe'+[Environment]::NewLine+'if not "%errorlevel%"=="0" exit /b 1'+[Environment]::NewLine+'cl /nologo /utf-8 /O2 /MT /D_CRT_SECURE_NO_WARNINGS Schede.c /link /OUT:Schede.exe'+[Environment]::NewLine+'if not "%errorlevel%"=="0" exit /b 1'+[Environment]::NewLine+'Schede.exe'
    [IO.File]::WriteAllText((Join-Path $tmp 'build.cmd'),$batch)
    Push-Location $tmp
    try{& '.\build.cmd';if($LASTEXITCODE){throw 'Compilazione o test del modulo falliti.'}}finally{Pop-Location}
    $exe=Join-Path $tmp 'Installa Ford Challenge 0.8.32.exe'
    $csc=Join-Path $env:WINDIR 'Microsoft.NET\Framework\v4.0.30319\csc.exe'
    $installerSource=(Join-Path $src 'Installer.cs')
    $trackSource=Join-Path $src 'piste.tsv'
    $badgeDll=Join-Path $tmp 'BadgeBuilder.exe'
    & $csc /nologo /target:exe "/out:$badgeDll" (Join-Path $src 'BadgeBuilder.cs')
    if($LASTEXITCODE){throw 'Compilazione dei cerchi fallita'}
    & $badgeDll $tmp
    if($LASTEXITCODE){throw 'Generazione dei cerchi fallita'}
    $artResources=@(Get-ChildItem -LiteralPath $tmp -Filter 'F71C*.dxg' | Sort-Object Name | ForEach-Object { "/resource:$($_.FullName),$($_.Name)" })
    if($artResources.Count -ne 9){throw 'Risorse dei temi incomplete'}
    $cardResources=@(Get-ChildItem -LiteralPath $tmp -Filter 'JFC21???.DAT' | Sort-Object Name | ForEach-Object { "/resource:$($_.FullName),$($_.Name)" })
    if($cardResources.Count -ne 3*$races.Count){throw 'Schede gara incomplete'}
    & $csc /nologo /optimize+ /codepage:65001 /target:winexe "/out:$exe" "/resource:$tmp\FordChallenge02.asi,FordChallenge02.asi" "/resource:$trackSource,piste.tsv" @artResources @cardResources $installerSource (Join-Path $src 'Compatibility.cs') (Join-Path $src 'AwardArt.cs') (Join-Path $src 'RewardArt.cs') (Join-Path $src 'TrophyRenderer.cs')
    if($LASTEXITCODE){throw 'Compilazione installer fallita'}
    Copy-Item -LiteralPath $exe -Destination $PSScriptRoot -Force
}finally{
    if((Split-Path $tmp -Parent) -eq ([IO.Path]::GetTempPath().TrimEnd('\')) -and (Split-Path $tmp -Leaf) -match '^FordChallengeBuild-[0-9a-f]{32}$'){Remove-Item -LiteralPath $tmp -Recurse -Force}
}
