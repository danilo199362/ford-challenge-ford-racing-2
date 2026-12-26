using System;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Security.Cryptography;
using System.Diagnostics;
using System.Drawing;
using System.Windows.Forms;
using System.Collections.Generic;

[assembly: AssemblyVersion("0.8.40.0")]
[assembly: AssemblyFileVersion("0.8.40.0")]

internal sealed partial class Installer : Form {
    // Collection 3.1.3 reserves the old filename for releases which own its menus.
    const string Module=@"plugins\FordCareer.asi";
    const string LegacyModule=@"plugins\FordChallenge02.asi";
    const string Previous="0705435D8E2B985D639BBAD7BB9A1BD173C53D5E12D58B14BBEF0E0A8DBC876D";
    static Stream Payload(){return Assembly.GetExecutingAssembly().GetManifestResourceStream("FordChallenge02.asi");}
    static string Hash(Stream stream){using(var h=SHA256.Create())return BitConverter.ToString(h.ComputeHash(stream)).Replace("-","");}
    static string HashFile(string path){using(var s=File.OpenRead(path))return Hash(s);}
    // Gates, obstacles and timing on imported layouts are local aliases of the
    // installed game's donor data. Only files actually created belong to us.
    static Dictionary<string,string> Aliases(){
        var result=new Dictionary<string,string>(StringComparer.OrdinalIgnoreCase);
        using(var reader=new StreamReader(Assembly.GetExecutingAssembly().GetManifestResourceStream("piste.tsv"))){
            reader.ReadLine();string line;
            while((line=reader.ReadLine())!=null){
                var col=line.Split('\t');int course=Int32.Parse(col[3]);if(course==0)continue;
                bool oval=course==19||course==20;
                string map="Z"+col[0]+(oval?"":"F");
                foreach(string direction in oval?new[]{"F"}:new[]{"F","R"}){
                    string scene=oval?(course==19?"OVALA":"OVALB"):col[0].Replace("ENG","NEW")+direction;
                    string suffix=course.ToString("00")+direction+".dxg";
                    result.Add(Path.Combine(@"GRAPHICS\GAME\TRACKS2","F19_"+suffix),"#legacy");
                    string leaf="F20_"+suffix;
                    result.Add(Path.Combine(@"GRAPHICS\GAME\TRACKS2",leaf),"#LAYOUT_"+scene+"+"+map);
                }
                string donor=col[2]=="OFFROAD"?"DESA":col[2]=="OVAL"?"OVAL2":"BAYA";
                foreach(var name in course==19||course==20?new[]{col[0]}:new[]{col[0]+"F",col[0]+"R"})
                    foreach(var folder in new[]{"GATE","OBSTACLE","TIME",@"TIME\SKILLS",@"TIME\SMASH",@"TIME\TIMEATTA"}){
                        var root=Path.Combine(@"DATA\ASCII",folder);
                        result.Add(Path.Combine(root,name+".DAT"),Path.Combine(root,donor+".DAT"));
                    }
            }
        }
        foreach(string card in Assembly.GetExecutingAssembly().GetManifestResourceNames().Where(x=>x.StartsWith("JFC21")&&x.EndsWith(".DAT")))
            result.Add(Path.Combine(@"DATA\ASCII\GAMEPLAY",card),"@"+card);
        foreach(string badge in Assembly.GetExecutingAssembly().GetManifestResourceNames().Where(x=>x.StartsWith("F71")&&x.EndsWith(".dxg")).Concat(Enumerable.Range(0,9).SelectMany(i=>new[]{"FC07C"+i+".dxg","FC07S"+i+".dxg","F71S"+i+".dxg"})).Concat(new[]{"FC04HIST.dxg","FC04ROAD.dxg"}))
            result.Add(Path.Combine(@"GRAPHICS\GAME\CHALL",badge),"@"+badge);
        for(int i=0;i<3;i++)result.Add(Path.Combine(AwardDir,"FC82M"+i+".dxg"),"#legacy");
        foreach(string name in AwardNames()){
            result.Add(Path.Combine(AwardDir,name+".dxg"),"#"+name);
            if(!name.StartsWith("TOK_",StringComparison.Ordinal))
                result.Add(Path.Combine(AwardDir,"HD_"+name+".dxg"),"#MODEL_"+name);
        }
        foreach(string family in TokenFamilies)for(int n=1;n<=4;n++){
            string id=family+n;
            result.Add(Path.Combine(AwardDir,"BIG_"+id+".dxg"),"#legacy");
            result.Add(Path.Combine(AwardDir,"HD_"+id+".dxg"),"#HD_"+id);
        }
        for(int i=0;i<CarKeys.Length;i++)
            result.Add(Path.Combine(@"GRAPHICS\GAME\CARS","F16X"+i.ToString("00")+".dxg"),"#CAR"+i);
        return result;
    }
    const string Journal=@"plugins\FordChallenge02.files";
    static void ClearAliases(string dir){
        string record=Path.Combine(dir,Journal);if(!File.Exists(record))return;
        var entries=File.ReadAllLines(record);if(entries.Length==0||entries[0]!="FordChallenge02.local.1")throw new IOException("Unrecognized local data manifest.");
        var allowed=Aliases();
        foreach(string row in entries.Skip(1)){
            string[] item=row.Split('|');if(item.Length!=2||item[0].Length!=64||!allowed.ContainsKey(item[1]))throw new IOException("Invalid local data manifest.");
        }
        foreach(string row in entries.Skip(1)){
            string[] item=row.Split('|');string dest=Path.Combine(dir,item[1]);
            if(File.Exists(dest)&&HashFile(dest)==item[0])File.Delete(dest);
        }
        File.Delete(record);
    }
    static void AddAliases(string dir,List<string> created,Dictionary<string,byte[]> retired){
        var record=Path.Combine(dir,Journal);
        var allowed=Aliases();
        var rows=File.Exists(record)?File.ReadAllLines(record).ToList():new List<string>{"FordChallenge02.local.1"};
        if(rows.Count==0||rows[0]!="FordChallenge02.local.1")throw new IOException("Unrecognized local data manifest.");
        var owned=new Dictionary<string,string>(StringComparer.OrdinalIgnoreCase);
        foreach(string row in rows.Skip(1)){
            string[] item=row.Split('|');
            if(item.Length!=2||item[0].Length!=64||!allowed.ContainsKey(item[1]))throw new IOException("Invalid local data manifest.");
            owned.Add(item[1],item[0]);
        }
        Dictionary<string,byte[]> awards=null;
        byte[] matrix=null,trackPack=null;
        if(!Directory.Exists(Path.Combine(dir,@"GRAPHICS\GAME\CARS")))
            throw new DirectoryNotFoundException("Missing expansion vehicle previews. Check the game folder.");
        foreach(var pair in allowed){
            string leaf=Path.GetFileName(pair.Key);
            if(pair.Value=="#legacy"||leaf.StartsWith("F71S",StringComparison.OrdinalIgnoreCase)||leaf.StartsWith("FC07S",StringComparison.OrdinalIgnoreCase)){
                // Retire only old generated award images recorded by this installation.
                string prior;
                if(owned.TryGetValue(pair.Key,out prior)){
                    string file=Path.Combine(dir,pair.Key);
                    if(File.Exists(file)&&HashFile(file)==prior){
                        retired.Add(file,File.ReadAllBytes(file));
                        File.Delete(file);
                    }
                    rows.RemoveAll(row=>String.Equals(row,prior+"|"+pair.Key,StringComparison.OrdinalIgnoreCase));
                }
                continue;
            }
            if(leaf.StartsWith("FC0",StringComparison.OrdinalIgnoreCase))continue; // Recognize legacy ownership for uninstall only.
            string dest=Path.Combine(dir,pair.Key);
            bool badge=pair.Value.StartsWith("@",StringComparison.Ordinal);
            bool award=pair.Value.StartsWith("#",StringComparison.Ordinal);
            if(File.Exists(dest)){
                if((badge||award)&&!owned.ContainsKey(pair.Key))throw new IOException("An existing file occupies "+pair.Key);
                if((award||leaf.StartsWith("JFC21"))&&HashFile(dest)!=owned[pair.Key])throw new IOException("Modified award file: "+pair.Key);
                if(!leaf.StartsWith("JFC21"))continue;
                using(var card=Assembly.GetExecutingAssembly().GetManifestResourceStream(leaf)){
                    if(Hash(card)==owned[pair.Key])continue;
                }
                // Update only unchanged, journal-owned cards. Roll back on failure.
                retired.Add(dest,File.ReadAllBytes(dest));
                File.Delete(dest);
            }
            string source=Path.Combine(dir,pair.Value);
            if(!award&&!badge&&!File.Exists(source))continue;
            string tmp=dest+"."+Guid.NewGuid().ToString("N")+".tmp";
            try{
                if(award){
                    if(pair.Value.StartsWith("#LAYOUT_",StringComparison.Ordinal)){
                        if(trackPack==null)trackPack=Inflate(Archive(FindSource(dir),"TRACKS"),512+28*32896);
                        string[] keys=pair.Value.Substring(8).Split('+');
                        File.WriteAllBytes(tmp,LayoutPreview(trackPack,dir,keys[0],keys[1]));
                    }else if(pair.Value.StartsWith("#MODEL_",StringComparison.Ordinal)){
                        File.WriteAllBytes(tmp,TrophyPreview(FindSource(dir),pair.Value.Substring(7)));
                    }else if(pair.Value.StartsWith("#HD_",StringComparison.Ordinal)){
                        File.WriteAllBytes(tmp,TokenPreview(FindSource(dir),pair.Value.Substring(4)));
                    }else if(pair.Value.StartsWith("#CAR",StringComparison.Ordinal)){
                        if(matrix==null)matrix=Inflate(Archive(FindSource(dir),"MATRIX"),3072+186*16512);
                        File.WriteAllBytes(tmp,CarPreview(matrix,Int32.Parse(pair.Value.Substring(4))));
                    }else{
                        if(awards==null)awards=BuildAwards(dir);
                        File.WriteAllBytes(tmp,awards[pair.Value.Substring(1)]);
                    }
                }
                else if(badge){using(var input=Assembly.GetExecutingAssembly().GetManifestResourceStream(pair.Value.Substring(1)))
                    using(var output=File.Open(tmp,FileMode.CreateNew,FileAccess.Write)){input.CopyTo(output);output.Flush(true);}}
                else File.Copy(source,tmp);
                string hash=HashFile(tmp);
                if(owned.ContainsKey(pair.Key))rows.Remove(owned[pair.Key]+"|"+pair.Key);
                owned[pair.Key]=hash;rows.Add(hash+"|"+pair.Key);
                File.Move(tmp,dest);created.Add(dest);
            }finally{if(File.Exists(tmp))File.Delete(tmp);}
        }
        string temp=record+"."+Guid.NewGuid().ToString("N")+".tmp";
        try{File.WriteAllLines(temp,rows);
            if(File.Exists(record))File.Replace(temp,record,null);else File.Move(temp,record);
        }finally{if(File.Exists(temp))File.Delete(temp);}
    }
    static string Run(string action,string folder){
        using(var mutex=new System.Threading.Mutex(false,@"Local\FordChallenge02Setup")){
            try{try{mutex.WaitOne();}catch(System.Threading.AbandonedMutexException){}return RunLocked(action,folder);}
            finally{mutex.ReleaseMutex();}
        }
    }
    static string RunLocked(string action,string folder){
        if(String.IsNullOrWhiteSpace(folder)||!Directory.Exists(folder))throw new DirectoryNotFoundException("Choose the folder containing fr2.exe.");
        string dir=Path.GetFullPath(folder),target=Path.Combine(dir,Module);string expected;using(var s=Payload())expected=Hash(s);
        if(action=="--check")return Check(dir);
        if(action!="--install"&&action!="--remove")throw new ArgumentException("Expected --install, --remove or --check followed by the game folder.");
        foreach(var proc in Process.GetProcessesByName("fr2"))using(proc){
            string exe=null;try{exe=proc.MainModule.FileName;}catch(System.ComponentModel.Win32Exception){throw new IOException("Close Ford Racing 2 before continuing.");}
            if(String.Equals(exe,Path.Combine(dir,"fr2.exe"),StringComparison.OrdinalIgnoreCase))throw new IOException("Close Ford Racing 2 before continuing.");
        }
        if(action=="--install")Check(dir);
        bool update=false;
        string legacy=Path.Combine(dir,LegacyModule);
        bool migrate=File.Exists(legacy);
        if(migrate&&File.Exists(target))throw new IOException("Two career modules found. Check the plugins folder.");
        if(migrate||File.Exists(target)){
            string installed=HashFile(migrate?legacy:target);
            update=action=="--install"&&migrate&&(installed=="DD652518FCD3EDB098C22ADA1DC040262368171F6F8A0F35271CF0F48EC39C91"||installed=="715D1BD0FE3B40D12501BD6D58BAD346EB0826366B10C478956D6D6C24102895"||installed=="9BBE027CEBB23D5333592422F677F1ECD4458CE8FED18B8515AE7FC8EAD1F36C"||installed=="1FB9B9C27917228C445C860F43A9D62A0846AA57180D884F1644A57263006CA9"||installed=="1B1ABFA72A3CACC8007DC1415D45E5831A253A8D70F8F763B5B4CFCB3168F451"||installed=="E6128F605A7F594BAFF2ADB7620118A19BE0A6330540CB2B969535441F8DA435"||installed=="9E49196AABF59A46CAE4CEE32A3C23672063CC14689E4E36912C838392A3A2F6"||installed=="7F1617F65AA0E3DEB5C14D0EC29FB399D0FFA7FFBEED40EC6F952D28CF25E862"||installed=="6D2AE513B0409B077183301795C7A6124EE76444DB9A5B62D392D0EFDA999584"||installed=="DD1200D95B2109853C58A9BD2C05B91FEFCF37FAED910ED7C8257AF242D1DEE7"||installed=="28E9CE4518BA3A2F5B10492C9AB6FC5BB9A60B2CF92885E93E3243D0D52A3AA5"||installed=="3F59B7B814316332E8B49E9B4FA1483888207435DD73F17429346178BD3E5DDA"||installed=="CC9B4B106986C78D728EF392E4D06A515439192F00DE5108EF23E28D4D63B725"||installed=="5CF86445405B8A24AD96AEFB4004C42FB23E1EF5834628C6307C13D70142750B"||installed=="7FDF603FE4A6E28451D99A977DDC12B97A0C554BFDB2118459F9AD8A59D0699E"||installed=="6EB649D98E21805861E9121E7C30A29FFDFDA087CB7066B8BEB645AC7EE3621E"||installed=="8D1A42BD24C0DB2638EE6BE0D47FD341C5713B8CD91A0AF96930D1E5BD3CC8B1"||installed=="89FB7726250AF1494C7DABF2334AB2A4D1FAB4B7D2BBDD7AC0914C8C9E85ED40"||installed=="C231C61837DCE66FAC51257E47C7CB1E71A215C6CD5BAB62DB5486878329B4A3"||installed=="6DDFCC13EDF39DF584DDEB447C50374459067CEEB62BE08A23EB83C242EE5A54"||installed=="F96BE098A585FB378D8D35CF0B575EE134DC6735A8EB3C2D6CCCDB552E87DD91"||installed=="C52C893717B2D71961600B4302EA27651B93CE95E2E07AD0290F975B9B7A227A"||installed==Previous||installed=="6738ACDB86121CC646BFD066AD2905114E5B19D9250365E50CDF23180E716C2F"||installed=="81F05EB830F4855810BABDFA0216EB472BCD25928807E01B09E29489DA002267"||installed=="6727A47BB43D443CE9D64697F7BA81B56E017689F099290B0BCBFBEF4C556396"||installed=="24496304D7E7B70A49CB0B876AEB152272D2708D5FAC36EC271F8659A4C656B4"||installed=="9AF48ED208AFC76665770CE9BB91BBF6CC613D1ABCBE38B383C95519145B26A1");
            if(!migrate&&action=="--install"&&installed=="67269212C342BDEE70516419F5D83A99412642A1A53FDD4326B29BEA8A96CDB1")update=true;
            if(!migrate&&action=="--install"&&installed=="F49771EC0FF6D7BE1093543D0411F300FD5C2A6ADCE9124A4889137E34A3748F")update=true;
            if(!migrate&&action=="--install"&&installed=="AAD95D0AD31DFF7B94B77111A02B08F1C0CF71C5CA2481973CB2DBB660A9FEA6")update=true;
            if(!migrate&&action=="--install"&&installed=="3E7AAD9169DD1F88FA29D298007C391612E8BCAC05E78D4C8E7E1F1F6FD230AA")update=true;
            if(!migrate&&action=="--install"&&installed=="1A9DB0802BA2A8F5C8A047F006FFE475B494A7247A5D8FCAB3ABB116AAD31D5A")update=true;
            if(!migrate&&action=="--install"&&installed=="802E178A11A3513A841D23C7B44F0555C27E1E47458A40E146D4758224F8D5A0")update=true;
            if(!migrate&&action=="--install"&&installed=="F025B1F2E794E43C724BA36DF51D6C38E1F2F17F5F752C917622159C08B21D56")update=true;
            if(!migrate&&action=="--install"&&installed=="9E7DFF8562E2598C9F6F32A729FBC6356BCD560AEB12C1903D14D73E70DFC6A8")update=true;
            if(!migrate&&action=="--install"&&installed=="FCC09E33FF46B7640C0088E8E90BBF3B501E58629E8DFB82165D0FA69EB5560D")update=true;
            if(!migrate&&action=="--install"&&installed=="A544BA79347D6D4AB9E245372DBA17D344C9E9BAD0417053D7FA1211CF85C39C")update=true;
            if(!migrate&&action=="--install"&&installed=="05D43428B6E247B1ED4068C50721CD7134D17D9F92081B75A735390CBD4AC3DF")update=true;
            if(!migrate&&action=="--install"&&installed=="BEB0A0B93B5240C075F1BD039A233ED4665294D02747DF7E14608C1C1A8A86EB")update=true;
            if(!migrate&&action=="--install"&&installed=="E0145B46C769ACE42AB1592130369B15DD2E87857D8370342CF39C2194058894")update=true;
            if(!migrate&&action=="--install"&&installed=="441D785CEDDC0F328753BAEB1EEC04BA652B8307E5194DC4A683733FA510C10A")update=true;
            if(!migrate&&action=="--install"&&installed=="4982C4B457629CB16CC7F44C9B46B152F99FA654A9B965213D1BFCBBB5A2719A")update=true;
            if(!migrate&&action=="--install"&&installed=="D7B270EFCACB6E120693DD37CEB571673631F9489B94092B5283013617EB55AF")update=true;
            if(!migrate&&action=="--install"&&installed=="F9D1BE6FBF662751E4D281034AF08BB16303F4DF19996E22615BE54E84675C0E")update=true; // 0.8.25
            if(!migrate&&action=="--install"&&installed=="D9248D82CA0E6198208E02B7B5E00929E25EFBC733A412EEA205933DECD73DA0")update=true; // 0.8.26
            if(!migrate&&action=="--install"&&installed=="138146C8B0DF8F0C42915907254C92E3D0FFC8AD96168E63C9C7DF3E38E707E8")update=true; // 0.8.27
            if(!migrate&&action=="--install"&&installed=="0CD4960ADA657E9EE37DF6CF49A6D944D777143474A1E30267305C28F3D4535A")update=true; // 0.8.28
            if(!migrate&&action=="--install"&&installed=="A00249D57A93BD36DE717BB692006169D02FEE7FBF4F227728A28A192DC751B4")update=true; // 0.8.29
            if(!migrate&&action=="--install"&&installed=="E8AB7F547C40F4D4AB66F5E0BA0F908EF0AFE1FBA0BBF091FAB58D1B342B8CA8")update=true; // 0.8.30
            if(!migrate&&action=="--install"&&installed=="1AA146B2ACB56E2665E235EB08A0813BCF17D03229F1118947062E8C78C5F32C")update=true; // 0.8.31
            if(!migrate&&action=="--install"&&installed=="F7D18A4D34EF89D5FAD1658CE6BA84011C45A9C813DE78C8E3834494CEB12CA1")update=true; // 0.8.32
            if(!migrate&&action=="--install"&&installed=="36640186EF7611ABA09310B3791C1B263833B31A7695708B4A502C683F76C8A0")update=true; // 0.8.33
            if(!migrate&&action=="--install"&&installed=="6B9397958C1B7BD242B1A9A40CBBF0FDD4E891DC9ED45FD1952725B2300FADC3")update=true; // 0.8.34
            if(!migrate&&action=="--install"&&installed=="80ACF80590911BA99BCDEB009CDCB6E9EFB9FFD872769EFF6C95DDD6FFEF5112")update=true; // 0.8.35
            if(!migrate&&action=="--install"&&installed=="EF1F55AA641A82D3B4B89CE003FCC493CC6D16629979879CE45A9C4665FA7646")update=true; // 0.8.36
            if(!migrate&&action=="--install"&&installed=="B5045D425F99D21C2E43A00D9F1CA44E6961DBA6AD951A97F5E05A62502B33A4")update=true; // 0.8.37
            if(!migrate&&action=="--install"&&installed=="F680373A384CCE7EB28A13473F70206FA98A6ADDA651EF01285B375ACEBC0891")update=true; // 0.8.38
            if(!migrate&&action=="--install"&&installed=="07C9BA98E86AFC7C9E2A8FD85602C06A70B66A99208E968D7BDED77FDC03D795")update=true; // 0.8.39
            if((migrate||installed!=expected)&&!update)throw new IOException("Another module occupies "+Module+". Use its own installer to remove it first.");
            if(action=="--remove"){ClearAliases(dir);File.Delete(target);return "Ford Challenge removed. Career progress has been kept.";}
            update=true; // Repair missing local resources on reinstall.
        }
        if(action=="--remove"){ClearAliases(dir);return "Ford Challenge 0.8.40 is not installed.";}
        string journal=Path.Combine(dir,Journal);byte[] oldJournal=File.Exists(journal)?File.ReadAllBytes(journal):null;
        var created=new List<string>();
        var retired=new Dictionary<string,byte[]>();
        string tmp=target+"."+Guid.NewGuid().ToString("N")+".tmp";
        try{using(var input=Payload())using(var output=new FileStream(tmp,FileMode.CreateNew,FileAccess.Write,FileShare.None)){input.CopyTo(output);output.Flush(true);}
            if(HashFile(tmp)!=expected)throw new IOException("Module verification failed.");
            try{
                AddAliases(dir,created,retired);
                if(migrate){
                    File.Move(tmp,target);
                    try{File.Delete(legacy);}catch{File.Delete(target);throw;}
                }else if(update)File.Replace(tmp,target,null);else File.Move(tmp,target);
            }catch{
                foreach(var added in created)if(File.Exists(added))File.Delete(added);
                foreach(var item in retired)if(!File.Exists(item.Key))File.WriteAllBytes(item.Key,item.Value);
                if(oldJournal!=null)File.WriteAllBytes(journal,oldJournal);else if(File.Exists(journal))File.Delete(journal);
                throw;
            }
            if(update)return "Updated to Ford Challenge 0.8.40. Career progress has been kept.";
        }finally{if(File.Exists(tmp))File.Delete(tmp);}
        return "Ford Challenge 0.8.40 installed. Start fr2.exe, select your driver and open Ford Challenge.";
    }
    TextBox folder=new TextBox();
    void ApplyAction(string action){
        Enabled=false;UseWaitCursor=true;
        try{MessageBox.Show(this,Run(action,folder.Text),Text,MessageBoxButtons.OK,MessageBoxIcon.Information);}
        catch(Exception e){MessageBox.Show(this,e.Message,Text,MessageBoxButtons.OK,MessageBoxIcon.Warning);}
        finally{Enabled=true;UseWaitCursor=false;}
    }
    Installer(){
        Text="Ford Racing 2 - Ford Challenge 0.8.40";Font=new Font("Segoe UI",10);ClientSize=new Size(604,275);
        FormBorderStyle=FormBorderStyle.FixedDialog;MaximizeBox=false;StartPosition=FormStartPosition.CenterScreen;
        var title=new Label{Text="FORD RACING 2    /    FORD CHALLENGE 0.8.40",Font=new Font(Font.FontFamily,15,FontStyle.Bold),ForeColor=Color.White,BackColor=Color.FromArgb(22,51,86),TextAlign=ContentAlignment.MiddleLeft,Padding=new Padding(16,0,0,0)};
        title.SetBounds(0,0,604,58);
        var hint=new Label{Text="Ford Racing 2 (PC 2004). Patch 25.96+. Use Expansion 3.1.98+ for off-road Drift.\nUpdate directly and keep your progress. Ford Racing 3 is required to import awards."};
        hint.SetBounds(20,73,570,48);hint.MaximumSize=new Size(570,0);hint.AutoSize=true;
        string here=AppDomain.CurrentDomain.BaseDirectory;
        string defaultPath=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86),@"Empire Interactive\Ford Racing 2");
        folder.Text=defaultPath;
        foreach(var path in new[]{here,Environment.CurrentDirectory,Path.GetFullPath(Path.Combine(here,@"..\Ford Racing 2 2004 originale")),defaultPath}){
            if(File.Exists(Path.Combine(path,"fr2.exe"))){folder.Text=path;break;}
        }
        folder.SetBounds(20,129,462,29);
        var browse=new Button{Text="Browse..."};browse.SetBounds(490,126,94,32);
        browse.Click+=delegate{using(var dlg=new OpenFileDialog{Title="Select fr2.exe in your Ford Racing 2 folder",Filter="Ford Racing 2|fr2.exe",FileName="fr2.exe",InitialDirectory=folder.Text})if(dlg.ShowDialog()==DialogResult.OK)folder.Text=Path.GetDirectoryName(dlg.FileName);};
        var info=new Label{Text="Close the game. Installing in Program Files may require administrator rights."};info.SetBounds(20,171,570,29);
        var install=new Button{Text="Install / Update",BackColor=Color.Gold};install.SetBounds(437,215,147,40);
        var remove=new Button{Text="Uninstall"};remove.SetBounds(296,215,134,40);
        install.Click+=delegate{ApplyAction("--install");};remove.Click+=delegate{ApplyAction("--remove");};
        Controls.AddRange(new Control[]{title,hint,folder,browse,info,install,remove});
        EventHandler fitHint=delegate{
            int offset=hint.Bottom+10-browse.Top;
            if(offset<=0)return;
            SuspendLayout();ClientSize=new Size(ClientSize.Width,ClientSize.Height+offset);
            foreach(Control c in new Control[]{folder,browse,info,install,remove})c.Top+=offset;
            ResumeLayout();
        };
        hint.SizeChanged+=fitHint;fitHint(hint,EventArgs.Empty);
    }
    [STAThread] static int Main(string[] args){
        if(args.Length>0){try{if(args.Length==3&&args[0]=="--install")sourceFolder=args[2];
            else if(args.Length!=2)throw new ArgumentException("Specify an action, the game folder and optionally the Ford Racing 3 source for installation.");
            Console.WriteLine(Run(args[0],args[1]));return 0;}catch(Exception e){Console.Error.WriteLine(e.Message);return 1;}}
        interactive=true;
        Application.EnableVisualStyles();Application.Run(new Installer());return 0;
    }
}

