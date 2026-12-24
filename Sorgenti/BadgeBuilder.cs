using System;
using System.IO;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.IO.Compression;

// Original 56 px menu discs in the native DXG / DXT3 texture format.
public static class BadgeBuilder {
    const int Size=64, Used=56;
    // Draw the pictogram on the menu disc.
    static readonly Brush Ink=Brushes.Black, Paper=Brushes.White;
    static void Shape(Graphics g,Brush brush,params int[] xy){
        var points=new Point[xy.Length/2];
        for(int i=0;i<points.Length;i++)points[i]=new Point(xy[2*i],xy[2*i+1]);
        g.FillPolygon(brush,points);
    }
    static void Wheel(Graphics g,float x,float y,float r,bool spokes){
        g.FillEllipse(Paper,x-r-1,y-r-1,2*r+2,2*r+2);
        g.FillEllipse(Ink,x-r,y-r,2*r,2*r);
        float h=r*.57f;
        g.FillEllipse(Paper,x-h,y-h,2*h,2*h);
        if(spokes)for(int i=0;i<4;i++){
            double a=i*Math.PI/4;float dx=(float)Math.Cos(a)*h,dy=(float)Math.Sin(a)*h;
            g.DrawLine(Pens.Black,x-dx,y-dy,x+dx,y+dy);
        }
        g.FillEllipse(Ink,x-1,y-1,2,2);
    }
    static void Letter(Graphics g,string text,int x,int y,int size){
        using(var f=new Font("Arial",size,FontStyle.Bold|FontStyle.Italic,GraphicsUnit.Pixel))
            g.DrawString(text,f,Ink,x,y,StringFormat.GenericTypographic);
    }
    static void Coupe(Graphics g){
        Shape(g,Ink,5,30,9,26,17,24,24,18,33,18,39,23,47,24,50,27,48,31,8,32);
        Shape(g,Paper,19,24,25,20,29,20,28,24);
        Shape(g,Paper,30,24,31,20,33,20,37,23);
        g.DrawLine(Pens.White,19,28,36,26);
        Wheel(g,14,31,4,false);Wheel(g,40,30,4,false);
    }
    static void DrawMark(Graphics g,int theme){
        g.SmoothingMode=SmoothingMode.AntiAlias;
        using(var pen=new Pen(Color.Black,1.7f)){
            pen.LineJoin=LineJoin.Round;
            switch(theme){
            case 0: // Brass-era tourer with raised hood, lantern and running board
                Shape(g,Ink,6,30,9,25,16,24,16,15,12,15,13,12,31,12,33,15,30,16,31,23,39,24,40,28,45,28,47,31,44,33,11,34);
                Shape(g,Paper,18,16,23,16,23,22,18,22);
                Shape(g,Paper,25,16,28,16,29,22,25,22);
                g.DrawLine(Pens.White,17,29,30,29);g.FillRectangle(Ink,41,23,3,4);
                Wheel(g,13,33,5,true);Wheel(g,39,33,5,true);break;
            case 1: // Rippling field and ribbon stripes
                using(var wave=new GraphicsPath()){
                    wave.AddBezier(10,17,20,11,31,23,44,16);
                    wave.AddLine(44,16,42,36);wave.AddBezier(42,36,30,42,21,30,10,37);
                    wave.CloseFigure();g.FillPath(Ink,wave);
                    var state=g.Save();g.SetClip(wave);
                    using(var stripe=new Pen(Color.White,1.7f)){
                        for(int y=19;y<=37;y+=4)g.DrawBezier(stripe,y<28?24:8,y,22,y-5,33,y+7,46,y-2);
                    }
                    for(int y=17;y<=24;y+=4)for(int x=13;x<23;x+=4)g.FillEllipse(Paper,x,y+(x%3),2,2);
                    g.Restore(state);
                }break;
            case 2: // Short-bed pickup with recessed cab glass and separate axles
                Shape(g,Ink,5,30,7,24,14,23,19,16,29,16,31,24,48,23,48,31,44,33,8,33);
                Shape(g,Paper,16,23,21,18,26,18,27,23);g.DrawLine(Pens.White,30,27,46,26);
                g.FillRectangle(Paper,24,26,3,1);Wheel(g,13,33,4.7f,false);Wheel(g,40,33,4.7f,false);break;
            case 3: // Two offset fastbacks in three-quarter silhouette
                var back=g.Save();g.TranslateTransform(8,0);g.ScaleTransform(.8f,.8f);Coupe(g);g.Restore(back);
                var front=g.Save();g.TranslateTransform(-1,7);Coupe(g);g.Restore(front);break;
            case 4: // Swept orbit around a cartographic globe
                g.FillEllipse(Ink,13,13,29,29);
                Shape(g,Paper,18,19,23,16,29,16,27,20,23,22,23,25,19,25,21,28,18,27,16,23);
                Shape(g,Paper,22,28,28,29,30,32,27,35,25,40,23,36);
                Shape(g,Paper,32,20,36,18,39,22,37,26,33,25,35,30,32,34,29,29,29,25);
                var orbit=g.Save();g.TranslateTransform(28,28);g.RotateTransform(-28);
                using(var halo=new Pen(Color.White,3.8f))g.DrawArc(halo,-23,-7,46,14,0,180);
                g.DrawArc(pen,-23,-7,46,14,-28,226);g.Restore(orbit);break;
            case 5:
                Letter(g,"FOCUS",9,14,10);g.FillRectangle(Ink,11,27,10,2);
                Letter(g,"GT",22,25,16);Shape(g,Ink,11,32,20,32,17,35,8,35);break;
            case 6: // Rally vehicle above two jagged ridges and a winding switchback
                var car=g.Save();g.TranslateTransform(6,5);g.ScaleTransform(.82f,.62f);Coupe(g);g.Restore(car);
                Shape(g,Ink,7,40,19,28,23,31,30,24,47,40);
                Shape(g,Paper,24,32,30,26,35,32,30,30,28,32);
                using(var road=new Pen(Color.White,1.6f))g.DrawBezier(road,29,33,18,35,38,35,24,40);break;
            case 7: // Heavy axle with twin tyres and dimension arrows
                g.FillRectangle(Ink,13,23,30,5);g.FillEllipse(Ink,22,20,12,10);
                for(int x=11;x<=38;x+=27){g.FillRectangle(Ink,x,16,7,18);
                    for(int y=18;y<33;y+=4)g.DrawLine(Pens.White,x+1,y+1,x+4,y);}
                g.DrawLine(pen,13,38,43,38);Shape(g,Ink,11,38,17,35,17,41);Shape(g,Ink,45,38,39,35,39,41);break;
            case 8:
                g.DrawArc(pen,11,12,34,31,190,126);g.DrawArc(pen,11,12,34,31,8,107);
                Letter(g,"GT",12,16,20);Shape(g,Ink,14,35,31,35,28,38,11,38);
                Shape(g,Ink,33,35,39,35,36,38,30,38);break;
            }
        }
    }
    public static void Main(string[] args){
        for(int i=0;i<9;i++){
            using(var mark=new System.Drawing.Bitmap(224,224)){
                using(var g=System.Drawing.Graphics.FromImage(mark)){
                    g.Clear(System.Drawing.Color.White);g.ScaleTransform(4,4);DrawMark(g,i);
                }
                Build(Path.Combine(args[0],"F71C"+i+".dxg"),mark);
            }
        }
    }
    static int Tone(double x,double y,System.Drawing.Bitmap mark){
        double dx=x-28,dy=y-28;
        double edge=26-Math.Sqrt(dx*dx+dy*dy);
        if(edge<0)return 0;
        if(edge<1.6||mark.GetPixel((int)(4*x),(int)(4*y)).R<128)return 1;
        return 2;
    }
    static void Build(string path,System.Drawing.Bitmap mark) {
        byte[] raw=new byte[36+Size*Size];
        int[] header={Size,Size,Used,Used,1,1,1,1,Size*Size};
        Buffer.BlockCopy(header,0,raw,0,36);
        for(int by=0;by<Size;by+=4)for(int bx=0;bx<Size;bx+=4){
            int p=36+(by/4*(Size/4)+bx/4)*16;
            ushort edge=0x1062,fill=0xffff;
            BitConverter.GetBytes(edge).CopyTo(raw,p+8);BitConverter.GetBytes(fill).CopyTo(raw,p+10);
            for(int i=0;i<16;i++){
                int x=bx+i%4,y=by+i/4,bright=0,n=0;
                for(int yy=0;yy<4;yy++)for(int xx=0;xx<4;xx++){
                    int tone=Tone(x+(xx+.5)/4,y+(yy+.5)/4,mark);
                    if(tone!=0)n++;if(tone==1)bright++;
                }
                raw[p+i/2]|=(byte)(((n*15+8)/16)<<(4*(i%2)));
                int idx=bright*6>=n*5?0:bright*6>=n*3?2:bright*6>=n?3:1;
                raw[p+12+i/4]|=(byte)(idx<<(2*(i%4)));
            }
        }
        uint a=1,b=0;foreach(byte v in raw){a=(a+v)%65521;b=(b+a)%65521;}
        using(var file=File.Create(path)){
            file.Write(BitConverter.GetBytes(raw.Length),0,4);file.WriteByte(120);file.WriteByte(156);
            using(var z=new DeflateStream(file,CompressionMode.Compress,true))z.Write(raw,0,raw.Length);
            file.WriteByte((byte)(b>>8));file.WriteByte((byte)b);file.WriteByte((byte)(a>>8));file.WriteByte((byte)a);
        }
    }
}
