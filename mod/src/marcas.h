// ---------- Marcadores: una pantalla propia con las mejores marcas de cada modo ----------
// Arriba los modos (izquierda y derecha), abajo la dificultad (aceptar), a un lado los personajes (arriba y abajo) y al otro sus mapas. El primer renglon,
// "Mejores marcas", junta a todos y dice con quien se hizo cada una. Se escribe en un lienzo de 1920 x 1080 cada vez que cambia algo (hilo del juego) y se
// muestra encima del menu justo antes de cada cuadro (hilo que dibuja), con una textura propia: no toca las piezas del menu del juego
enum { MKW=1920,MKH=1080,MKF=11,MKR=11,MKM=5 };          // tamano, personajes a la vez, mapas a la vez, modos
static u8* g_mkLet=0; static bool g_mkNo=false; static u8* g_mkP=0;
static struct Marcas{ volatile bool si; bool ctrl; volatile u32 vivo; volatile long sube; int modo,dif,pag,fila,desde; volatile int nIco; struct{ int c,x,y,w,h; } ico[MKF]; } g_mk;
struct Marca{ u32 v,s; u8 e; bool hay; }; static Tabla g_mkT;
static bool marcasLetras(){ if(g_mkLet) return true; if(g_mkNo) return false; char p[340]; join(p,g_dir,"mercenario\\mapas\\_comun\\marcas.bin"); u32 n=0; g_mkLet=readAll(p,&n); if(!g_mkLet||n<50000||*(u32*)g_mkLet!=0x3154454C){ g_mkLet=0; g_mkNo=true; logs("records screen: marcas.bin is missing"); return false; } return true; }
static const u8* mkFicha(int tam,u32 c,u32* w,u32* h,u32* b){ const u8* t=g_mkLet+8+tam*(4+224*6); *h=t[0]; *b=t[1]; if(c<32||c>255) c=32; t+=4+6*(c-32); *w=*(const u16*)t; return g_mkLet+*(const u32*)(t+2); }
static int mkAncho(int tam,const char* s){ int x=0; u32 w,h,b; while(*s){ mkFicha(tam,letra(s),&w,&h,&b); if(w) x+=(int)(w-2*b); } return x; }
static int mkTexto(int tam,int x,int y,const char* s,u32 color,int tope=MKW){      // devuelve donde termina. Si no entra hasta tope, corta con puntos
    u32 w,h,b; int fin=x+mkAncho(tam,s); bool corta=fin>tope; int pt=corta?mkAncho(tam,"..."):0;
    while(*s){ const char* a=s; const u8* f=mkFicha(tam,letra(s),&w,&h,&b); if(!w) continue; if(corta&&x+(int)(w-2*b)+pt>tope){ (void)a; return mkTexto(tam,x,y,"...",color); } const u8* o=f+w*h;
        for(u32 j=0;j<h;j++){ int Y=y+(int)j-(int)b; if(Y<0||Y>=MKH) continue; for(u32 i=0;i<w;i++){ int X=x+(int)i-(int)b; if(X<0||X>=MKW) continue; u32 m=f[j*w+i],q=o[j*w+i]; if(!q&&!m) continue; u8* p=g_mkP+4*(Y*MKW+X);
            q=q*150/255; for(int k=0;k<3;k++){ u32 v=p[k]*(255-q)/255; p[k]=(u8)((((color>>(8*k))&255)*m+v*(255-m))/255); } if(q>p[3]) p[3]=(u8)q; if(m>p[3]) p[3]=(u8)m; } }
        x+=(int)(w-2*b); } return x; }
