using System;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
using System.Collections.Generic;

internal sealed partial class Installer {
    // Read the PE32 exports as data. Never load a selected game module into setup.
    static int Offset(byte[] image, int sections, int count, uint rva, int size)
    {
        if (rva != 0)
        for (int i=0; i<count; i++) {
            int p = sections + i*40;
            uint start = BitConverter.ToUInt32(image,p+12);
            uint length = BitConverter.ToUInt32(image,p+16);
            if (rva < start || (long)rva-start+size > length) continue;
            long file = (long)BitConverter.ToUInt32(image,p+20)+rva-start;
            if (file+size <= image.Length) return (int)file;
        }
        throw new InvalidDataException();
    }

    static bool Exports(byte[] b, string[] names)
    {
        if (b.Length<64 || b[0]!='M' || b[1]!='Z') return false;
        int pe=BitConverter.ToInt32(b,60);
        if (pe<64 || pe>b.Length-128 || BitConverter.ToUInt32(b,pe)!=0x4550 ||
            BitConverter.ToUInt16(b,pe+4)!=0x14c || (BitConverter.ToUInt16(b,pe+22)&0x2000)==0 ||
            BitConverter.ToUInt16(b,pe+24)!=0x10b || BitConverter.ToUInt32(b,pe+116)==0) return false;
        int count=BitConverter.ToUInt16(b,pe+6), opt=BitConverter.ToUInt16(b,pe+20);
        int sections=checked(pe+24+opt);
        if (opt<104 || count<1 || count>96 || sections>b.Length-count*40) return false;
        int dir=Offset(b,sections,count,BitConverter.ToUInt32(b,pe+120),40);
        uint funcs=BitConverter.ToUInt32(b,dir+20), n=BitConverter.ToUInt32(b,dir+24);
        if (n<names.Length || n>65536 || funcs==0 || funcs>65536) return false;
        int address=Offset(b,sections,count,BitConverter.ToUInt32(b,dir+28),(int)funcs*4);
        int symbols=Offset(b,sections,count,BitConverter.ToUInt32(b,dir+32),(int)n*4);
        int ord=Offset(b,sections,count,BitConverter.ToUInt32(b,dir+36),(int)n*2);
        foreach (string name in names) {
            bool found=false;
            for (int j=0; j<n; j++) {
                int s=Offset(b,sections,count,BitConverter.ToUInt32(b,symbols+4*j),1);
                if (s>=b.Length-name.Length || b[s+name.Length]!=0) continue;
                if (System.Text.Encoding.ASCII.GetString(b,s,name.Length)!=name) continue;
                int index=BitConverter.ToUInt16(b,ord+j*2);
                if (index>=funcs) return false;
                Offset(b,sections,count,BitConverter.ToUInt32(b,address+index*4),1);
                found=true;
                break;
            }
            if (!found) return false;
        }
        return true;
    }


    const string GameHash="DE0E88A1BDA9DF8AEBD1EA1D27CE7BAE500645AEA9722E96B385324812E49768";
    const string Race=@"FR2Mod\FR2Race21.dll", Core=@"FR2Mod\FR2X82.dll";
    const string Collection=@"plugins\FR2Collection311.asi", Directions=@"plugins\FR2Directions314.asi";
    const string Manifest=@"FR2-Backup-Expansion\manifest.txt";
    const string PatchHelp="Install Patch 25.96 or later (Public or Private).";
    const string ExpansionHelp="Install Expansion 3.1.87 or later. Use 3.1.98 or later for off-road Drift.";

    static byte[] Component(string root,string relative,string help,params string[] exports){
        string path=Path.Combine(root,relative);
        if(!File.Exists(path))throw new IOException("Missing file: "+relative+". "+help);
        if(new FileInfo(path).Length<=32*1024*1024){
            byte[] data=File.ReadAllBytes(path);
            try{if(Exports(data,exports))return data;}
            catch(InvalidDataException){}
            catch(OverflowException){}
        }
        throw new InvalidDataException("Invalid or incompatible module: "+relative+". "+help);
    }
    static string Digest(byte[] bytes){using(var input=new MemoryStream(bytes))return Hash(input);}

