// dibujo por software y controles: igual en Windows y en la prueba de Linux
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
#include "datos.h"
extern "C" void* memcpy(void*,const void*,decltype(sizeof 0)); extern "C" void* memset(void*,int,decltype(sizeof 0));
static inline float mn(float a,float b){ return a<b?a:b; } static inline float mx(float a,float b){ return a>b?a:b; }
static inline float cl(float v,float a,float b){ return v<a?a:v>b?b:v; } static inline float ab(float v){ return v<0?-v:v; }
static inline int piso(float v){ int i=(int)v; return i>v?i-1:i; } static inline int techo(float v){ int i=(int)v; return i<v?i+1:i; }
static inline float raiz(float v){ return v<=0?0:__builtin_sqrtf(v); }
static u32 largo(const char* s){ u32 n=0; while(s[n]) n++; return n; }
static void copia(char* d,const char* s,u32 max){ u32 i=0; for(;s[i]&&i+1<max;i++) d[i]=s[i]; d[i]=0; }
static void pega(char* d,const char* s,u32 max){ u32 n=largo(d); if(n<max) copia(d+n,s,max-n); }
static void numero(char* d,int v,u32 max){ char t[16]; int k=0; bool neg=v<0; u32 x=neg?-v:v; do{ t[k++]=(char)('0'+x%10); x/=10; }while(x); if(neg) t[k++]='-'; char r[16]; int i=0; while(k) r[i++]=t[--k]; r[i]=0; pega(d,r,max); }
static bool igual(const char* a,const char* b){ while(*a&&*a==*b){ a++; b++; } return *a==*b; }
struct Letra{ const short* p; const u16* c; const u16* g; int n; };
enum{ REG,MED,TIT,MONO,CIF,SIG };
static const Letra L_[6]={{Regular_p,Regular_c,Regular_g,Regular_n},{Medium_p,Medium_c,Medium_g,Medium_n},{Titulo_p,Titulo_c,Titulo_g,Titulo_n},{Mono_p,Mono_c,Mono_g,Mono_n},{Cifras_p,Cifras_c,Cifras_g,Cifras_n},{Signos_p,Signos_c,Signos_g,Signos_n}};
struct Lienzo{ u32* p; int W,H; float S; int x0,y0,x1,y1; }; static Lienzo C;
static void recorte(float x,float y,float w,float h){ C.x0=(int)mx(0,piso(x*C.S)); C.y0=(int)mx(0,piso(y*C.S)); C.x1=(int)mn(C.W,techo((x+w)*C.S)); C.y1=(int)mn(C.H,techo((y+h)*C.S)); }
static void sinRecorte(){ C.x0=C.y0=0; C.x1=C.W; C.y1=C.H; }
static inline u32 mezcla(u32 d,u32 c,int a){                // a: 0 a 256
    u32 rb=d&0xFF00FF,g=d&0xFF00; rb+=((((c&0xFF00FF)-rb)*a)>>8); g+=((((c&0xFF00)-g)*a)>>8); return (rb&0xFF00FF)|(g&0xFF00)|0xFF000000; }
