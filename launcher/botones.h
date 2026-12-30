// ---- los dibujos de las teclas y de los botones del control: son los del propio juego, sacados del juego instalado. No se reparten ----
// Las teclas y las palancas estan en la hoja 332 del paquete 07000000, la cruceta en la 220, y los botones de Xbox en las letras del paquete 0f000001. Se usa
// ImagePack (el de tamano normal), que es igual en el juego original y en el HD Project. Quedan en _preparado\botones.bin; sin ese archivo el mod escribe los nombres
static const struct{ u16 cual,x,y,w,h; } BOTON[]={      // cual: la tecla (numero de Windows), +0x200 la version en espanol, 0x30x el mouse, 0x40x el control
    {0x1B,440,131,66,63},{0x0D,308,131,130,63},{0x10,640,651,62,63},{0x11,96,196,104,63},{0x23,414,196,69,63},{0x24,485,196,95,63},{0x2D,582,196,57,63},{0x2E,641,196,61,63},{0x21,704,196,53,63},{0x22,759,196,56,63},
    {0x60,817,196,99,63},{0x61,918,196,98,63},{0x62,1,261,100,63},{0x63,103,261,99,63},{0x64,204,261,100,63},{0x65,306,261,99,63},{0x66,407,261,99,63},{0x67,508,261,99,63},{0x68,609,261,99,63},{0x69,710,261,99,63},{0x6A,811,261,95,63},{0x6B,908,261,100,63},{0x6D,93,326,93,63},{0x6E,188,326,90,63},{0x6F,280,326,93,63},
    {0x70,375,326,51,63},{0x71,428,326,52,63},{0x72,482,326,52,63},{0x73,536,326,53,63},{0x74,591,326,52,63},{0x75,645,326,52,63},{0x76,699,326,52,63},{0x77,753,326,52,63},{0x78,807,326,52,63},{0x79,861,326,67,63},{0x7A,930,326,64,63},{0x7B,1,391,68,63},
    {0x20D,308,651,130,63},{0x223,319,716,57,63},{0x224,378,716,85,63},{0x22D,465,716,57,63},{0x22E,524,716,79,63},{0x221,605,716,51,63},{0x222,658,716,51,63},
    {0x300,147,521,50,65},{0x301,103,521,40,65},{0x408,331,586,68,65},{0x409,401,586,68,65}};
