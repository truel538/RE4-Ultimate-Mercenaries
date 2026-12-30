// ---- las fotos de los cuatro mapas del juego: son las de su propio menu, sacadas del juego instalado. La muestra de "Pantalla" sale de ahi tambien. No se reparten ----
// El paquete pesa mucho, asi que se abren solo los pedazos que hacen falta (cada uno de 64 KB se comprime aparte). Quedan en launcher_mapas.dat
static bool pedazo(const u8* d,u32 n,u32 de,u32 cuanto,u8* o){
    const u32* h=(const u32*)d; if(n>28&&h[0]!=0x584C4452){ if(de>n||cuanto>n-de) return false; memcpy(o,d+de,cuanto); return true; }
    if(n<28||20+8*(U64)h[4]>n||h[4]>8192||de>h[2]||cuanto>h[2]-de) return false; u8 *b=(u8*)pl_pide(66000),*t=(u8*)pl_pide(200000); bool ok=b&&t;
    for(u32 i=de>>16;ok&&i<h[4]&&i<=(de+cuanto-1)>>16;i++){ u32 cs=h[5+2*i],of=h[6+2*i],ul=h[2]-(i<<16)<65536?h[2]-(i<<16):65536; U64 a=20+(U64)(of&~1u); if(a>n){ ok=false; break; } if(!(of&1)){ if(a+ul>n){ ok=false; break; } memcpy(b,d+a,ul); }
        else{ if(cs>n-a) cs=(u32)(n-a); const u8* s=d+a; u32 q=0,k=0; while(q+5<=cs){ u32 cl; if(s[q]==0xFF){ cl=s[q+3]<<8|s[q+4]; q+=5; } else{ cl=s[q]<<8|s[q+1]; q+=2; } if(!cl||q+cl>cs||k+cl>199000) break; memcpy(t+k,s+q,cl); k+=cl; q+=cl; } if(!z_lzx(t,k,b,ul)){ ok=false; break; } }
        u32 x=i<<16,y=x+ul,m=de>x?de:x,M=de+cuanto<y?de+cuanto:y; if(M>m) memcpy(o+(m-de),b+(m-x),M-m); }
    pl_suelta(b); pl_suelta(t); return ok; }
// una TGA de 32 bits o una DDS (DXT1, DXT3, DXT5 o sin comprimir), entera y en ARGB
static u32* abreImagen(const u8* q,u32 n,u32* W_,u32* H_){
    u32 w,h; if(n>128&&*(const u32*)q==0x20534444){ u32 t=*(const u32*)(q+84); if(!t&&*(const u32*)(q+88)==32&&*(const u32*)(q+92)==0xFF0000){ h=*(const u32*)(q+12); w=*(const u32*)(q+16); if(!w||!h||w>4096||h>4096||128+(U64)w*h*4>n) return 0; u32* r=(u32*)pl_pide((u64)w*h*4); if(!r) return 0; memcpy(r,q+128,(u64)w*h*4); *W_=w; *H_=h; return r; } bool d3=t==0x33545844,d5=t==0x35545844||d3; if(!d5&&t!=0x31545844) return 0; h=*(const u32*)(q+12); w=*(const u32*)(q+16); u32 bt=d5?16:8,bw=(w+3)/4; if(!w||!h||w>4096||h>4096||128+(U64)bw*((h+3)/4)*bt>n) return 0;
        u32* r=(u32*)pl_pide((u64)w*h*4); if(!r) return 0; for(u32 y=0;y<h;y+=4) for(u32 x=0;x<w;x+=4){ const u8 *e=q+128+(U64)(y/4*bw+x/4)*bt,*c=d5?e+8:e; u32 a=c[0]|c[1]<<8,b=c[2]|c[3]<<8,P[4],A[8]; int C0[3]={(int)(a>>11)*255/31,(int)(a>>5&63)*255/63,(int)(a&31)*255/31},C1[3]={(int)(b>>11)*255/31,(int)(b>>5&63)*255/63,(int)(b&31)*255/31};
            for(int k=0;k<4;k++){ int m[3]; for(int i=0;i<3;i++) m[i]=k==0?C0[i]:k==1?C1[i]:d5||a>b?(k==2?(2*C0[i]+C1[i])/3:(C0[i]+2*C1[i])/3):k==2?(C0[i]+C1[i])/2:0; P[k]=(u32)(m[0]<<16|m[1]<<8|m[2])|(!d5&&a<=b&&k==3?0:0xFF000000u); }
            U64 bi=0; if(d5){ for(int i=0;i<6;i++) bi|=(U64)e[2+i]<<(8*i); A[0]=e[0]; A[1]=e[1]; for(int i=2;i<8;i++) A[i]=A[0]>A[1]?((8-i)*A[0]+(i-1)*A[1])/7:i<6?((6-i)*A[0]+(i-1)*A[1])/5:i==6?0:255; }
            for(u32 j=0;j<4&&y+j<h;j++) for(u32 i=0;i<4&&x+i<w;i++){ u32 v=P[c[4+j]>>(2*i)&3]; if(d3) v=(v&0xFFFFFF)|(u32)(e[2*j+i/2]>>(i&1?4:0)&15)*17<<24; else if(d5) v=(v&0xFFFFFF)|A[(u32)(bi>>(3*(4*j+i)))&7]<<24; r[(U64)(y+j)*w+x+i]=v; } }
        *W_=w; *H_=h; return r; }
    if(n<18||q[2]!=2||q[16]!=32) return 0; w=q[12]|q[13]<<8; h=q[14]|q[15]<<8; if(!w||!h||w>4096||h>4096||18+q[0]+(U64)w*h*4>n) return 0; u32* r=(u32*)pl_pide((u64)w*h*4); if(!r) return 0; bool vu=!(q[17]&0x20); for(u32 y=0;y<h;y++) memcpy(r+(U64)y*w,q+18+q[0]+(U64)(vu?h-1-y:y)*w*4,w*4); *W_=w; *H_=h; return r; }