static void mkDer(int tam,int x,int y,const char* s,u32 color){ mkTexto(tam,x-mkAncho(tam,s),y,s,color); }
static void mkCaja(int x0,int y0,int x1,int y1,u32 color,u8 a){ if(x0<0) x0=0; if(y0<0) y0=0; if(x1>MKW) x1=MKW; if(y1>MKH) y1=MKH; for(int y=y0;y<y1;y++){ u8* p=g_mkP+4*(y*MKW+x0); for(int x=x0;x<x1;x++,p+=4){ for(int k=0;k<3;k++) p[k]=(u8)(((color>>(8*k)&255)*a+p[k]*(255-a))/255); if(a>p[3]) p[3]=a; } } }
// la foto de uno de los cinco del juego: la deja el launcher en _preparado\\caras.bin, sacada del juego instalado (Leon, Ada, Krauser, HUNK, Wesker, de 44 x 54)
static bool mkCara(int cual,int x0,int y0){
    enum { CW=44,CH=54 }; static u8* c=0; static bool ya=false; if(!ya){ ya=true; char p[340]; join(p,g_dir,"mercenario\\_preparado\\caras.bin"); u32 n=0; c=readAll(p,&n); if(c&&(n<8+5*CW*CH*4||*(u32*)c!=0x31524143)) c=0; logs(c?"records screen: pictures of the game's characters":"records screen: no pictures, using initials"); }
    if(!c||cual<0||cual>4) return false; const u8* s=c+8+cual*CW*CH*4; for(int y=0;y<CH;y++) for(int x=0;x<CW;x++,s+=4){ u8* p=g_mkP+4*((y0+y)*MKW+x0+x); u32 a=s[3]; for(int k=0;k<3;k++) p[k]=(u8)((s[k]*a+p[k]*(255-a))/255); } return true; }
static void mkMiles(char* o,u32 v){ char t[16]; t[0]=0; cat(t,v); u32 n=slen(t),j=0; for(u32 i=0;i<n;i++){ if(i&&(n-i)%3==0) o[j++]=ingles()?',':'.'; o[j++]=t[i]; } o[j]=0; }
// ---------- de donde sale cada marca ----------
static int mkDifs(int m){ return m==0?0:m==2?6:3; }
static int mkPjs(int m){ return 1+5+(m==1?0:g_nCh); }                 // la competencia es solo con los del juego
static int mkMapas(int m){ return 4+(m==1?0:g_nMapas); }
static const char* mkClave(int pj){ return pj<5?BASES[pj].key:g_ch[pj-5].name; }
static const char* mkNombre(int pj){ static const char* const N[5]={"Leon","Ada","Krauser","HUNK","Wesker"}; return pj<5?N[pj]:g_ch[pj-5].name; }
static const char* mkMapa(int i){ static const char* const E[4]={"Pueblo","Castillo","Isla","Waterworld"}; static const char* const I[4]={"Village","Castle","Island","Waterworld"}; return i<4?X(E[i],I[i]):g_mapas[i-4].nom[ingles()?1:0]; }
static u32 mkTotal(int m,int d){ return m==2?ESCALONES:m==3?(u32)(DES[d].niv[0]+DES[d].niv[1]+DES[d].niv[2]+1):m==4?(u32)AGU[d].min*60:0; }
static RM* mkRM(const char* mapa,const char* pj){ leerRM(); for(int i=0;g_rm&&i<g_nrm;i++) if(ieq(g_rm[i].mapa,mapa)&&ieq(g_rm[i].pj,pj)) return g_rm+i; return 0; }
static Marca marca(int m,int d,int mapa,int pj){
    Marca r={0,0,0,false}; char k[200];
    if(m<=1){ RM* q=0; if(m==1){ char c[8]={'@','c',(char)('1'+d),'/',(char)('1'+mapa),0}; q=mkRM(c,mkClave(pj)); } else if(mapa>=4) q=mkRM(g_mapas[mapa-4].dir,mkClave(pj));
        else if(pj>=5){ r.v=g_rec[pj-5].puntos[mapa]; r.e=(u8)g_rec[pj-5].est[mapa]; }
        else{ char c[4]={'@','m',(char)('1'+mapa),0}; q=mkRM(c,mkClave(pj)); int f=BASES[pj].pic; if(g_mkT.estrellas[f][mapa]<=5) r.e=(u8)g_mkT.estrellas[f][mapa]; if(g_mkT.mapa[mapa].quien==(u32)f&&g_mkT.mapa[mapa].puntos<10000000) r.v=g_mkT.mapa[mapa].puntos; }      // el juego guarda un solo puntaje por mapa, y las estrellas de cada uno
        if(q){ if(q->p>r.v) r.v=q->p; if(q->e>r.e) r.e=(u8)q->e; } r.hay=r.v||r.e; return r; }
    static const u8 SA[4]={0,2,3,4}; if(mapa>=4) join(k,g_mapas[mapa-4].dir,"|"); else{ join(k,"mapa ",""); cat(k,SA[mapa]); join(k+slen(k),"|",""); } join(k+slen(k),mkClave(pj),"|"); cat(k,(u32)(m==2?6+d:m==3?d:3+d));
    leerRD(); for(int i=0;g_rd&&i<g_nrd;i++) if(ieq(g_rd[i].k,k)){ r.v=g_rd[i].n; r.s=g_rd[i].s; u32 t=mkTotal(m,d); r.hay=true; r.e=(u8)(r.v>=t?5:r.v*5/t); }
    return r; }