static u32 cambiaClave(const W* a,const W* b){ u32 x=claveDe(b),v=2; return mezclaClave(mezclaClave(claveDe(a),&x,4),&v,4); }
static void botones(){
    W a[LP],b[LP]; if(!A.hayJuego||!delJuego(w_("ImagePack\\07000000.pack"),a)||!delJuego(w_("ImagePack\\0f000001.pack"),b)) return; Ruta me(g_juego,w_("\\Bin32\\mercenario")),raiz(me,w_("\\_preparado")),sal(raiz,w_("\\botones.bin")); if(!hay(me)) return;
    u32 clave=cambiaClave(a,b),n=0; { H f=CreateFileW(sal,0x80000000,1,0,3,0x80,0); if(f!=(H)-1){ u32 c[2]={0,0},k=0; ReadFile(f,c,8,&k,0); CloseHandle(f); if(k==8&&c[0]==0x314E5442&&c[1]==clave) return; } }
    enum { TOPE=0x180000,MAXB=120 }; u8 *o=(u8*)pl_pide(TOPE),*q=(u8*)pl_pide(0x1000000); u32 nb=0,pos=12+12*MAXB; bool ok=o&&q;
    auto mete=[&](u32 cual,const u32* m,u32 mw,u32 mh,u32 x,u32 y,u32 w,u32 h){ if(!m||x+w>mw||y+h>mh||nb>=MAXB||pos+w*h*4>TOPE) return; u32* e=(u32*)(o+12+12*nb++); e[0]=cual; e[1]=w|h<<16; e[2]=pos; // casi todas las teclas tienen el nombre arriba y abajo nada: se saca esa franja, asi las letras quedan mas grandes
        u32 a0=h,a1=h; if(h==63&&cual!=0x10&&cual!=0x0D&&cual!=0x20D&&(cual&0xFF)!=0x21&&(cual&0xFF)!=0x22){ a0=43; a1=58; e[1]=w|(h-15)<<16; } for(u32 j=0;j<h;j++){ if(j>=a0&&j<a1) continue; memcpy(o+pos,m+(u64)(y+j)*mw+x,w*4); pos+=w*4; } };
    // uno de los dibujos de un paquete, abierto
    auto saca=[&](const W* p,u32 i,u32* w,u32* h)->u32*{ u32 t=0; u8* d=(u8*)leer(p,&t); if(!d) return 0; u32 c[4]={0},z=0; u32* m=0; if(pedazo(d,t,0,8,(u8*)c)&&c[1]>i&&c[1]<2000&&pedazo(d,t,8+4*i,4,(u8*)&z)&&pedazo(d,t,z,16,(u8*)c)&&c[0]<0x1000000&&pedazo(d,t,z+16,c[0],q)) m=abreImagen(q,c[0],w,h); libera(d); return m; };
    u32 w=0,h=0; if(ok){ u32* m=saca(a,332,&w,&h); if(m&&w==1024&&h>=2000){ for(u32 i=0;i<36;i++) mete(i<10?'0'+i:'A'+i-10,m,w,h,i<19?1+53*i:1+53*(i-19),i<19?1:66,51,63); for(auto& t:BOTON) mete(t.cual,m,w,h,t.x,t.y,t.w,t.h); } libera(m);
        m=saca(a,220,&w,&h); if(m&&w==h&&w>=48&&w<=208) mete(0x40A,m,w,h,0,0,w,h); libera(m);
        m=saca(b,0,&w,&h); if(m&&w==2048&&h==768){ static const u16 X_[8]={1031,1095,1159,1223,1415,1536,1669,1792},A_[8]={48,48,48,48,44,64,44,64}; static const u16 C_[8]={0x400,0x401,0x402,0x403,0x404,0x405,0x406,0x407}; for(int i=0;i<8;i++) mete(C_[i],m,w,h,X_[i],i<4?327:323,A_[i],i<4?48:52); } libera(m); }
    if(ok&&nb){ ((u32*)o)[0]=0x314E5442; ((u32*)o)[1]=clave; ((u32*)o)[2]=nb; CreateDirectoryW(raiz,0); escribirB(sal,o,pos); } pl_suelta(o); pl_suelta(q); }
// ---- las fotos de los cinco personajes del juego, para la pantalla Marcadores: son los iconos de la pantalla de resultados, sacados del juego instalado. No se reparten ----
// Paquete 2f000000 de ImagePack, igual en el juego original y en el HD Project: las cinco imagenes de 144 x 176, en el orden Leon, Ada, Krauser, HUNK y Wesker.
// Quedan achicadas a 44 x 54 en _preparado\caras.bin; sin ese archivo el mod muestra la inicial
static void caras(){
    enum { CW=44,CH=54,TOT=8+5*CW*CH*4 }; W a[LP]; if(!A.hayJuego||!delJuego(w_("ImagePack\\2f000000.pack"),a)) return; Ruta me(g_juego,w_("\\Bin32\\mercenario")),raiz(me,w_("\\_preparado")),sal(raiz,w_("\\caras.bin")); if(!hay(me)) return;
    u32 clave=cambiaClave(a,a); { H f=CreateFileW(sal,0x80000000,1,0,3,0x80,0); if(f!=(H)-1){ u32 c[2]={0,0},k=0; ReadFile(f,c,8,&k,0); CloseHandle(f); if(k==8&&c[0]==0x31524143&&c[1]==clave) return; } }
    u32 t=0,c[4]={0},n=0; u8* d=(u8*)leer(a,&t); if(!d) return; u8 *o=(u8*)pl_pide(TOT),*q=(u8*)pl_pide(0x40000);
    if(o&&q&&pedazo(d,t,0,8,(u8*)c)&&c[1]<200){ u32 tot=c[1]; for(u32 i=0;i<tot&&n<5;i++){ u32 z=0,w=0,h=0; if(!pedazo(d,t,8+4*i,4,(u8*)&z)||!pedazo(d,t,z,16,(u8*)c)||c[0]<100000||c[0]>0x40000||!pedazo(d,t,z+16,c[0],q)) continue;
        u32* m=abreImagen(q,c[0],&w,&h); if(m&&w==144&&h==176){ u32* s=(u32*)(o+8)+n*CW*CH; for(u32 y=0;y<CH;y++) for(u32 x=0;x<CW;x++){      // cada punto es el promedio de los que tapa
            u32 x0=x*w*16/CW,x1=(x+1)*w*16/CW,y0=y*h*16/CH,y1=(y+1)*h*16/CH,r[3]={0,0,0},al=0,pe=0; for(u32 j=y0>>4;j<h&&j*16<y1;j++) for(u32 k=x0>>4;k<w&&k*16<x1;k++){ u32 ax=k*16>x0?k*16:x0,bx=k*16+16<x1?k*16+16:x1,ay=j*16>y0?j*16:y0,by=j*16+16<y1?j*16+16:y1,g=(bx-ax)*(by-ay),v=m[j*w+k],e=v>>24; pe+=g; al+=g*e; for(int b=0;b<3;b++) r[b]+=(v>>(8*b)&255)*e/8*g; }
            u32 v=(al/pe)<<24; for(int b=0;b<3;b++){ u32 g=r[b]/(al/8?al/8:1); v|=(g>255?255:g)<<(8*b); } s[y*CW+x]=v; } n++; } libera(m); } }
    libera(d); if(n==5){ ((u32*)o)[0]=0x31524143; ((u32*)o)[1]=clave; CreateDirectoryW(raiz,0); escribirB(sal,o,TOT); } pl_suelta(o); pl_suelta(q); }