static inline u32 rgb(int r,int g,int b){ return (u32)r<<16|(u32)g<<8|(u32)b; }
// rectangulo de puntas redondeadas; borde>0 dibuja solo el contorno
static void caja(float x,float y,float w,float h,float r,u32 c,float a=1,float borde=0){
    float S=C.S; x*=S;y*=S;w*=S;h*=S;r*=S;borde*=S; if(borde>0&&borde<1) borde=1; float hx=w/2,hy=h/2,cx=x+hx,cy=y+hy; r=mn(r,mn(hx,hy));
    int X0=(int)mx(C.x0,piso(x)),X1=(int)mn(C.x1,techo(x+w)),Y0=(int)mx(C.y0,piso(y)),Y1=(int)mn(C.y1,techo(y+h)); int A=(int)(a*256);
    for(int j=Y0;j<Y1;j++){ u32* f=C.p+j*C.W; float qy=ab(j+.5f-cy)-hy+r;
        auto k1=[&](int i){ float qx=ab(i+.5f-cx)-hx+r,ox=mx(qx,0),oy=mx(qy,0),d=(ox>0&&oy>0?raiz(ox*ox+oy*oy):mx(ox,oy))+mn(mx(qx,qy),0)-r; float k=cl(.5f-d,0,1); if(borde>0) k*=cl(d+borde+.5f,0,1); return (int)(k*A); };
        auto va=[&](int a,int b){ for(int i=a;i<b;i++){ int k=k1(i); if(k>0) f[i]=mezcla(f[i],c,k); } };
        float me=hx-r-borde-3; int a=(int)mx(X0,techo(cx-me)),b=(int)mn(X1,piso(cx+me)); if(b-a<8){ va(X0,X1); continue; }      // el medio del renglon tiene un solo valor
        va(X0,a); int k=k1((a+b)/2); if(k>0) for(int i=a;i<b;i++) f[i]=mezcla(f[i],c,k); va(b,X1); } }
static void punto(float x,float y,float r,u32 c,float a=1,float borde=0){ caja(x-r,y-r,2*r,2*r,r,c,a,borde); }
// letras: cobertura exacta por area
static float g_ac[260*260];
static void linea(float* a,int w,int h,float x0,float y0,float x1,float y1){
    if(y0==y1) return; float dir=1; if(y0>y1){ float t=x0;x0=x1;x1=t; t=y0;y0=y1;y1=t; dir=-1; } float dx=(x1-x0)/(y1-y0),x=x0; if(y0<0){ x-=y0*dx; y0=0; }
    int fin=(int)mn(h,techo(y1));
    for(int y=(int)y0;y<fin;y++){ float* l=a+y*w; float dy=mn(y+1,y1)-mx(y,y0),xn=x+dx*dy,d=dy*dir,xa=mn(x,xn),xb=mx(x,xn); int ia=piso(xa),ib=techo(xb); if(ia<0||ib+1>=w){ x=xn; continue; }
        if(ib<=ia+1){ float m=.5f*(x+xn)-ia; l[ia]+=d-d*m; l[ia+1]+=d*m; }
        else{ float s=1/(xb-xa),f=xa-ia,a0=.5f*s*(1-f)*(1-f),g=xb-ib+1,am=.5f*s*g*g; l[ia]+=d*a0;
            if(ib==ia+2) l[ia+1]+=d*(1-a0-am); else{ float a1=s*(1.5f-f); l[ia+1]+=d*(a1-a0); for(int k=ia+2;k<ib-1;k++) l[k]+=d*s; float a2=a1+(ib-ia-3)*s; l[ib-1]+=d*(1-a2-am); } l[ib]+=d*am; }
        x=xn; } }
