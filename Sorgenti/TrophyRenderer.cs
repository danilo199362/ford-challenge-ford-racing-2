using System;
using System.IO;
using System.Collections.Generic;

// Render the local PC award meshes at install time. Only the large preview
// uses these files. The browser strip continues to use the FR3 menu icons.
internal sealed partial class Installer {
    static byte[] TrophyPreview(string source,string name){
        return new TrophyRaster().Render(Path.Combine(source,@"3DDATA\UI",name),name.StartsWith("SHD_"));
    }
    sealed class TrophyRaster {
        const int Size=148, Samples=3, Side=Size*Samples;
        readonly double[,] depth=new double[Side,Side];
        readonly int[,,] rgb=new int[Side,Side,3];
        struct Vertex { public double x,y,z,nx,ny,nz,u,v; }
        sealed class Batch {
            public Vertex[] verts;
            public int strips,colour;
            public int[,,] surface;
        }
        static byte[] Data(string path,string file){
            string full=Path.Combine(path,file);
            int size;
            using(var reader=new BinaryReader(File.OpenRead(full)))size=reader.ReadInt32();
            CheckData(size>0&&size<=131072,full);
            return Inflate(full,size);
        }
        static List<int[,,]> Materials(string path){
            byte[] data=Data(path,"textures.DXT");
            int p=checked(12+1024*(ReadInt(data,0)+ReadInt(data,8))+64*ReadInt(data,4));
            int count=ReadInt(data,p);
            CheckData(count>=1&&count<=2,path);
            var result=new List<int[,,]>();
            p+=8;
            for(int i=0;i<count;i++){
                int length=ReadInt(data,p+4);
                CheckData(length>0&&length<128,path);
                p+=8+length;
                int levels=ReadInt(data,p+4),w=ReadInt(data,p+12),h=ReadInt(data,p+16);
                CheckData(ReadInt(data,p)==1&&levels>=4&&levels<=6&&Math.Min(w,h)==(4<<levels)
                    &&Math.Max(w,h)<=256&&(w%4+h%4)==0,path);
                p+=28;
                // Base DXT1 level at the original dimensions, skip only the smaller mip levels.
                result.Add(DecodeSurface(data,p,w,w,h,true));
                for(int l=0;l<=levels;l++)p+=(w*h/2)>>(2*l);
            }
            CheckData(p==data.Length,path);
            return result;
        }
        static int U16(byte[] b,int at){return BitConverter.ToUInt16(b,at);}
        static void Rotate(ref double x,ref double y,ref double z,double yaw,double pitch){
            double s=Math.Sin(yaw),c=Math.Cos(yaw),q=z*c-x*s;
            x=x*c+z*s;
            s=Math.Sin(pitch);c=Math.Cos(pitch);
            z=q*c+y*s;y=y*c-q*s;
        }
        public byte[] Render(string path,bool shield){
            var surfaces=Materials(path);
            byte[] b=Data(path,"3dobjs.XBX"),v=Data(path,"3dobjsp.XBX");
            int count=U16(b,132)+U16(b,148),j=180,k=0;
            CheckData(ReadInt(b,0)==2&&count>0&&count<=64,path);
            double left=1e6,right=-1e6,top=-1e6,bottom=1e6;
            var batches=new List<Batch>();
            for(int n=0;n<count;n++){
                int flags=U16(b,j),tex=U16(b,j+2),num=U16(b,j+4);
                bool plain=tex==65535;
                CheckData((flags&~58)==0xf000&&(plain||tex<surfaces.Count)&&num>=3&&num<=512,path);
                Batch batch=new Batch{verts=new Vertex[num],strips=U16(b,j+6)};
                if(plain)batch.colour=ReadInt(b,j+16);
                else batch.surface=surfaces[tex];
                j+=16+((flags&24)==24?8:0)+(plain?4:0);
                for(int i=0;i<num;i++){
                    int p=k+12*i,r=k+12*num+i*4,t=r+4*num;
                    Vertex a=new Vertex{x=BitConverter.ToSingle(v,p),y=BitConverter.ToSingle(v,p+4),z=BitConverter.ToSingle(v,p+8),
                        nx=unchecked((sbyte)v[r])/127.0,ny=unchecked((sbyte)v[r+1])/127.0,nz=unchecked((sbyte)v[r+2])/127.0};
                    CheckData(Math.Abs(a.x)+Math.Abs(a.y)+Math.Abs(a.z)<1000,path);
                    if(!plain){a.u=BitConverter.ToInt16(v,t)/2048.0;a.v=BitConverter.ToInt16(v,t+2)/2048.0;}
                    // FR3 menu models face +Z with +X pointing left on screen.
                    a.x=-a.x;a.nx=-a.nx;
                    double yaw=shield?0:-0.28,pitch=shield?0:0.145;
                    Rotate(ref a.x,ref a.y,ref a.z,yaw,pitch);
                    Rotate(ref a.nx,ref a.ny,ref a.nz,yaw,pitch);
                    left=Math.Min(left,a.x);right=Math.Max(right,a.x);
                    top=Math.Max(top,a.y);bottom=Math.Min(bottom,a.y);
                    batch.verts[i]=a;
                }
                k+=num*(plain?16:20);
                batches.Add(batch);
            }
            CheckData(k==v.Length&&right>left&&top>bottom,path);
            double scale=(Side-4*Samples)/Math.Max(right-left,top-bottom);
            for(int y=0;y<Side;y++)for(int x=0;x<Side;x++)depth[x,y]=double.NegativeInfinity;
            foreach(Batch batch in batches){
                Vertex[] verts=batch.verts;
                for(int i=0;i<verts.Length;i++){
                    verts[i].x=(verts[i].x-(left+right)*.5)*scale+Side*.5;
                    verts[i].y=((top+bottom)*.5-verts[i].y)*scale+Side*.5;
                }
                for(int part=0;part<batch.strips;part++){
                    int indices=U16(b,j);j+=2;
                    CheckData(indices>=3&&j+2*indices<=b.Length,path);
                    for(int i=2;i<indices;i++){
                        int p=j+i*2;
                        Triangle(batch,verts[U16(b,p-4)],verts[U16(b,p-2)],verts[U16(b,p)]);
                    }
                    j+=indices*2;
                }
            }
            CheckData(j==b.Length,path);
            var dst=new int[Size,Size,4];
            int coverage=0;
            for(int y=0;y<Size;y++)for(int x=0;x<Size;x++){
                int hits=0;
                for(int u=x*Samples;u<(x+1)*Samples;u++)for(int t=y*Samples;t<(y+1)*Samples;t++){
                    if(double.IsNegativeInfinity(depth[u,t]))continue;
                    hits++;for(int c=0;c<3;c++)dst[x,y,c]+=rgb[u,t,c];
                }
                if(hits==0)continue;
                coverage++;
                for(int c=0;c<3;c++)dst[x,y,c]=(dst[x,y,c]+hits/2)/hits;
                dst[x,y,3]=(15*hits+Samples*Samples/2)/(Samples*Samples);
            }
            CheckData(coverage>500,path);
            return EncodePreview(dst);
        }
        static double Coord(double value,int length){
            return Math.Max(0,Math.Min(length-1.001,(value-Math.Floor(value))*length-.5));
        }
        void Triangle(Batch batch,Vertex a,Vertex b,Vertex c){
            double bx=b.x-a.x,by=b.y-a.y,cx=c.x-a.x,cy=c.y-a.y,det=bx*cy-cx*by;
            if(Math.Abs(det)<1e-8)return;
            int x0=(int)Math.Min(a.x,Math.Min(b.x,c.x)),x1=(int)Math.Max(a.x,Math.Max(b.x,c.x));
            int y0=(int)Math.Min(a.y,Math.Min(b.y,c.y)),y1=(int)Math.Max(a.y,Math.Max(b.y,c.y));
            for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
                double dx=x+.5-a.x,dy=y+.5-a.y,t=(dx*cy-dy*cx)/det,r=(dy*bx-dx*by)/det,s=1-t-r;
                if(s<0||t<0||r<0)continue;
                double z=a.z*s+b.z*t+c.z*r;
                if(z<=depth[x,y])continue;
                depth[x,y]=z;
                double nx=a.nx*s+b.nx*t+c.nx*r,ny=a.ny*s+b.ny*t+c.ny*r,nz=a.nz*s+b.nz*t+c.nz*r;
                double len=Math.Sqrt(nx*nx+ny*ny+nz*nz);
                if(len>.001){nx/=len;ny/=len;nz/=len;}
                double light=.55+.65*Math.Max(0,-.45*nx+.58*ny+.68*nz);
                double shine=50*Math.Pow(Math.Max(0,-.24*nx+.31*ny+.92*nz),38);
                // Studio highlights for metal. Keep the printed faces and wood legible.
                if(batch.surface!=null&&batch.surface.GetLength(0)==64){
                    double rx=2*nz*nx,ry=2*nz*ny;
                    double stripe=Math.Cos(5*rx+1.4*ry+.6);
                    light*=.82+.24*stripe+.12*ry;
                    shine+=88*Math.Pow(Math.Max(0,stripe),12)+42*Math.Pow(Math.Max(0,ry),6);
                }
                var tex=batch.surface;
                double u=0,v=0;
                if(tex!=null){
                    u=Coord(a.u*s+b.u*t+c.u*r,tex.GetLength(0));
                    v=Coord(a.v*s+b.v*t+c.v*r,tex.GetLength(1));
                }
                for(int i=0;i<3;i++){
                    int baseColour=tex!=null?Sample(tex,u,v,i):(batch.colour>>(16-8*i))&255;
                    rgb[x,y,i]=Clamp(baseColour*light+shine);
                }
            }
        }
    }
}