// ---- solo en el juego original: las granadas de mano, que ahi estan entre las imagenes de Leon (paquete 01000008). El de un personaje del creador lo reemplaza y no las trae ----
// En el HD Project estan en el 07000000, que tiene 509 imagenes y no 361: con ese no se hace nada, ni el archivo. Van tal cual, con su cabecera, a _preparado\granadas.bin. No se reparten
static void granadasOriginal(){
    W a[LP],b[LP]; if(!A.hayJuego||(!delJuego(w_("ImagePackHD\\07000000.pack"),a)&&!delJuego(w_("ImagePack\\07000000.pack"),a))) return; Ruta me(g_juego,w_("\\Bin32\\mercenario")),raiz(me,w_("\\_preparado")),sal(raiz,w_("\\granadas.bin")); if(!hay(me)) return;
    u32 t=0,c[4]={0}; u8* d=(u8*)leer(a,&t); bool orig=d&&pedazo(d,t,0,8,(u8*)c)&&c[1]>=300&&c[1]<400; libera(d); if(!orig) return;
    static const W* const DE[]={w_("ImagePackHD\\01000008.pack"),w_("ImagePackHD\\01000008.pack.yz2"),w_("ImagePack\\01000008.pack"),w_("ImagePack\\01000008.pack.yz2")}; bool si=false; for(auto x:DE) if(!si) si=delJuego(x,b); if(!si) return;
    u32 clave=cambiaClave(b,b); { H f=CreateFileW(sal,0x80000000,1,0,3,0x80,0); if(f!=(H)-1){ u32 z[2]={0,0},k=0; ReadFile(f,z,8,&k,0); CloseHandle(f); if(k==8&&z[0]==0x31415247&&z[1]==clave) return; } }
    static const u8 I[5]={13,18,19,20,21}; enum { TOPE=0x200000,CAB=16+5*8 }; d=(u8*)leer(b,&t); u8* o=(u8*)pl_pide(TOPE); u32 pos=64,n=0;
    if(d&&o&&pedazo(d,t,0,8,(u8*)c)&&c[0]==0x01000008&&c[1]>21&&c[1]<200){ u32 tot=c[1]; for(int i=0;i<5;i++){ u32 z=0; if(I[i]>=tot||!pedazo(d,t,8+4*I[i],4,(u8*)&z)||!pedazo(d,t,z,16,(u8*)c)||c[0]<1000||c[0]>0x100000||pos+16+c[0]>TOPE||!pedazo(d,t,z,16+c[0],o+pos)) continue;
        ((u32*)(o+16))[2*n]=I[i]; ((u32*)(o+16))[2*n+1]=pos; pos=(pos+16+c[0]+15)&~15u; n++; } }
    libera(d); if(n){ ((u32*)o)[0]=0x31415247; ((u32*)o)[1]=clave; ((u32*)o)[2]=n; ((u32*)o)[3]=pos; CreateDirectoryW(raiz,0); escribirB(sal,o,pos); } pl_suelta(o); }