static const u16* signo(const Letra& L,u32 c){ int a=0,b=L.n-1; while(a<=b){ int m=(a+b)/2; if(L.g[4*m]==c) return L.g+4*m; if(L.g[4*m]<c) a=m+1; else b=m-1; } for(int i=0;i<L.n;i++) if(L.g[4*i]==c) return L.g+4*i; return 0; }
static u32 sig(const char*& s){ u32 c=(u8)*s++; if(c<0x80) return c; int n=c>=0xF0?3:c>=0xE0?2:1; c&=0x3F>>n; while(n--&&*s) c=c<<6|((u8)*s++&0x3F); return c; }
#include "ingles.h"
static float ancho(int f,float t,const char* s,float ex=1,float sep=0){ s=tr(s); float w=0; while(*s){ const u16* g=signo(L_[f],sig(s)); if(g) w+=g[1]*t/2048*ex+sep; } return w; }
static float g_grosor=0;                                    // contorno de las cifras
static void glifo(const Letra& L,const u16* g,float x,float y,float t,float ex,u32 c,float a){
    float k=t*C.S/2048,kx=k*ex; x*=C.S; y*=C.S; float mnx=1e9,mny=1e9,mxx=-1e9,mxy=-1e9; if(!g[3]) return;
    for(int i=0;i<g[3];i++){ const u16* q=L.c+2*(g[2]+i); for(int j=0;j<q[1];j++){ float px=L.p[2*(q[0]+j)]*kx,py=-L.p[2*(q[0]+j)+1]*k; mnx=mn(mnx,px);mxx=mx(mxx,px);mny=mn(mny,py);mxy=mx(mxy,py); } }
    int ox=piso(x+mnx)-1,oy=piso(y+mny)-1,w=techo(x+mxx)-ox+4,h=techo(y+mxy)-oy+2; if(w>=260||h>=260||ox>C.x1||oy>C.y1||ox+w<C.x0||oy+h<C.y0) return;
    for(int i=0;i<w*h;i++) g_ac[i]=0;
    for(int i=0;i<g[3];i++){ const u16* q=L.c+2*(g[2]+i); const short* p=L.p+2*q[0]; int m=q[1]; for(int j=0;j<m;j++){ int n=j+1==m?0:j+1; linea(g_ac,w,h,x+p[2*j]*kx-ox,y-p[2*j+1]*k-oy,x+p[2*n]*kx-ox,y-p[2*n+1]*k-oy); } }
    for(int j=0;j<h;j++){ float s=0; for(int i=0;i<w;i++){ s+=g_ac[j*w+i]; int X=ox+i,Y=oy+j; if(X<C.x0||X>=C.x1||Y<C.y0||Y>=C.y1) continue; float v=mn(ab(s),1); if(v<.004f) continue; u32& d=C.p[Y*C.W+X]; d=mezcla(d,c,(int)(v*a*256)); } } }
static float texto(int f,float t,float x,float y,const char* s,u32 c,int al=0,float a=1,float ex=1,float sep=0){   // y: linea de base; al: 0 izq, 1 centro, 2 der
    s=tr(s); if(al) x-=ancho(f,t,s,ex,sep)*(al==1?.5f:1); while(*s){ const u16* g=signo(L_[f],sig(s)); if(!g) continue; glifo(L_[f],g,x,y,t,ex,c,a); x+=g[1]*t/2048*ex+sep; } return x; }
// texto que se corta con puntos suspensivos si no entra
static void corto(int f,float t,float x,float y,float w,const char* s,u32 c,float a=1){ s=tr(s); if(ancho(f,t,s)<=w){ texto(f,t,x,y,s,c,0,a); return; } char b[300]; copia(b,s,290); u32 n=largo(b); while(n){ n--; while(n&&((u8)b[n]&0xC0)==0x80) n--; b[n]=0; pega(b,"…",300); if(ancho(f,t,b)<=w) break; b[n]=0; } texto(f,t,x,y,b,c,0,a); }
// ---- entrada y controles ----
struct Entrada{ float x,y; bool abajo,apreto,solto; int rueda; u32 letra; int tecla,vk; }; static Entrada E;
enum{ T_BORRA=1,T_ENTER,T_ESC,T_IZQ,T_DER };
static const void *g_act=0,*g_foco=0,*g_capta=0; static const char *g_tit=0,*g_des=0,*g_ini=0; static bool g_mano=false,g_cambio=false; static float g_sy0=0,g_sy1=1e9;   // zona visible para el raton
static const u32 ROJO=0xC41A26,ROJO2=0xE0323E,BLANCO=0xFFFFFF,GRIS=0xB9AEB0,TENUE=0x7E7274;
static bool en(float x,float y,float w,float h){ return E.x>=x&&E.x<x+w&&E.y>=y&&E.y<y+h&&E.y>=g_sy0&&E.y<g_sy1; }
static bool zona(const void* id,float x,float y,float w,float h){ bool s=en(x,y,w,h)&&(!g_act||g_act==id); if(s){ g_mano=true; if(E.apreto){ g_act=id; g_foco=0; } } return s; }
static bool clic(const void* id,float x,float y,float w,float h){ bool s=zona(id,x,y,w,h); return s&&E.solto&&g_act==id; }
static void ayuda(float x,float y,float w,float h,const char* t,const char* d,const char* i){ if(en(x,y,w,h)&&!g_act){ g_tit=t; g_des=d; g_ini=i; } }
static bool boton(const void* id,float x,float y,float w,float h,const char* s,int est=0,bool act=true,int sg=0){   // est: 0 oscuro, 1 rojo, 2 fantasma
    bool r=act&&clic(id,x,y,w,h),so=act&&zona(id,x,y,w,h),pr=so&&g_act==id&&E.abajo; float a=act?1:.4f;
    caja(x,y,w,h,6,est==1?(pr?0xA3141F:so?ROJO2:ROJO):(so?0x3A2024:0x1E1113),est==2&&!so?.35f:est==1?a:.92f*a); if(est!=1) caja(x,y,w,h,6,0xFFFFFF,so?.28f:.16f,1);
    float tw=ancho(MED,14.5f,s)+(sg?20:0),tx=x+(w-tw)/2; if(sg){ char b[5]={(char)(0xE0|sg>>12),(char)(0x80|(sg>>6&63)),(char)(0x80|(sg&63)),0}; texto(SIG,14,tx,y+h/2+5,b,BLANCO,0,a); tx+=20; } texto(MED,14.5f,tx,y+h/2+5.2f,s,BLANCO,0,a); return r; }
