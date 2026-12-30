// ---------- dibujos de teclas y botones ----------
// Con el control se muestran los botones del control, y con teclado y mouse los suyos. El juego ya sabe cual se uso ultimo (0xC05F44: 0 teclado, 1 mouse,
// 2 control de Xbox, 3 otro control) y con eso elige sus propios carteles: aca se usa lo mismo. Los dibujos son los del juego instalado y los deja el launcher en
// _preparado\\botones.bin. Si el archivo no esta, en su lugar se escribe el nombre
// En los textos: [T] es una tecla, [*] la del modo foto, [^] Shift, [~] Ctrl, [<] Enter, [!] Escape, [m] mover el mouse y [w] la rueda. {A} {B} {X} {Y} son los
// botones, {L} {R} {1} {2} LB RB LT RT, {l} {r} las palancas, {(} {)} {-} la cruceta a la izquierda, a la derecha y abajo, y {v} una flecha: apretar la palanca
static bool conControl(){ return *(u32*)(0xC05F44+g_delta)==2; }
static u8* g_btn=0; static u32 g_btnN=0;
static const u32* boton(u32 cual,int* w,int* h){
    static bool ya=false; if(!ya){ ya=true; char p[340]; join(p,g_dir,"mercenario\\_preparado\\botones.bin"); u32 n=0; g_btn=readAll(p,&n); if(g_btn&&n>12&&*(u32*)g_btn==0x314E5442&&12+12*((u32*)g_btn)[2]<=n){ g_btnN=((u32*)g_btn)[2]; for(u32 i=0;i<g_btnN;i++){ u32* e=(u32*)(g_btn+12+12*i); if((e[1]&0xFFFF)>200||e[1]>>16>200||e[2]>n||(e[1]&0xFFFF)*(e[1]>>16)*4>n-e[2]) e[0]=0; } } else g_btn=0; logs(g_btn?"buttons: pictures from the installed game":"buttons: no pictures, using names"); }
    for(u32 i=0;i<g_btnN;i++){ u32* e=(u32*)(g_btn+12+12*i); if(e[0]==cual&&cual){ *w=(int)(e[1]&0xFFFF); *h=(int)(e[1]>>16); return (u32*)(g_btn+e[2]); } } return 0; }
// lo dibuja achicado a "alto", promediando. Sin lienzo solo mide. lado: 1, 2 o 3, pinta ese brazo de la cruceta
static int botonEn(u8* C,int CW,int CH,u32 cual,int x,int y,int alto,int lado){
    int w,h; const u32* s=boton(cual,&w,&h); if(!s) return 0; int A=alto; if((cual>=0x400&&cual<0x404)||cual==0x40A) A=alto*15/16; y+=(alto-A)/2; int an=(w*A+h/2)/h; if(!C) return an;
    for(int j=0;j<A;j++) for(int i=0;i<an;i++){ int X_=x+i,Y=y+j; if(X_<0||Y<0||X_>=CW||Y>=CH) continue; int x0=i*w*16/an,x1=(i+1)*w*16/an,y0=j*h*16/A,y1=(j+1)*h*16/A; u32 r[3]={0,0,0},al=0,m=0;
        for(int b=y0>>4;b<h&&b*16<y1;b++) for(int a=x0>>4;a<w&&a*16<x1;a++){ int ax=a*16>x0?a*16:x0,bx=a*16+16<x1?a*16+16:x1,ay=b*16>y0?b*16:y0,by=b*16+16<y1?b*16+16:y1; u32 k=(u32)((bx-ax)*(by-ay)),v=s[b*w+a],q=v>>24; if(lado&&q>40&&(lado==3?a*8>w*3&&a*8<w*5&&b*8>=h*5:b*8>h*3&&b*8<h*5&&(lado==1?a*8<w*3:a*8>=w*5))&&(v>>8&255)>70) v=(v&0xFF000000)|0xFFB046; m+=k; al+=k*q; for(int c=0;c<3;c++) r[c]+=(v>>(8*c)&255)*q/8*k; }
        if(!m||!al) continue; u32 q=al/m; u8* p=C+4*(Y*CW+X_); for(int c=0;c<3;c++){ u32 v=r[c]/(al/8?al/8:1); if(v>255) v=255; p[c]=(u8)((v*q+p[c]*(255-q))/255); } if(q>p[3]) p[3]=(u8)q; }
    return an; }
static void flecha(u8* C,int CW,int CH,int x,int y,int alto){ int a=alto*3/8,y0=y+(alto-a)/2; for(int j=0;j<a;j++) for(int i=j/2;i<a-j/2;i++){ int X_=x+i,Y=y0+j; if(X_<0||Y<0||X_>=CW||Y>=CH) continue; u8* p=C+4*(Y*CW+X_); p[0]=0x46; p[1]=0xB0; p[2]=p[3]=255; } }
static u32 botonCual(char tipo,char c,int* lado){
    *lado=0; if(tipo=='{'){ static const char* const S="AXBY1L2Rrl"; for(int i=0;S[i];i++) if(S[i]==c) return 0x400+(u32)i; if(c=='('||c==')'||c=='-'){ *lado=c=='('?1:c==')'?2:3; return 0x40A; } return 0; }
    u32 es=ingles()?0:0x200; if(c=='*'){ u32 k=g_aj.tFoto; return k>=0x21&&k<=0x2E?k+es-(k==0x2D||k==0x2E||k<=0x24?0:es):k; } return c=='^'?0x10:c=='~'?0x11:c=='<'?0x0D+es:c=='!'?0x1B:c=='m'?0x300:c=='w'?0x301:(u32)(u8)c; }
static const char* botonNombre(char tipo,char c){
    static char b[4]; if(tipo=='{') return c=='L'?"LB":c=='R'?"RB":c=='1'?"LT":c=='2'?"RT":c=='l'?"LS":c=='r'?"RS":c=='('?"<":c==')'?">":c=='-'?"v":(b[0]=c,b[1]=0,b);
    return c=='*'?teclaNombre((int)g_aj.tFoto,ingles()):c=='^'?"Shift":c=='~'?"Ctrl":c=='<'?"Enter":c=='!'?"Esc":c=='m'?"Mouse":c=='w'?X("Rueda","Wheel"):(b[0]=c,b[1]=0,b); }
// un texto con dibujos adentro. "letras" escribe un pedazo y devuelve cuanto ocupa; con C en 0 solo mide
template<class F> static int conBotones(u8* C,int CW,int CH,int x,int y,int alto,int sube,const char* s,F letras){
    int x0=x; char t[200]; while(*s){
        if((*s=='['||*s=='{')&&s[1]&&s[2]==(*s=='['?']':'}')){ char q=*s,c=s[1]; s+=3; if(c=='v'&&q=='{'){ if(C) flecha(C,CW,CH,x,y-sube,alto); x+=alto*3/8+2; continue; } int lado; u32 k=botonCual(q,c,&lado); int a=botonEn(C,CW,CH,k,x,y-sube,alto,lado); if(a) x+=a+1; else x+=letras(x,botonNombre(q,c),true); continue; }
        u32 n=0; while(*s&&n<198&&!((*s=='['||*s=='{')&&s[1]&&s[2]==(*s=='['?']':'}'))) t[n++]=*s++; t[n]=0; x+=letras(x,t,false); }
    return x-x0; }