static bool mkMejor(int m,const Marca& a,const Marca& b){ if(!a.hay) return false; if(!b.hay) return true; if(a.v!=b.v) return a.v>b.v; if(m==2||m==3) return a.s<b.s; if(m==4) return a.s>b.s; return a.e>b.e; }
static void mkReloj(char* o,u32 s){ cat(o,s/60); join(o+slen(o),":",s%60<10?"0":""); cat(o,s%60); }
static void mkDice(char* o,int m,int d,const Marca& r){       // la marca, escrita
    o[0]=0; u32 t=mkTotal(m,d);
    if(m<=1){ if(r.v) mkMiles(o,r.v); else join(o,"-",""); return; }
    if(m==4){ mkReloj(o,r.v); join(o+slen(o),"  \xC2\xB7  ",""); cat(o,r.s); join(o+slen(o),r.s==1?X(" muerte"," kill"):X(" muertes"," kills"),""); return; }
    if(r.v>=t){ join(o,m==2?X("Completa","Complete"):X("Completo","Complete"),"  \xC2\xB7  "); mkReloj(o,r.s); return; }
    if(m==2) join(o,X("Arma ","Weapon "),""); cat(o,m==2?r.v+1:r.v); join(o+slen(o),X(" de "," of "),""); cat(o,t); if(m==3) join(o+slen(o),X(" retos"," challenges"),""); }
