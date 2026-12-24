using System;
using System.IO;
using System.IO.Compression;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Windows.Forms;

// Convert only the awards in the player's local installation. The setup
// executable contains the converter and catalogue, not textures from FR3.
internal sealed partial class Installer {
    static readonly string[] TokenFamilies={"MUS","TBR","SVT","GEN","CON","GT","TRK"};
    static readonly string[] ShieldNames={"MUS","TBRD","SVT","GEN","CON","GT","TRCK"};
    static readonly string[] CupNames={"VIN","OFF","SCAR","FOC","SVT","49","NEW","RS","CLAS","CON","EUR","FLAG","SIZE","GT"};
    const string AwardDir=@"GRAPHICS\GAME\TROPHY2";
    static IEnumerable<string> AwardNames(){
        foreach(string family in TokenFamilies)for(int n=1;n<=4;n++)yield return "TOK_"+family+n;
        foreach(string name in ShieldNames)yield return "SHD_"+name;
        foreach(string name in CupNames)yield return "CMP_"+name;
    }
    static string sourceFolder;
    static bool interactive;
    static string Archive(string root,string group){
        return Path.Combine(root,@"GRAPHICS\GAME",group,"graphics.pcg");
    }
    static bool HasAwards(string root){
        return !String.IsNullOrEmpty(root)&&new[]{"TOKENS","SHIELDS","CUPS","MATRIX","TRACKS"}.All(x=>File.Exists(Archive(root,x)))&&
            AwardNames().Where(n=>!n.StartsWith("TOK_",StringComparison.Ordinal)).All(n=>
                new[]{"textures.DXT","3dobjs.XBX","3dobjsp.XBX"}.All(file=>File.Exists(Path.Combine(root,@"3DDATA\UI",n,file))))&&
            TokenFamilies.All(f=>Enumerable.Range(1,4).All(i=>File.Exists(Path.Combine(root,@"3DDATA\UI","TOK_"+f+i,"textures.DXT"))));
    }
    static string FindSource(string game){
        if(String.IsNullOrEmpty(sourceFolder)){
            foreach(string parent in new[]{Path.GetDirectoryName(game),Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
                Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86),"Empire Interactive")}){
                if(String.IsNullOrEmpty(parent))continue;
                string dir=Path.Combine(parent,"Ford Racing 3");
                if(HasAwards(dir))return dir;
            }
        }
        if(!HasAwards(sourceFolder)&&interactive){
            using(var dlg=new FolderBrowserDialog{Description="Select Ford Racing 3 to import tokens, shields and cups.",ShowNewFolderButton=false}){
                if(dlg.ShowDialog()!=DialogResult.OK)throw new OperationCanceledException("Installation cancelled.");
                sourceFolder=dlg.SelectedPath;
            }
        }
        if(!HasAwards(sourceFolder))throw new IOException("Choose a Ford Racing 3 folder with GRAPHICS\\GAME and 3DDATA\\UI award models and textures.");
        return sourceFolder;
    }
    static int ReadInt(byte[] b,int at){return BitConverter.ToInt32(b,at);}
    static void CheckData(bool ok,string file){
        if(!ok)throw new InvalidDataException("Unexpected award data in "+file);
    }
    static byte[] Inflate(string file,int expected){
        using(var input=File.OpenRead(file))
        using(var reader=new BinaryReader(input)){
            CheckData(reader.ReadInt32()==expected&&reader.ReadByte()==120,file);
            reader.ReadByte();
            using(var z=new DeflateStream(input,CompressionMode.Decompress)){
                var result=new byte[expected];
                for(int at=0;at<expected;){
                    int count=z.Read(result,at,expected-at);
                    CheckData(count>0,file);at+=count;
                }
                CheckData(z.ReadByte()==-1,file);
                uint sum=Adler(result);
                input.Position=input.Length-4;
                for(int shift=24;shift>=0;shift-=8)CheckData(reader.ReadByte()==(byte)(sum>>shift),file);
                return result;
            }
        }
    }
    static uint Adler(byte[] raw){
        uint a=1,b=0;
        foreach(byte x in raw){a=(a+x)%65521;b=(b+a)%65521;}
        return b<<16|a;
    }
    static byte[] Compress(byte[] raw){
        using(var file=new MemoryStream()){
            file.Write(BitConverter.GetBytes(raw.Length),0,4);
            file.WriteByte(120);file.WriteByte(156);
            using(var z=new DeflateStream(file,CompressionMode.Compress,true))z.Write(raw,0,raw.Length);
            uint sum=Adler(raw);
            for(int shift=24;shift>=0;shift-=8)file.WriteByte((byte)(sum>>shift));
            return file.ToArray();
        }
    }
    static void ImportPack(Dictionary<string,byte[]> result,string file,int count,int size,int width,int height){
        // FR3 stores each DXT3 surface after an aligned directory and a 128-byte header.
        int first=(16+16*count+127)&~127, stride=128+size*size;
        var pack=Inflate(file,first+stride*count);
        CheckData(ReadInt(pack,0)==count,file);
        for(int i=0;i<count;i++){
            int entry=16+16*i, offset=ReadInt(pack,entry);
            string key=Encoding.ASCII.GetString(pack,entry+4,12).TrimEnd('\0').ToUpperInvariant();
            CheckData(offset>=0&&offset<=pack.Length-first-stride&&offset%stride==0,file);
            int header=first+offset+8;
            CheckData(ReadInt(pack,header)==size&&ReadInt(pack,header+4)==size&&ReadInt(pack,header+8)==width&&
                ReadInt(pack,header+12)==height&&ReadInt(pack,header+32)==size*size,file);
            // Centre the rectangular cups in FR2's square preview. Preserve the compressed colour blocks.
            byte[] dxg=new byte[36+size*size];
            int[] fields={size,size,width,width,1,1,1,1,size*size};
            Buffer.BlockCopy(fields,0,dxg,0,36);
            int top=(width-height)/2;
            Buffer.BlockCopy(pack,first+offset+128,dxg,36+top*size,((height+3)&~3)*size);
            Matte(dxg,size,width,height,top);
            result.Add(key,Compress(dxg));
        }
    }
    static int Block(int size,int x,int y){return 36+(y/4*size/4+x/4)*16;}
    static int Light(int colour){
        return ((colour>>11)*8+((colour>>5)&63)*8+(colour&31)*8)/4;
    }
    static int Brightness(byte[] b,int size,int x,int y){
        int pos=Block(size,x,y);
        int a=Light(BitConverter.ToUInt16(b,pos+8)),d=Light(BitConverter.ToUInt16(b,pos+10));
        int code=(b[pos+12+y%4]>>(2*(x%4)))&3;
        return code==0?a:code==1?d:code==2?(2*a+d)/3:(a+2*d)/3;
    }
    static void SetAlpha(byte[] b,int size,int x,int y,int opacity){
        int pos=Block(size,x,y)+2*(y%4)+x%4/2,shift=4*(x%2);
        b[pos]=(byte)((b[pos]&~(15<<shift))|(opacity<<shift));
    }
    static void Matte(byte[] dxg,int size,int width,int height,int top){
        // The PC release has a neutral studio background. Remove only the
        // outer margin so reflections and lettering inside the silhouette survive.
        for(int y=top;y<top+height;y++){
            if(width==37){
                for(int x=0;x<width;x++){
                    double radius=Math.Sqrt((x-18)*(x-18)+(y-18)*(y-18));
                    SetAlpha(dxg,size,x,y,(int)Math.Max(0,Math.Min(15,(15.8-radius)*15)));
                }
                continue;
            }
            int left=0,right=0;
            for(int j=0;j<4;j++){
                left+=Brightness(dxg,size,j,y);
                right+=Brightness(dxg,size,width-1-j,y);
            }
            left/=4;right/=4;
            int row=y-top;
            // Keep the fine stems, which can match the studio gradient exactly.
            bool stem=width==60&&row>=9&&row<40;
            int margin=stem?width/2-1:(width+1)/2;
            for(int side=0;side<2;side++){
                for(int i=0;i<margin;i++){
                    int x=side==0?i:width-1-i;
                    int bg=left+(right-left)*x/(width-1);
                    int delta=Math.Abs(Brightness(dxg,size,x,y)-bg);
                    if((width==75&&row<4)||(width==60&&row<2))delta=0;
                    if(delta>=24)break;
                    SetAlpha(dxg,size,x,y,Math.Max(0,delta-9));
                }
            }
        }
    }
    static int[] RGB565(int c){
        return new[]{(c>>11)*255/31,((c>>5)&63)*255/63,(c&31)*255/31};
    }
    static int Pack565(int[] rgb){
        return ((rgb[0]*31+127)/255<<11)|((rgb[1]*63+127)/255<<5)|((rgb[2]*31+127)/255);
    }
    static int Distance(int[] a,int[] b){
        int sum=0;
        for(int i=0;i<3;i++){int d=a[i]-b[i];sum+=d*d;}
        return sum;
    }
    static int[][] Palette(int p,int q){
        var a=RGB565(p);var b=RGB565(q);
        var c=new int[3];var d=new int[3];
        for(int j=0;j<3;j++){c[j]=(2*a[j]+b[j])/3;d[j]=(a[j]+2*b[j])/3;}
        return new[]{a,b,c,d};
    }
    static Dictionary<string,byte[]> BuildAwards(string game){
        string source=FindSource(game);
        var result=new Dictionary<string,byte[]>(StringComparer.OrdinalIgnoreCase);
        ImportPack(result,Archive(source,"TOKENS"),28,64,37,37);
        ImportPack(result,Archive(source,"SHIELDS"),7,128,75,75);
        ImportPack(result,Archive(source,"CUPS"),14,64,60,44);
        CheckData(result.Count==49&&AwardNames().All(result.ContainsKey),source);
        return result;
    }
}