static bool llave(bool* v,float x,float y,bool act=true){ bool c=act&&clic(v,x,y,44,24); if(c){ *v=!*v; g_cambio=true; } bool so=act&&zona(v,x,y,44,24); float a=act?1:.4f; caja(x,y,44,24,12,*v?(so?ROJO2:ROJO):0x3A2C2E,a); caja(x,y,44,24,12,0xFFFFFF,.16f*a,1); punto(x+(*v?32:12),y+12,8,0xF2EAEA,a); return c; }
static bool opciones(int* v,float x,float y,float w,const char* const* s,int n){ float cw=w/n; bool c=false; caja(x,y,w,36,7,0x0C0607,.85f); caja(x,y,w,36,7,0xFFFFFF,.18f,1);
    for(int i=0;i<n;i++){ float bx=x+i*cw; bool so=zona(s+i,bx,y,cw,36); if(clic(s+i,bx,y,cw,36)&&*v!=i){ *v=i; c=g_cambio=true; } if(*v==i){ caja(bx+3,y+3,cw-6,30,5,0x5A2229,.95f); caja(bx+3,y+3,cw-6,30,5,0xFFB0B0,.35f,1); } else if(so) caja(bx+3,y+3,cw-6,30,5,0x2C171A,.9f); texto(*v==i?MED:REG,14.5f,bx+cw/2,y+23,s[i],*v==i?BLANCO:GRIS,1); } return c; }
static bool deslizador(int* v,int a,int b,float x,float y,float w,const char* un,const char* cero=0){
    bool so=zona(v,x-8,y-12,w+16,24); int an=*v; if(g_act==v&&E.abajo){ float t=cl((E.x-x)/w,0,1); *v=a+(int)(t*(b-a)+.5f); } if(so&&E.rueda&&g_act==0&&0) *v=(int)cl(*v+E.rueda,a,b);
    float t=(float)(*v-a)/(b-a); caja(x,y-2,w,4,2,0x3A2C2E,1); caja(x,y-2,w*t,4,2,ROJO,1); punto(x+w*t,y,so||g_act==v?8:7,0xD9CFCF); punto(x+w*t,y,so||g_act==v?8:7,ROJO,1,2);
    char s[40]=""; if(cero&&*v==a) copia(s,cero,40); else numero(s,*v,40); caja(x+w+20,y-17,cero?132:76,34,6,0x120A0B,.85f); caja(x+w+20,y-17,cero?132:76,34,6,0xFFFFFF,.16f,1); texto(REG,14.5f,x+w+20+(cero?132:76)-12,y+5,s,0xE6DCDC,2); if(un) texto(REG,13.5f,x+w+(cero?160:104),y+5,un,GRIS); if(*v!=an){ g_cambio=true; return true; } return false; }