// ---------- el dibujo ----------
static void marcasEscribe(){
    if(!g_mkP) g_mkP=(u8*)VirtualAlloc(0,MKW*MKH*4,0x3000,4); if(!g_mkP||!marcasLetras()) return; Marcas& g=g_mk; int m=g.modo,d=g.dif,np=mkPjs(m),nm=mkMapas(m); if(g.fila>=np) g.fila=np-1; int pags=(nm+MKR-1)/MKR; if(g.pag>=pags) g.pag=0;
    enum { ROJO=0x7E1C18,ORO=0xFFB046,CLARO=0xF2E8D8,GRIS=0x9C9282 }; { u32* q=(u32*)g_mkP; for(int i=0;i<MKW*MKH;i++) q[i]=0xEE0E0C0A; }
    static const char* const ME[MKM]={"Los Mercenarios","Competencia","Carrera","Desaf\xC3\xADo","Debes morir"}; static const char* const MI[MKM]={"The Mercenaries","Competition","Weapon Race","Challenge","You Must Die"};
    mkTexto(2,110,52,X("MARCADORES","RECORDS"),CLARO); int x=110; for(int i=0;i<MKM;i++){ const char* s=X(ME[i],MI[i]); int w=mkAncho(3,s); if(i==m) mkCaja(x,152,x+w+48,206,ROJO,255); mkTexto(3,x+24,157,s,i==m?0xFFFFFF:GRIS); x+=w+48+14; }
    static const char* const DE[3]={"F\xC3\xA1" "cil","Normal","Dif\xC3\xAD" "cil"}; static const char* const DI[3]={"Easy","Normal","Hard"}; x=110;
    for(int i=0;i<mkDifs(m);i++){ char t[60]; const char* b=m==1&&i==2?X("Extremo","Extreme"):X(DE[i%3],DI[i%3]); if(m==2) join(t,i<3?X("Cl\xC3\xA1sica","Classic"):X("Aleatoria","Random")," \xC2\xB7 "); else t[0]=0; join(t+slen(t),b,""); int w=mkAncho(1,t); if(i==d) mkCaja(x,226,x+w+36,268,0x4A3A28,255); mkTexto(1,x+18,229,t,i==d?ORO:GRIS); x+=w+36+10; }
    mkCaja(110,282,1810,284,0x5A4A36,255);
    // personajes
    if(g.fila<g.desde) g.desde=g.fila; if(g.fila>=g.desde+MKF) g.desde=g.fila-MKF+1; if(g.desde>np-MKF) g.desde=np-MKF; if(g.desde<0) g.desde=0; enum { Y0=304,PA=62 }; int ni=0;
    for(int k=0;k<MKF&&g.desde+k<np;k++){ int i=g.desde+k,y=Y0+k*PA; bool el=i==g.fila; if(el) mkCaja(110,y,590,y+PA-4,ROJO,255); if(!i){ mkTexto(0,126,y+7,"\xC2\x80",ORO); mkTexto(0,182,y+7,X("Mejores marcas","Best results"),el?0xFFFFFF:CLARO,580); continue; }
        if(i>5){ g.ico[ni].c=i-6; g.ico[ni].x=122; g.ico[ni].y=y+2; g.ico[ni].w=44; g.ico[ni].h=54; ni++; } else{ char l[2]={mkNombre(i-1)[0],0}; mkCaja(122,y+2,166,y+56,0x2C2620,255); if(!mkCara(BASES[i-1].pic,122,y+2)) mkTexto(0,144-mkAncho(0,l)/2,y+7,l,GRIS); }
        mkTexto(0,182,y+7,mkNombre(i-1),el?0xFFFFFF:CLARO,580); }
    if(g.desde) mkTexto(1,596,Y0+8,"\xC2\x84",GRIS); if(g.desde+MKF<np) mkTexto(1,596,Y0+(MKF-1)*PA+10,"\xC2\x85",GRIS);
    // mapas
    int hechos=0,est=0; bool todos=!g.fila;
    for(int i=0;i<nm;i++){ Marca r={0,0,0,false}; int quien=-1; if(todos){ for(int p=0;p<np-1;p++){ Marca z=marca(m,d,i,p); if(mkMejor(m,z,r)){ r=z; quien=p; } } } else r=marca(m,d,i,g.fila-1);
        if(r.hay){ hechos++; est+=r.e; } int k=i-g.pag*MKR; if(k<0||k>=MKR) continue; int y=Y0+k*PA; if(k) mkCaja(650,y-3,1810,y-2,0x2E2720,255); mkTexto(0,660,y+7,mkMapa(i),r.hay?CLARO:GRIS,1010);
        if(!r.hay){ mkTexto(1,1030,y+11,X("sin jugar","not played"),0x6E665A); continue; } char t[90]; mkDice(t,m,d,r); mkTexto(0,1030,y+7,t,0xFFFFFF,1390); if(todos&&quien>=0) mkTexto(1,1400,y+11,mkNombre(quien),ORO,1600);
        for(int e=0;e<5;e++) mkTexto(0,1610+e*39,y+7,e<r.e?"\xC2\x80":"\xC2\x81",e<r.e?ORO:0x5E5548); }
    { char t[120]; t[0]=0; cat(t,(u32)hechos); join(t+slen(t),X(" de "," of "),""); cat(t,(u32)nm); join(t+slen(t),X(" mapas  \xC2\xB7  "," maps  \xC2\xB7  "),""); cat(t,(u32)est); join(t+slen(t),X(" de "," of "),""); cat(t,(u32)nm*5); join(t+slen(t),X(" estrellas"," stars"),""); mkDer(1,1810,84,t,GRIS); }
    // teclas
    { g.ctrl=conControl(); int x=110; auto pon=[&](const char* t){ u32 w,h,b; mkFicha(1,'A',&w,&h,&b); int L=(int)(h-2*b),alto=42; x+=conBotones(g_mkP,MKW,MKH,x,1010,alto,(alto-L)/2,t,[&](int X_,const char* q,bool){ return mkTexto(1,X_,1010,q,GRIS)-X_; }); }; bool c=g.ctrl;
      pon("\xC2\x82 \xC2\x83  "); pon(X("modo","mode")); pon("      \xC2\x84 \xC2\x85  "); pon(X("personaje","character")); pon("      "); if(mkDifs(m)||pags>1){ pon(c?"{A}  ":"[<]  "); if(pags>1) pon(X("m\xC3\xA1s mapas","more maps")); if(pags>1&&mkDifs(m)) pon(X(" y dificultad"," and difficulty")); if(pags<2) pon(X("dificultad","difficulty")); pon("      "); } pon(c?"{B}  ":"[!]  "); pon(X("salir","exit")); }
    g.nIco=ni; g.sube=1; }