    // The base patch publishes the ABI, numerical version and edition in the DLL.
    static string CheckPatch(string dir){
        byte[] race=Component(dir,Race,PatchHelp,"Bind21","Event");
        var markers=Regex.Matches(Encoding.ASCII.GetString(race),
            @"FR2EXP\|251\|([0-9]{1,5}\.[0-9]{1,5}(?:\.[0-9]{1,5})?)\|(Public|Private)\x00");
        Version version;
        if(markers.Count!=1||!Version.TryParse(markers[0].Groups[1].Value,out version)||version<new Version(25,96))
            throw new InvalidDataException("Incompatible patch in "+Race+". "+PatchHelp);
        byte[] loader=Component(dir,@"plugins\FR2Mod21.asi",PatchHelp,"InitializeASI");
        byte[] draft=Component(dir,@"plugins\FR2Draft254.asi",PatchHelp,"InitializeASI","DraftSites254","HostGrid258");
        byte[] lan=Component(dir,@"plugins\FR2Lan25.asi",PatchHelp,"BindLan25");
        string edition=markers[0].Groups[2].Value;
        // Keep the full integrity check for both known 25.96 builds.
        if(version==new Version(25,96)){
            string expected=edition=="Private"?"CB39A8B47874BAC0582B75775298AFDB55556A98EBCC16FB5E2B014796CD49D0":
                                             "3B9E95117584DF8E5A3C7397A68618E08D2DB0B7E68C2F72523610DD9597106D";
            if(Digest(race)!=expected||Digest(loader)!="E0942E503AFF3591BF8A51C3C4E8E30ECBD3640FED8395F0BA6890523ACF0AAA"||
               Digest(draft)!="5EC5EB61B1B3677F2FA4CC32A1A51999A673CA502B4F3210B99040C6FEF443CB"||
               Digest(lan)!="C7D284EEC1DF80E24C8C0AE41473D1A9C4CC6696A9B9598561C26532B9D98043")
                throw new InvalidDataException("Mixed or damaged Patch 25.96 components. "+PatchHelp);
        }
        if(version==new Version(25,97)){
            string expected=edition=="Private"?"F895B2403AF0B7DB6C2951E27B3A9F0F1DF0D9D1767D6CECD642BDA33B104DB9":
                                             "9C011CCA9E47A26480EAFE2F0A9C12BB40EE5503EAF6BE3CA366AA36C51264BD";
            if(Digest(race)!=expected||Digest(loader)!="9D8D37D393C989BADF76714C3EAC111250503D61F53D1069F8094FF470F84FC0"||
               Digest(draft)!="5EC5EB61B1B3677F2FA4CC32A1A51999A673CA502B4F3210B99040C6FEF443CB"||
               Digest(lan)!="C7D284EEC1DF80E24C8C0AE41473D1A9C4CC6696A9B9598561C26532B9D98043")
                throw new InvalidDataException("Mixed or damaged Patch 25.97 components. "+PatchHelp);
        }
        return version+" "+edition;
    }