static void seccion(float x,float y,const char* s){ texto(MONO,16.5f,x,y,s,0xE9DDDD); }
static void fila(float x,float y,const char* t,const char* d){ texto(REG,15,x,y,t,0xF4ECEC); if(d) texto(REG,13,x,y+19,d,GRIS); }
// ---- color ----
static u32 arcoiris(u32 t,u32 sat){ t%=1536; u32 k=t>>8,f=t&255,c[3]; static const u8 M[6][3]={{3,1,0},{2,3,0},{0,3,1},{0,2,3},{1,0,3},{3,0,2}}; for(int i=0;i<3;i++){ u32 v=M[k][i]==3?255:M[k][i]==1?f:M[k][i]==2?255-f:0; c[i]=255-(255-v)*sat/100; } return c[0]<<16|c[1]<<8|c[2]; }
static u32 deHSV(float h,float s,float v){ u32 c=arcoiris((u32)(h*1535.99f),100); int r[3]; for(int i=0;i<3;i++){ float q=(c>>(16-8*i)&255)/255.f; r[i]=(int)(255*v*(1-s+s*q)+.5f); } return rgb(r[0],r[1],r[2]); }
static void aHSV(u32 c,float* h,float* s,float* v){ float r=(c>>16&255)/255.f,g=(c>>8&255)/255.f,b=(c&255)/255.f,M=mx(r,mx(g,b)),m=mn(r,mn(g,b)),d=M-m; *v=M; if(M>0) *s=d/M; else return; if(d<=0) return; float x=M==r?(g-b)/d:M==g?2+(b-r)/d:4+(r-g)/d; if(x<0) x+=6; *h=mn(x/6,.9999f); }
static void deHex(char* o,u32 c){ static const char X[]="0123456789ABCDEF"; for(int i=0;i<6;i++) o[i]=X[c>>(20-4*i)&15]; o[6]=0; }
// el selector: cuadro de saturacion y brillo, y al lado la barra de tonos
static float g_h=.58f,g_s=.7f,g_v=.6f; static int g_idSV,g_idH;
static bool selector(u32* c,float x,float y,float q){
    float h=g_h,s=g_s,v=g_v; aHSV(*c,&h,&s,&v); if(deHSV(g_h,g_s,g_v)!=*c){ g_h=h; g_s=s; g_v=v; }
    float S=C.S,bx=x+q+20,bw=24; int X0=(int)(x*S),Y0=(int)(y*S),n=(int)(q*S);
    for(int j=0;j<n;j++){ int Y=Y0+j; if(Y<C.y0||Y>=C.y1) continue; float vv=1-(float)j/(n-1); u32 t=arcoiris((u32)(g_h*1535.99f),100); u32* f=C.p+Y*C.W+X0; for(int i=0;i<n&&X0+i<C.x1;i++){ float ss=(float)i/(n-1); int r=(int)(vv*(255-(255-(int)(t>>16&255))*ss)),g=(int)(vv*(255-(255-(int)(t>>8&255))*ss)),b=(int)(vv*(255-(255-(int)(t&255))*ss)); f[i]=0xFF000000|rgb(r,g,b); }
        u32 th=arcoiris((u32)((1-(float)j/n)*1535.99f)%1536,100)|0xFF000000; u32* g=C.p+Y*C.W+(int)(bx*S); for(int i=0;i<(int)(bw*S);i++) g[i]=th; }
    caja(x-1,y-1,q+2,q+2,2,0xFFFFFF,.45f,1); caja(bx-1,y-1,bw+2,q+2,2,0xFFFFFF,.45f,1);
    zona(&g_idSV,x,y,q,q); zona(&g_idH,bx-10,y,bw+20,q); bool m=false;
    if(g_act==&g_idSV&&E.abajo){ g_s=cl((E.x-x)/q,0,1); g_v=1-cl((E.y-y)/q,0,1); m=true; } if(g_act==&g_idH&&E.abajo){ g_h=cl(1-(E.y-y)/q,0,.9999f); m=true; }
    float px=x+g_s*q,py=y+(1-g_v)*q,hy=y+(1-g_h)*q; punto(px,py,8,0x000000,.9f,1.2f); punto(px,py,6.8f,0xFFFFFF,1,1.8f);
    for(int i=0;i<7;i++){ caja(bx-8+i,hy-6+i,1.2f,mx(12-2*i,1),0,0xFFFFFF); caja(bx+bw+7-i,hy-6+i,1.2f,mx(12-2*i,1),0,0xFFFFFF); }
    if(m){ u32 k=deHSV(g_h,g_s,g_v); if(k!=*c){ *c=k; g_cambio=true; return true; } } return false; }