static void marcasAbre(){
    leerMapas(); memset(&g_mkT,0,sizeof g_mkT); ((SaveRec)a_loadRec)(&g_mkT); g_mk.modo=g_mk.dif=g_mk.pag=g_mk.fila=g_mk.desde=0; marcasEscribe(); g_mk.vivo=GetTickCountReal(); g_mk.si=g_mkP&&g_mkLet; logs(g_mk.si?"records screen: open":"ERROR: records screen"); }
static void marcasPaso(u32 b){                           // una vez por cuadro, con los botones recien apretados
    Marcas& g=g_mk; g.vivo=GetTickCountReal(); if((b&0x40000000)&&!(b&0x80001000)){ g.si=false; sonido(5); return; }
    int np=mkPjs(g.modo); bool c=true; if(conControl()!=g.ctrl) marcasEscribe();
    if(b&0xC000000){ g.modo=(g.modo+((b&0x4000000)?1:MKM-1))%MKM; g.dif=g.pag=0; if(g.fila>=mkPjs(g.modo)) g.fila=0; }
    else if(b&0x1000000) g.fila=(g.fila+np-1)%np; else if(b&0x2000000) g.fila=(g.fila+1)%np;
    else if(b&0x80001000){ int pags=(mkMapas(g.modo)+MKR-1)/MKR,nd=mkDifs(g.modo); if(pags<2&&!nd) c=false; else if(++g.pag>=pags){ g.pag=0; if(nd) g.dif=(g.dif+1)%nd; } } else c=false;
    if(c){ sonido(10); marcasEscribe(); } }