    // Legacy manual copies may lack a manifest. Identify only complete, known sets
    // by SHA256 of the three uppercase SHA256 values (Core|Collection|Directions).
    static readonly string[] Releases={
        "386D440FAB0DB77F7AD3A30C32247E5426805772B628A1E5EE58C4458C0D43DC", // 3.1.87
        "831AA3EC55DC2CB592A16CDD7454A62230F18F858385B844A7FC5C54BCE8E444", // 3.1.88
        "16529D0E2CC8F49A75F21965F07FF641BE0645608CB539CCB19B329ED5C2D5C4", // 3.1.89
        "3A1D94EE5CBB31359A3773278042BE40D5A1ABAAFF4EE476C946BF57001790F6", // 3.1.90
        "B70A4F075D83DE0BC8FE41C555B7E61DAF3BBB3A817764ED02AAEBE1DFB3E47B", // 3.1.91
        "7FA13D395C82988A8D111DF4B1875D67E08867CD189947C90A7C1BBAF084DF82", // 3.1.92
        "", // 3.1.93 (manifest)
        "7FA13D395C82988A8D111DF4B1875D67E08867CD189947C90A7C1BBAF084DF82", // 3.1.94
        "377ECF9344C569FA08D11652196FEBC24AC0B1CAADFDB14F835CC10FAD9C4542", // 3.1.95
    };
    static readonly string[] Artwork={
        @"GRAPHICS\GAME\MODEICON\DRIFT.DXG", @"GRAPHICS\GAME\TROPHY2\EXP311M0.dxg",
        @"GRAPHICS\GAME\TROPHY2\EXP311M1.dxg", @"GRAPHICS\GAME\TROPHY2\EXP311M2.dxg"
    };
    static readonly string[] ArtHashes={
        "3102924925E64B382ECD493E9DF13BC39880174BF2B35BA67E424583E646F214",
        "4036A2B9C5C58816CCEE5B47BEA30252C11D569045D5D2F829424B0174DBD98F",
        "C1A19816C7226AA4C027FD1A5AF6BFCE8439FCC18D1680773FD69554E241E9C3",
        "A00199C62EAAE54F48EB48381A69F0BFFDDAE019FFBB12D4D59CA91EF3886D28"
    };
    static string CheckExpansion(string dir){
        byte[] core=Component(dir,Core,ExpansionHelp,"RegisterExpansion251","Event");
        byte[] collection=Component(dir,Collection,ExpansionHelp,"InitializeASI");
        byte[] directions=Component(dir,Directions,ExpansionHelp,"InitializeASI");
        string[] hashes={Digest(core),Digest(collection),Digest(directions)};
        int known=Array.IndexOf(Releases,Digest(Encoding.ASCII.GetBytes(String.Join("|",hashes))));
        string manifest=Path.Combine(dir,Manifest);
        var actual=new Dictionary<string,string>(StringComparer.OrdinalIgnoreCase){
            {Core,hashes[0]},{Collection,hashes[1]},{Directions,hashes[2]}};
        for(int i=0;i<Artwork.Length;i++){
            string path=Path.Combine(dir,Artwork[i]);
            if(!File.Exists(path)||new FileInfo(path).Length==0)
                throw new IOException("Missing expansion resource: "+Artwork[i]+". "+ExpansionHelp);
            actual.Add(Artwork[i],HashFile(path));
        }
        if(known<0){
            // The expansion has no file version. Drift first shipped before 3.1.87.
            // Exclude the earlier Drift cores even when they have valid manifests.
            if(EarlyDrift.Contains(hashes[0])||
               !Encoding.ASCII.GetString(core).Contains("DRIFT")||
               !Encoding.Unicode.GetString(collection).Contains("FR2X82.dll")||
               !Encoding.Unicode.GetString(directions).Contains(@"plugins\FordCareer.asi"))
                throw new InvalidDataException("Incompatible expansion. "+ExpansionHelp);
        }
        if(File.Exists(manifest)){
            // Read only the fixed game paths above. Never follow paths from the manifest.
            using(var input=File.OpenText(manifest)){
                if(input.ReadLine()!="Expansion|"+GameHash+"|"+GameHash)
                    throw new InvalidDataException("Invalid expansion manifest. "+ExpansionHelp);
                var seen=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
                string line;
                while((line=input.ReadLine())!=null){
                    string[] parts=line.Split('|');
                    string hash;
                    if(!actual.TryGetValue(parts[0],out hash))continue;
                    if(parts.Length!=3||!seen.Add(parts[0])||!String.Equals(hash,parts[2],StringComparison.OrdinalIgnoreCase))
                        throw new InvalidDataException("Expansion file does not match the installation: "+parts[0]+". "+ExpansionHelp);
                }
                foreach(string key in actual.Keys)if(!seen.Contains(key))
                    throw new InvalidDataException("Missing expansion manifest entry: "+key+". "+ExpansionHelp);
            }
        }else{
            if(known<0)throw new InvalidDataException("Cannot verify expansion without "+Manifest+". "+ExpansionHelp);
            for(int i=0;i<Artwork.Length;i++)if(actual[Artwork[i]]!=ArtHashes[i])
                throw new InvalidDataException("Unverified expansion resource: "+Artwork[i]+". "+ExpansionHelp);
        }
        return known<0?"compatible ABI 251":"3.1."+(87+known);
    }
    static readonly string[] EarlyDrift={
        "15561F36E5277A776D89436C533949F5029B009877FC4F49F54DD1155CEC638E", // 3.1.7
        "90B2C6EEFED1C0E97DD3C7F3E8774B54CF209550FB82C5FABFF98D98DB5642FD", // 3.1.8
        "FEE6BFD023930E451EDAD3ECD5C2B8855CADDFCD27F59CDC1429F7DE7A306658", // 3.1.81
        "6516F0B84FC049440CB8F6640A3E7FDB8414731C5B116503E733CB02BDD545E2", // 3.1.82
        "45E252CEE8289DDE1D748DA74699DD13212E3DC0F575FF7FCDACB6D11780FFDD", // 3.1.83
        "3AF67559817ADD3AF1CF09508AC05E5A582A9135BA2931B2B124C11FAAB7A77F", // 3.1.84
        "E5076A76CE18D15F632E100958D43443B59E311A592EEA8475C020C425E19C79", // 3.1.85
        "E8B81730385EC2D99EF26B73952A6C25B0F69351AAA0AE6B09649BF1DA719361", // 3.1.86
    };
    static string Check(string dir){
        string game=Path.Combine(dir,"fr2.exe");
        if(!File.Exists(game)||HashFile(game)!=GameHash)
            throw new InvalidDataException("Select the folder containing the original Ford Racing 2 PC 2004 fr2.exe.");
        if(!File.Exists(Path.Combine(dir,"dsound.dll")))throw new IOException("Missing dsound.dll. "+PatchHelp);
        if(!Directory.Exists(Path.Combine(dir,@"DATA\ASCII\GAMEPLAY")))throw new IOException(@"Missing DATA\ASCII\GAMEPLAY.");
        return "Compatible installation. Patch "+CheckPatch(dir)+", Expansion "+CheckExpansion(dir)+".";
    }
}