// una linea de texto, con acentos. max: cuantas letras entran
static bool campoTexto(char* t,int cap,int max,float x,float y,float w,u32 ms,const char* vacio){
    bool so=zona(t,x,y,w,36); if(so&&E.apreto) g_foco=t; bool f=g_foco==t,m=false; u32 n=largo(t); int k=0; for(u32 i=0;i<n;i++) if((t[i]&0xC0)!=0x80) k++;
    if(f){ u32 l=E.letra; bool ok=(l>='a'&&l<='z')||(l>='A'&&l<='Z')||(l>='0'&&l<='9')||l=='_'||l=='-'||l=='.'||(l==' '&&n)||(l>=0xC0&&l<=0xFF&&l!=0xD7&&l!=0xF7); if(ok&&k<max&&(int)n+3<cap){ if(l<0x80) t[n++]=(char)l; else{ t[n++]=(char)(0xC0|l>>6); t[n++]=(char)(0x80|(l&63)); } t[n]=0; m=true; }
        if(E.tecla==T_BORRA&&n){ do n--; while(n&&(t[n]&0xC0)==0x80); t[n]=0; m=true; } if(E.tecla==T_ENTER||E.tecla==T_ESC) g_foco=0; }
    caja(x,y,w,36,6,0x120A0B,.9f); caja(x,y,w,36,6,f?ROJO2:0xFFFFFF,f?1:.2f,1); float e=x+12; if(*t) e=texto(REG,16,x+12,y+24,t,BLANCO); else if(!f) texto(REG,14,x+12,y+23,vacio,TENUE); if(f&&ms/500%2==0) caja(e+1,y+9,1.4f,18,0,BLANCO); if(m) g_cambio=true; return m; }
static char g_hex[8]=""; static bool campoHex(u32* c,float x,float y,float w,u32 ms){
    bool so=zona(g_hex,x,y,w,36); if(so&&E.apreto){ g_foco=g_hex; deHex(g_hex,*c); } bool f=g_foco==g_hex,m=false; if(!f) deHex(g_hex,*c);
    if(f){ u32 n=largo(g_hex); u32 l=E.letra; if(l>='a'&&l<='f') l-=32; if(((l>='0'&&l<='9')||(l>='A'&&l<='F'))){ if(n>=6) n=0; g_hex[n]=(char)l; g_hex[n+1]=0; n++; m=true; } if(E.tecla==T_BORRA&&n){ g_hex[n-1]=0; } if(E.tecla==T_ENTER||E.tecla==T_ESC) g_foco=0; if(m&&n==6){ u32 v=0; for(int i=0;i<6;i++) v=v<<4|(u32)(g_hex[i]<='9'?g_hex[i]-'0':g_hex[i]-'A'+10); if(v!=*c){ *c=v; g_cambio=true; } } }
    caja(x,y,w,36,6,0x120A0B,.9f); caja(x,y,w,36,6,f?ROJO2:0xFFFFFF,f?1:.2f,1); float e=texto(MONO,17,x+12,y+24,"#",TENUE); e=texto(MONO,17,e+2,y+24,g_hex,BLANCO); if(f&&ms/500%2==0) caja(e+1,y+9,1.4f,18,0,BLANCO); return m; }