// ---------- mostrarla: en el hilo que dibuja ----------
static void* g_mkTex=0; static void* g_mkIc[MAXCH]; static bool g_mkIcNo[MAXCH]; static int g_mkMal=0;
static void marcasSuelta(){ if(g_mkTex){ suelta(g_mkTex); g_mkTex=0; } for(int i=0;i<MAXCH;i++){ if(g_mkIc[i]) suelta(g_mkIc[i]); g_mkIc[i]=0; g_mkIcNo[i]=false; } }
static void mkCuadro(void* dev,void* tex,float x0,float y0,float x1,float y1,float uv){ struct V{ float x,y,z,w; u32 c; float u,v; } q[4]; for(int i=0;i<4;i++){ q[i].x=(i&1?x1:x0)-.5f; q[i].y=(i&2?y1:y0)-.5f; q[i].z=0; q[i].w=1; q[i].c=0xFFFFFFFF; q[i].u=(i&1)?uv:0; q[i].v=(i&2)?uv:0; } vt(dev,65,0,tex); vt(dev,83,5,2,(void*)q,28); }
static void marcasDibuja(){
    if(!g_mk.si||GetTickCountReal()-g_mk.vivo>400||g_mkMal>3){ if(g_mkTex) marcasSuelta(); return; } void* dev=*(void**)(0x10E92A8+g_delta); if(!dev||!g_mkP) return; int e;
    if(!g_mkTex){ if((e=vt(dev,23,MKW,MKH,1,0,21,1,&g_mkTex,0))<0||!g_mkTex){ g_mkTex=0; g_mkMal++; logx("ERROR: records screen, texture ",(u32)e); return; } g_mk.sube=1; }
    if(g_mk.sube){ g_mk.sube=0; u32 lr[2]={0,0}; if((e=vt(g_mkTex,19,0,lr,0,0))<0||!lr[1]){ g_mkMal++; logx("ERROR: records screen, lock ",(u32)e); return; } for(int y=0;y<MKH;y++) memcpy((u8*)lr[1]+y*lr[0],g_mkP+y*MKW*4,MKW*4); vt(g_mkTex,20,0); }
    void *bb=0,*rt=0,*ds=0,*sb=0; u32 de[8]; memset(de,0,sizeof de); if(vt(dev,18,0,0,0,&bb)<0||!bb) return; vt(bb,12,de); float W=(float)de[6],H=(float)de[7]; if(W<320||H<200){ suelta(bb); return; }
    if((e=vt(dev,59,1,&sb))<0||!sb){ g_mkMal++; logx("ERROR: records screen, state ",(u32)e); suelta(bb); return; } vt(dev,38,0,&rt); vt(dev,40,&ds); bool mia=vt(dev,41)>=0;
    vt(dev,37,0,bb); vt(dev,39,(void*)0); struct{ u32 x,y,w,h; float a,b; } vp={0,0,de[6],de[7],0,1}; vt(dev,47,&vp);
    static const u32 RS[][2]={{7,0},{8,3},{9,2},{14,0},{15,0},{19,5},{20,6},{22,1},{27,1},{28,0},{52,0},{137,0},{152,0},{168,15},{171,1},{174,0},{194,0},{206,0}}; for(auto& r:RS) vt(dev,57,r[0],r[1]);
    static const u32 TS[][3]={{0,1,4},{0,2,2},{0,3,0},{0,4,4},{0,5,2},{0,6,0},{0,11,0},{0,24,0},{1,1,1},{1,4,1}}; for(auto& r:TS) vt(dev,67,r[0],r[1],r[2]);
    static const u32 SS[][2]={{1,3},{2,3},{5,2},{6,2},{7,0},{11,0}}; for(auto& r:SS) vt(dev,69,0,r[0],r[1]); vt(dev,92,(void*)0); vt(dev,107,(void*)0); vt(dev,89,0x144);
    float k=W/MKW<H/MKH?W/MKW:H/MKH,ox=(W-MKW*k)/2,oy=(H-MKH*k)/2; if(ox>1||oy>1){ mkCuadro(dev,g_mkTex,0,0,W,oy>1?oy:0,.0002f); if(oy>1) mkCuadro(dev,g_mkTex,0,H-oy,W,H,.0002f); if(ox>1){ mkCuadro(dev,g_mkTex,0,0,ox,H,.0002f); mkCuadro(dev,g_mkTex,W-ox,0,W,H,.0002f); } }
    mkCuadro(dev,g_mkTex,ox,oy,ox+MKW*k,oy+MKH*k,1);
    int n=g_mk.nIco; for(int i=0;i<n&&i<MKF;i++){ int c=g_mk.ico[i].c; if(c<0||c>=g_nCh||g_mkIcNo[c]) continue;
        if(!g_mkIc[c]){ char p[700]; charPath(p,c,"\\icono.png"); u32 z=0; u8* b=readAll(p,&z); void* t=0; if(b){ if((*(MakeTex*)(0x170CD18+g_delta))(dev,b,z,144,176,1,0,0x15,1,0xFFFFFFFF,0xFFFFFFFF,0,0,0,&t)<0) t=0; freeB(b); } if(!t){ g_mkIcNo[c]=true; continue; } g_mkIc[c]=t; }
        float X0=ox+g_mk.ico[i].x*k,Y0_=oy+g_mk.ico[i].y*k; mkCuadro(dev,g_mkIc[c],X0,Y0_,X0+g_mk.ico[i].w*k,Y0_+g_mk.ico[i].h*k,1); }
    if(mia) vt(dev,42); vt(dev,37,0,rt); vt(dev,39,ds); vt(sb,5); suelta(sb); suelta(rt); suelta(ds); suelta(bb); static bool dije=false; if(!dije){ dije=true; logx("records screen: on screen, height ",de[7]); } }