// pega un pedazo de p (de y0 a y1) en r, de X,Y con tamano w x h. Al achicar promedia; al agrandar interpola. osc: cuanta luz queda, de 256
static void pegaEn(u32* r,int RW,int RH,const u32* p,u32 pw,float y0,float y1,int X,int Y,int w,int h,int osc){
    float kx=(float)pw/w,ky=(y1-y0)/h; for(int j=mx(0,-Y);j<h&&Y+j<RH;j++) for(int i=mx(0,-X);i<w&&X+i<RW;i++){ float s[4]={0,0,0,0},m=0; float ax=kx>1?i*kx:(i+.5f)*kx-.5f,bx=kx>1?ax+kx:ax+1,ay=y0+(ky>1?j*ky:(j+.5f)*ky-.5f),by=ky>1?ay+ky:ay+1; if(ax<0) ax=0; if(ay<y0) ay=y0; if(bx>pw) bx=(float)pw; if(by>y1) by=y1;
        for(int y=(int)ay;y<by;y++) for(int x=(int)ax;x<bx;x++){ float cx=(x+1<bx?x+1:bx)-(x>ax?x:ax),cy=(y+1<by?y+1:by)-(y>ay?y:ay),k=cx*cy; if(k<=0) continue; u32 v=p[(U64)y*pw+x]; float al=(v>>24)*k; m+=k; s[3]+=al; s[0]+=(v>>16&255)*al; s[1]+=(v>>8&255)*al; s[2]+=(v&255)*al; }
        if(m<=0||s[3]<=0) continue; float al=s[3]/m/255; u32 *d=r+(Y+j)*RW+X+i,o=0; for(int c=0;c<3;c++){ float v=s[c]/s[3]*osc/256,f=(float)(*d>>(16-8*c)&255); o|=(u32)(f+(v-f)*al+.5f)<<(16-8*c); } *d=0xFF000000|o; } }
static u32* g_fsuyo=0; static bool g_fsNuevas=false; static H g_fsHilo=0;
static u32 hiloFotos(void*){
    W r[]={'I','m','a','g','e','P','a','c','k','H','D','\\','3','2','0','0','0','0','0','0','.','p','a','c','k',0},p[LP]; static const char D[]="05123469"; bool hay_=false; for(int i=0;i<8&&!hay_;i++){ r[19]=(W)D[i]; hay_=delJuego(r,p); } if(!hay_) return 0;
    u32 clave=claveDe(p)^0x02,n=0,T=FW*FH*4,TT=4*T+PVW*PVH*4; Ruta ca(g_dir,w_("launcher_mapas.dat")); char* b=leer(ca,&n); if(b&&n==4+TT&&*(u32*)b==clave){ g_fsuyo=(u32*)(b+4); g_fsNuevas=true; return 0; } libera(b);
    u8* d=(u8*)leer(p,&n); if(!d) return 0; u8 *o=(u8*)pl_pide(4+TT),*q=(u8*)pl_pide(0x2000000); u32 of[60]; bool ok=o&&q&&pedazo(d,n,0,240,(u8*)of)&&of[1]>=53&&of[1]<200;
    // las cuatro fotos, y la muestra de "Pantalla": el pueblo de fondo y Leon delante, los dos de este mismo paquete
    for(int i=0;ok&&i<5;i++){ u32 c[4],w=0,h=0,z=of[2+(i<4?49+i:17)]; ok=pedazo(d,n,z,16,(u8*)c)&&c[0]<0x2000000&&pedazo(d,n,z+16,c[0],q); u32 *m=ok?abreImagen(q,c[0],&w,&h):0,*pv=(u32*)(o+4+4*T); if(!m){ ok=i==4; break; }
        if(i<4) pegaEn((u32*)(o+4+i*T),FW,FH,m,w,0,(float)h,0,0,FW,FH,256); if(!i) pegaEn(pv,PVW,PVH,m,w,h*.017f,h*.981f,0,0,PVW,PVH,158);
        if(i==4){ int al=PVH*4/5,an=(int)(w*al/(h*.558f)); pegaEn(pv,PVW,PVH,m,w,h*.069f,h*.627f,(PVW-an)/2,PVH-al,an,al,256); } libera(m); }
    libera(d); libera(q); if(!ok){ libera(o); return 0; } *(u32*)o=clave; escribirB(ca,o,4+TT); g_fsuyo=(u32*)(o+4); g_fsNuevas=true; return 0; }
static void ponFotos(){ if(g_fsuyo){ for(int i=0;i<4;i++) A.suyo[i].foto=g_fsuyo+i*FW*FH; g_prev=g_fsuyo+4*FW*FH; } }
