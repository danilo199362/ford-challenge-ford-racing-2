using System;
using System.IO;
using System.Text;
using System.Linq;
using System.Collections.Generic;

// Convert the player's local FR3 resources at install time.
// The reward screen sizes each picture from its DXG header.
internal sealed partial class Installer {
    static readonly string[] CarKeys="modeltd modelad galax64d falcxbd caprib tbird66d capmk3d mondd pumad conv46d light04d ranchd fairlnd rs200d escortd 48f1d fr100d focaird escorrsd sierraa gt70d falcd mustgtrd 05mustd".Split(' ');
    // Contours in the 119 x 87 source frame, in X00..X23 order.
    // The even-odd rule leaves gaps between wheels and under the spoiler.
    static readonly string[] Contours={
        "18,60 20,52 23,49 19,48 30,44 35,46 35,49 37,49 37,42 41,40 46,40 46,21 45,18 47,13 59,9 70,10 88,9 93,10 92,29 90,36 93,36 95,31 97,32 96,35 100,36 101,46 99,55 96,58 93,56 91,49 73,59 71,71 67,79 63,81 59,80 57,76 51,75 49,72 49,64 45,64 41,66 37,65 37,62 33,62 30,69 26,72 20,70 18,65;35,52 36,58 40,58 39,53;34,55 34,60 36,60 36,54", // modeltd
        "11,56 16,57 20,48 16,46 20,43 28,40 30,34 34,35 36,40 38,39 38,31 43,28 47,28 46,22 49,23 51,27 51,9 55,8 82,10 85,12 88,10 92,10 92,17 101,18 102,20 98,26 100,29 107,30 111,34 111,41 108,42 107,52 104,56 101,56 98,54 90,57 81,54 79,68 74,78 70,81 65,80 62,77 61,70 48,69 31,66 29,71 22,71 18,68 16,62 11,60", // modelad
        "10,45 17,39 43,30 43,26 46,26 49,29 54,19 57,18 86,20 98,21 109,24 110,29 109,38 102,39 98,46 80,59 76,60 71,69 66,71 51,70 40,69 29,66 27,62 13,58 10,52", // galax64d
        "8,48 10,43 33,33 38,31 36,28 42,28 50,19 61,16 91,16 109,21 112,28 109,32 108,42 104,47 99,47 88,54 80,58 76,69 72,72 67,72 62,70 57,70 33,66 24,64 20,60 9,58", // falcxbd
        "10,45 14,43 32,36 43,31 41,25 44,24 47,26 51,18 60,15 80,14 98,16 109,22 111,31 108,37 105,47 101,50 95,50 80,60 78,66 73,72 68,72 64,70 31,66 23,63 21,61 11,57", // caprib
        "7,44 14,41 36,31 47,29 44,26 47,24 53,17 58,16 73,16 84,18 100,22 111,23 113,27 110,38 107,41 103,48 98,49 84,59 81,59 77,68 72,73 67,73 63,70 27,66 21,63 19,59 10,57", // tbird66d
        "9,53 11,45 15,42 28,40 34,34 47,29 41,26 41,24 45,23 47,25 52,18 56,16 82,15 98,16 103,20 107,20 110,31 107,33 105,45 102,50 96,50 80,60 77,60 75,68 70,73 65,73 61,70 34,67 23,63 21,60 10,58", // capmk3d
        "10,58 12,45 16,41 24,39 37,31 41,30 38,26 41,23 44,25 52,18 61,12 86,12 93,13 98,16 104,16 110,20 110,31 108,36 106,44 103,48 99,48 81,60 78,68 74,72 69,72 65,71 56,74 45,74 27,71 18,67 16,64 11,62", // mondd
        "11,60 12,48 16,41 31,31 32,26 37,26 42,20 51,14 69,10 88,13 97,17 104,22 107,31 104,45 101,48 96,48 80,57 77,67 74,70 69,71 62,71 58,73 40,72 21,69 18,65 12,64", // pumad
        "10,42 27,36 36,31 42,29 40,22 43,22 49,12 59,11 76,12 84,14 86,16 97,17 103,20 106,24 109,27 111,39 107,40 105,48 100,51 97,50 80,61 76,61 73,69 69,77 64,77 60,72 23,69 20,65 20,60 14,60 11,54", // conv46d
        "12,53 13,40 20,37 29,30 34,28 33,23 38,22 40,24 48,14 54,12 85,12 91,13 94,17 104,18 107,23 105,40 102,48 93,49 80,60 77,67 72,73 65,73 61,71 54,72 32,69 23,65 18,62 13,59", // light04d
        "7,50 10,43 22,37 38,31 42,30 41,26 45,25 50,20 56,16 65,16 85,18 110,20 113,23 110,31 106,37 104,45 101,48 94,48 79,57 76,68 71,71 65,71 60,68 37,67 23,64 19,60 12,58", // ranchd
        "9,41 14,38 34,31 45,29 52,19 56,17 77,18 112,20 113,28 108,34 105,41 100,47 95,48 81,58 78,59 75,65 70,70 62,70 47,67 31,64 23,62 20,59 11,56", // fairlnd
        "10,61 12,48 17,41 36,33 35,28 40,28 49,20 51,18 62,15 62,12 87,12 92,15 108,15 109,29 106,31 106,43 103,49 99,50 84,61 80,63 77,69 72,74 67,74 61,76 51,76 30,72 13,68", // rs200d
        "11,45 14,43 20,40 39,31 37,28 42,28 50,17 61,13 82,12 92,14 97,17 101,23 109,24 109,33 105,38 103,46 101,50 96,51 80,61 76,68 71,74 65,74 61,70 22,65 19,61 12,58", // escortd
        "13,59 16,58 16,42 21,40 25,36 42,29 45,15 49,12 65,9 85,11 89,14 90,23 106,23 107,32 105,44 102,50 99,52 92,51 80,61 78,69 72,76 66,76 60,71 39,69 25,68 14,64", // 48f1d
        "16,50 21,43 31,34 41,29 48,13 59,11 79,11 88,14 90,23 106,22 106,30 109,33 107,45 103,50 99,50 81,64 76,72 69,74 63,75 25,68 20,66", // fr100d
        "14,61 15,47 23,38 30,32 36,29 36,25 40,24 49,16 56,12 75,10 88,11 101,14 105,18 108,30 108,38 105,47 100,49 95,49 81,60 77,69 73,72 67,72 55,75 46,74 23,70 17,67", // focaird
        "12,56 18,47 29,40 38,33 36,29 41,29 51,18 63,16 70,13 86,10 102,11 101,15 98,18 105,22 108,27 106,40 103,49 98,51 95,51 80,63 76,70 71,74 67,74 63,76 44,75 22,70 16,68 16,63", // escorrsd
        "10,53 15,44 25,37 36,31 36,25 40,25 51,16 62,12 71,10 105,11 105,15 100,16 107,20 109,29 106,32 105,42 101,48 95,48 80,59 76,67 71,72 64,72 58,75 45,74 20,70 13,67", // sierraa
        "9,51 11,43 21,35 37,31 39,27 49,18 57,16 74,16 84,17 96,20 109,27 108,33 105,43 101,49 95,49 80,59 77,65 73,71 67,71 64,69 50,69 24,64 14,60", // gt70d
        "9,53 12,45 19,39 35,31 34,27 39,27 51,17 62,12 77,11 91,12 99,16 110,17 112,28 110,34 108,44 104,48 98,49 81,60 76,70 71,73 65,73 60,75 45,75 19,71 11,67", // falcd
        "11,49 18,43 30,36 40,33 40,29 44,27 51,20 57,18 67,18 68,16 71,12 110,14 109,17 93,16 93,20 103,22 106,28 104,38 101,43 98,50 94,51 80,62 76,69 71,73 63,74 36,70 23,68 16,64 11,59;72,15 72,18 84,19 84,15;86,16 86,20 91,20 91,16", // mustgtrd
        "11,53 13,45 21,38 37,30 40,28 40,25 44,23 54,17 60,15 103,17 108,20 109,32 107,35 106,44 103,49 96,50 80,60 77,69 72,74 66,74 62,72 50,73 26,69 18,66 13,62", // 05mustd
    };
    static int Clamp(double v){return Math.Max(0,Math.Min(255,(int)Math.Round(v)));}
    static int[,,] DecodeSurface(byte[] src,int start,int stride,int width,int height,bool dxt1){
        var pixels=new int[width,height,3];
        for(int y=0;y<height;y+=4)for(int x=0;x<width;x+=4){
            int b=start+(y/4*stride/4+x/4)*(dxt1?8:16)+(dxt1?0:8);
            int p=BitConverter.ToUInt16(src,b),q=BitConverter.ToUInt16(src,b+2);
            var pal=Palette(p,q);
            if(dxt1&&p<=q)for(int j=0;j<3;j++){
                pal[2][j]=(pal[0][j]+pal[1][j])/2;pal[3][j]=0;
            }
            for(int i=0;i<16;i++){
                int u=x+i%4,v=y+i/4;if(u>=width||v>=height)continue;
                int k=src[b+4+i/4]>>(2*(i%4))&3;
                for(int j=0;j<3;j++)pixels[u,v,j]=pal[k][j];
            }
        }
        return pixels;
    }
    static int Sample(int[,,] src,double x,double y,int j){
        int u=(int)x,v=(int)y;
        double fx=x-u,fy=y-v;
        return Clamp((src[u,v,j]*(1-fx)+src[u+1,v,j]*fx)*(1-fy)
                    +(src[u,v+1,j]*(1-fx)+src[u+1,v+1,j]*fx)*fy);
    }
    static byte[] EncodePreview(int[,,] pixels){
        int w=pixels.GetLength(0),h=pixels.GetLength(1),height=h<=128?128:256;
        byte[] raw=new byte[36+256*height];
        Buffer.BlockCopy(new[]{256,height,w,h,1,1,1,1,256*height},0,raw,0,36);
        for(int y=0;y<h;y+=4)for(int x=0;x<w;x+=4){
            int b=Block(256,x,y),far=-1,p=0,q=0;
            var colours=new int[16][];
            for(int i=0;i<16;i++){
                int u=x+i%4,v=y+i/4;
                if(u>=w||v>=h||pixels[u,v,3]==0)continue;
                var c=colours[i]=new[]{pixels[u,v,0],pixels[u,v,1],pixels[u,v,2]};
                SetAlpha(raw,256,u,v,pixels[u,v,3]);
                for(int k=0;k<=i;k++)if(colours[k]!=null){
                    int dist=Distance(c,colours[k]);
                    if(dist>far){far=dist;p=Pack565(c);q=Pack565(colours[k]);}
                }
            }
            if(far<0)continue;
            if(p<q){int tmp=p;p=q;q=tmp;}
            raw[b+8]=(byte)p;raw[b+9]=(byte)(p>>8);
            raw[b+10]=(byte)q;raw[b+11]=(byte)(q>>8);
            var pal=Palette(p,q);
            for(int i=0;i<16;i++)if(colours[i]!=null){
                int pick=0;
                for(int k=1;k<4;k++)if(Distance(colours[i],pal[k])<Distance(colours[i],pal[pick]))pick=k;
                raw[b+12+i/4]|=(byte)(pick<<(2*(i%4)));
            }
        }
        return Compress(raw);
    }
    // Two native DXT3 surfaces on one FR2 reward button. Keep the 80x130
    // scene and the visible 122x122 map at 1:1, including their alpha.
    // Copy whole compressed blocks so the installer never resamples either.
    static byte[] LayoutPreview(byte[] pack,string dir,string scene,string map){
        int frame=-1;
        CheckData(ReadInt(pack,0)==28,scene);
        for(int i=0;i<28;i++){
            int entry=16+16*i;
            string key=Encoding.ASCII.GetString(pack,entry+4,12).TrimEnd('\0');
            if(!key.Equals(scene,StringComparison.OrdinalIgnoreCase))continue;
            int offset=ReadInt(pack,entry);
            CheckData(offset>=0&&offset%32896==0&&offset/32896<28,scene);
            frame=512+offset;
            break;
        }
        CheckData(frame>=0&&ReadInt(pack,frame+8)==128&&ReadInt(pack,frame+12)==256&&
            ReadInt(pack,frame+16)==80&&ReadInt(pack,frame+20)==130&&ReadInt(pack,frame+40)==32768,scene);
        string file=Path.Combine(dir,@"GRAPHICS\GAME\TRACKS2",map+".dxg");
        byte[] layout=Inflate(file,36+65536);
        CheckData(ReadInt(layout,0)==256&&ReadInt(layout,4)==256&&ReadInt(layout,8)==160&&
            ReadInt(layout,12)==160&&ReadInt(layout,32)==65536,file);
        byte[] raw=new byte[36+65536];
        Buffer.BlockCopy(new[]{256,256,232,140,1,1,1,1,65536},0,raw,0,36);
        // The direction arrow is baked into the top four DXT block rows.
        // Centre the remaining photo without stretching or recompressing.
        // OvalA and OvalB are shared between directions and carry no arrow.
        int skip=scene=="OVALA"||scene=="OVALB"?0:16;
        int top=4+skip/2;
        for(int y=skip;y<132;y+=4)
            Buffer.BlockCopy(pack,frame+128+y*128,raw,Block(256,4,top+y-skip),80*4);
        for(int y=0;y<128;y+=4)
            Buffer.BlockCopy(layout,Block(256,16,28+y),raw,Block(256,100,8+y),128*4);
        for(int x=4;x<84;x++)for(int y=top+130-skip;y<top+132-skip;y++)SetAlpha(raw,256,x,y,0);
        return Compress(raw);
    }
    static byte[] TokenPreview(string source,string id){
        string file=Path.Combine(source,@"3DDATA\UI","TOK_"+id,"textures.DXT");
        string family=id.Substring(0,id.Length-1);
        string prefix=family=="MUS"?"MUSTANG":family=="TBR"?"THUNDER":family=="TRK"?"TRUCK":family=="CON"?"CONCEPT":family;
        string key=prefix+"_"+id.Last()+"_STAR";
        // Two 1024-byte palettes, directory, named DXT1 surface with mipmaps.
        int n=key.Length+1,t=2076+n;
        var b=Inflate(file,t+28+43688);
        CheckData(ReadInt(b,0)==2&&ReadInt(b,2060)==1&&ReadInt(b,2072)==n&&
            Encoding.ASCII.GetString(b,2076,n)==key+"\0"&&ReadInt(b,t)==1&&ReadInt(b,t+4)==6&&
            ReadInt(b,t+12)==256&&ReadInt(b,t+16)==256,file);
        var src=DecodeSurface(b,t+28,256,256,256,true);
        const int size=148;
        var dst=new int[size,size,4];
        // The circular face occupies the middle 228 texels. Ignore the
        // surrounding side-wall UVs. Filter the original level, not a mip.
        for(int y=0;y<size;y++)for(int x=0;x<size;x++){
            double dx=x-73.5,dy=y-73.5,r=Math.Sqrt(dx*dx+dy*dy);
            double a=Math.Max(0,Math.Min(1,72.5-r));
            if(a==0)continue;
            double u=127.5+dx*114/72,v=127.5+dy*114/72;
            for(int j=0;j<3;j++){
                int total=0;
                for(int i=0;i<4;i++)total+=Sample(src,u+(i%2-.5)*.8,v+(i/2-.5)*.8,j);
                dst[x,y,j]=Clamp(138+(total*.25-158)*1.12);
            }
            dst[x,y,3]=(int)Math.Round(15*a);
        }
        return EncodePreview(dst);
    }
    static double[,] Coverage(string shape,out double cx,out double cy,out double scale){
        const int ss=4;
        var alpha=new double[165,98];
        var loops=shape.Split(';').Select(s=>s.Split(' ').Select(pair=>pair.Split(',').Select(Int32.Parse).ToArray()).ToArray()).ToArray();
        var points=loops[0];
        int x0=points.Min(pt=>pt[0]),x1=points.Max(pt=>pt[0]);
        int y0=points.Min(pt=>pt[1]),y1=points.Max(pt=>pt[1]);
        cx=(x0+x1)*.5;cy=(y0+y1)*.5;
        scale=Math.Min(121.0/(x1-x0),79.0/(y1-y0));
        var cuts=new List<double>();
        for(int y=0;y<98*ss;y++){
            double v=cy+((y+.5)/ss-49)/scale;
            cuts.Clear();
            foreach(var loop in loops){
                var p=loop.Last();
                foreach(var q in loop){
                    if((p[1]>v)!=(q[1]>v))cuts.Add(p[0]+(v-p[1])*(q[0]-p[0])/(q[1]-p[1]));
                    p=q;
                }
            }
            cuts.Sort();
            for(int k=0;k<cuts.Count;k+=2){
                int l=(int)Math.Ceiling((82.5+(cuts[k]-cx)*scale)*ss-.5);
                int r=(int)Math.Ceiling((82.5+(cuts[k+1]-cx)*scale)*ss-.5);
                for(int x=l;x<r;x++)alpha[x/ss,y/ss]+=1.0/(ss*ss);
            }
        }
        return alpha;
    }
    static byte[] CarPreview(byte[] pack,int id){
        string key=CarKeys[id];
        int start=-1;
        CheckData(ReadInt(pack,0)==186,"MATRIX");
        for(int i=16;i<2992;i+=16)
            if(Encoding.ASCII.GetString(pack,i+4,12).TrimEnd('\0').ToLowerInvariant()==key){
                int offset=ReadInt(pack,i);
                CheckData(offset>=0&&offset%16512==0&&offset/16512<186,key);
                start=3072+offset;break;
            }
        CheckData(start>=0&&ReadInt(pack,start+8)==128&&ReadInt(pack,start+12)==128&&
            ReadInt(pack,start+16)==119&&ReadInt(pack,start+20)==87&&ReadInt(pack,start+40)==16384,key);
        var src=DecodeSurface(pack,start+128,128,119,87,false);
        double cx,cy,scale;
        var mask=Coverage(Contours[id],out cx,out cy,out scale);
        var dst=new int[165,98,4];
        int[] gold={255,227,126};
        var kernel=new double[145];for(int i=0;i<kernel.Length;i++)kernel[i]=Math.Exp(-i/22.0);
        for(int y=0;y<98;y++)for(int x=0;x<165;x++){
            double a=mask[x,y],light=0;
            if(a<1)for(int v=Math.Max(0,y-8);v<=Math.Min(97,y+8);v++)
                for(int u=Math.Max(0,x-8);u<=Math.Min(164,x+8);u++)
                    light=Math.Max(light,mask[u,v]*kernel[(x-u)*(x-u)+(y-v)*(y-v)]);
            double glow=(1-a)*.79*light,opacity=a+glow;
            if(opacity<1.0/30)continue;
            for(int j=0;j<3;j++){
                int rgb=a>0?Sample(src,cx-.5+(x-82)/scale,cy-.5+(y-48.5)/scale,j):0;
                dst[x,y,j]=Clamp((a*rgb+glow*gold[j])/opacity);
            }
            dst[x,y,3]=(int)Math.Round(15*opacity);
        }
        return EncodePreview(dst);
    }
}