// ---------- lo que faltaba guardar ----------
// La carrera: armas completadas y tiempo. Va con los del Modo Desafio, dificultades 6 a 8 la clasica y 9 a 11 la aleatoria
static void carreraMarca(){
    if(g_carG||(!g_niv&&!g_van&&!g_fin)) return; g_carG=true; if(g_pr.ya) return; u32 n=g_fin?(u32)ESCALONES:(u32)g_niv,s=(u32)(int)(g_rel.dura/30.f); int d=g_dDif; g_dDif=6+g_dif+(g_azarosa?3:0); RD* r=rdDe(true); g_dDif=d;
    if(!r||(r->s&&(n<r->n||(n==r->n&&s>=r->s)))) return; r->n=n; r->s=s?s:1; if(escribeRD()) logx("race: new record, weapons ",n); }
// Los del juego: la partida guardada tiene un solo puntaje por mapa. Aparte se anota el de cada uno
static void baseMarca(){
    auto v=[](u32 a){ return *(u32*)(a+g_delta); }; u32 pts=v(0xC6D84C),est=v(0xC6D83C),m=v(0xC6D888); if(!pts||pts>9999999||m>3) return; char k[4]={'@','m',(char)('1'+m),0}; RM* r=rmDe(k,true); if(!r) return; bool c=false;
    if(pts>r->p){ r->p=pts; c=true; } if(est<=5&&est>r->e){ r->e=est; c=true; } if(c) escribirRM(); }
// Carrera, Desafio y Debes morir tienen lo suyo: en la pantalla de mapas se ve la marca de ese modo y esa dificultad (armas, retos o segundos) con sus
// estrellas, y en los resultados el mejor puntaje de ese modo. Antes aparecia lo de Los Mercenarios
static RM* modoRM(bool crear){
    char k[80]; const char* d=g_mapa?g_mapaDir:0; if(d&&slen(d)>54) return 0; join(k,"@g",""); k[2]=(char)('0'+g_modo); k[3]=(char)('1'+(g_modo==1?g_dif+(g_azarosa?3:0):g_modo==2?g_dDif:g_eDif)); k[4]='/'; k[5]=0;
    if(d) join(k+5,d,""); else{ u32 m=*(u32*)(0xC6D888+g_delta); if(m>3) return 0; k[5]=(char)('1'+m); k[6]=0; } return rmDe(k,crear); }
static void modoRec(Tabla* t){
    int f=picBase(),r=recFila(),pj=r>=0?5+g_cur:filaBase(),m=g_modo+1,d=g_modo==1?g_dif+(g_azarosa?3:0):g_modo==2?g_dDif:g_eDif; for(int i=0;i<4;i++){ t->mapa[i].puntos=0; t->mapa[i].quien=f; t->mapa[i].nuevo=0; t->estrellas[f][i]=0; }
    if(!g_selector){ RM* q=modoRM(false); u32 i=g_mapa?0:*(u32*)(0xC6D888+g_delta); if(q&&i<4){ t->mapa[i].puntos=q->p; t->estrellas[f][i]=q->e; } return; }
    for(int i=0;i<4;i++){ int k=g_pag>0?4+(g_pag-1)*4+i:i; if(k>=4+g_nMapas) continue; Marca z=marca(m,d,k,pj); t->mapa[i].puntos=z.v; t->estrellas[f][i]=z.e; } }
static void modoGuarda(){
    if(g_pr.ya) return; u32 pts=*(u32*)(0xC6D84C+g_delta),est=*(u32*)(0xC6D83C+g_delta); if(!pts||pts>9999999) return; RM* q=modoRM(true); if(!q) return; bool c=false;
    if(pts>q->p){ q->p=pts; c=true; } if(est<=5&&est>q->e){ q->e=est; c=true; } if(c) escribirRM(); }
