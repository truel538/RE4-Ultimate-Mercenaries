// ---------- preparar los archivos para el juego que esta instalado ----------
// El HD Project cambia los modelos y el lugar de sus texturas. Los mapas agregados y las armas de Ada llevan partes del juego original: aca se arma una copia
// con esas partes sacadas del juego instalado, en Bin32\mercenario\_preparado. Con el juego original no cambia nada y no se arma nada.
// El mod busca nombre.clave, y la clave sale del tamano y la fecha del archivo de origen (preparado.h, en el mod)
#define PREP_V 1
// ---- .lfs: LZX en bloques de 64K ----
struct Huff{ int n; u8 len[720]; u16 sym[720]; u32 first[18],off[18],cnt[18]; };
static struct Lzx{ const u8* in; u32 inl,ip; U64 bb; int bc,err,type; u32 left; Huff M,L,A,T; u32 pb[51]; u8 eb[51]; } Z_;
static void z_need(int n){ Lzx& z=Z_; while(z.bc<n){ u32 w=0; if(z.ip+1<z.inl) w=z.in[z.ip]|z.in[z.ip+1]<<8; else if(z.ip<z.inl) w=z.in[z.ip]; else if(z.ip>z.inl+8) z.err=1; z.ip+=2; z.bb=(z.bb<<16)|w; z.bc+=16; } }
static u32 z_get(int n){ Lzx& z=Z_; if(!n) return 0; if(n>16){ u32 v=z_get(n-16); return v<<16|z_get(16); } z_need(n); u32 v=(u32)(z.bb>>(z.bc-n))&((1u<<n)-1); z.bc-=n; return v; }
static void z_build(Huff& h,int n){ h.n=n; memset(h.cnt,0,sizeof h.cnt); for(int i=0;i<n;i++) h.cnt[h.len[i]]++; h.cnt[0]=0; u32 c=0,o=0; for(int l=1;l<=16;l++){ c=(c+(l>1?h.cnt[l-1]:0))<<1; h.first[l]=c; h.off[l]=o; o+=h.cnt[l]; } u32 p[18]; for(int l=0;l<18;l++) p[l]=h.off[l]; for(int i=0;i<n;i++) if(h.len[i]) h.sym[p[h.len[i]]++]=(u16)i; }
static int z_dec(Huff& h){ Lzx& z=Z_; z_need(16); for(int l=1;l<=16;l++){ u32 v=(u32)(z.bb>>(z.bc-l))&((1u<<l)-1); if(h.cnt[l]&&v>=h.first[l]&&v-h.first[l]<h.cnt[l]){ z.bc-=l; return h.sym[h.off[l]+v-h.first[l]]; } } z.err=2; return 0; }
static void z_lens(u8* l,int a,int b){ Lzx& z=Z_; for(int i=0;i<20;i++) z.T.len[i]=(u8)z_get(4); z_build(z.T,20); for(int i=a;i<b&&!z.err;){ int s=z_dec(z.T),n; if(s==17){ n=z_get(4)+4; while(n--&&i<b) l[i++]=0; } else if(s==18){ n=z_get(5)+20; while(n--&&i<b) l[i++]=0; } else if(s==19){ n=z_get(1)+4; int q=z_dec(z.T); u8 v=(u8)((l[i]+17-q)%17); while(n--&&i<b) l[i++]=v; } else{ l[i]=(u8)((l[i]+17-s)%17); i++; } } }
static bool z_lzx(const u8* src,u32 sl,u8* out,u32 ol){
    Lzx& z=Z_; int j=0; for(int i=0;i<51;i+=2){ z.eb[i]=(u8)j; if(i+1<51) z.eb[i+1]=(u8)j; if(i&&j<17) j++; } u32 q=0; for(int i=0;i<51;i++){ z.pb[i]=q; q+=1u<<z.eb[i]; }
    const int ns=34; z.in=src; z.inl=sl; z.ip=0; z.bb=0; z.bc=0; z.err=0; z.left=0; z.type=0; memset(z.M.len,0,sizeof z.M.len); memset(z.L.len,0,sizeof z.L.len); u32 R0=1,R1=1,R2=1,o=0; if(z_get(1)) z_get(32);
    while(o<ol&&!z.err){ u32 fe=o+32768; if(fe>ol) fe=ol;
        while(o<fe&&!z.err){
            if(!z.left){ z.type=(int)z_get(3); z.left=z_get(24); if(z.type==2){ for(int i=0;i<8;i++) z.A.len[i]=(u8)z_get(3); z_build(z.A,8); }
                if(z.type==1||z.type==2){ z_lens(z.M.len,0,256); z_lens(z.M.len,256,256+ns*8); z_build(z.M,256+ns*8); z_lens(z.L.len,0,249); z_build(z.L,249); }
                else if(z.type==3){ int k=z.bc&15; if(!k) k=16; if(z.bc<k) z_need(16); z.bc-=k; z.ip-=z.bc/8; z.bc=0; if(z.ip+12>sl) return false; u32 r[3]; memcpy(r,src+z.ip,12); R0=r[0]; R1=r[1]; R2=r[2]; z.ip+=12; } else return false; }
            u32 n=z.left; if(n>fe-o) n=fe-o; if(!n) return false;
            if(z.type==3){ if(z.ip+n>sl) return false; memcpy(out+o,src+z.ip,n); z.ip+=n; o+=n; z.left-=n; if(!z.left&&(z.ip&1)) z.ip++; continue; }
            u32 e=o+n,s0=o; while(o<e&&!z.err){ int m=z_dec(z.M); if(m<256){ out[o++]=(u8)m; continue; } m-=256; u32 ml=m&7; if(ml==7) ml+=z_dec(z.L); ml+=2; u32 s=m>>3,of;
                if(s==0) of=R0; else if(s==1){ of=R1; R1=R0; R0=of; } else if(s==2){ of=R2; R2=R0; R0=of; } else{ int x=z.eb[s]; if(z.type==2&&x>=3){ of=z.pb[s]-2+(z_get(x-3)<<3); of+=z_dec(z.A); } else of=z.pb[s]-2+z_get(x); R2=R1; R1=R0; R0=of; }
                if(!of||of>o||o+ml>ol) return false; while(ml--){ out[o]=out[o-of]; o++; } }
            z.left-=(o-s0)<=z.left?o-s0:z.left; }
        if(z.bc&15) z.bc-=z.bc&15; }
    return !z.err; }
static u8* deLfs(const u8* d,u32 n,u32* tot){
    const u32* h=(const u32*)d; if(n<28||h[0]!=0x584C4452||h[2]>0x4000000||h[4]>4096||20+8*(U64)h[4]>n) return 0; u8 *o=(u8*)pl_pide(h[2]+70000),*t=(u8*)pl_pide(200000); u32 p=0; bool ok=o&&t;
    for(u32 i=0;ok&&i<h[4];i++){ u32 cs=h[5+2*i],of=h[6+2*i],ul=h[2]-p<65536?h[2]-p:65536; U64 a=20+(U64)(of&~1u); if(a>n||(!(of&1)&&a+ul>n)){ ok=false; break; } if((of&1)&&cs>n-a) cs=(u32)(n-a); const u8* s=d+a; if(!(of&1)){ memcpy(o+p,s,ul); p+=ul; continue; }
        u32 q=0,k=0; while(q+5<=cs){ u32 cl; if(s[q]==0xFF){ cl=s[q+3]<<8|s[q+4]; q+=5; } else{ cl=s[q]<<8|s[q+1]; q+=2; } if(!cl||q+cl>cs||k+cl>199000) break; memcpy(t+k,s+q,cl); k+=cl; q+=cl; } if(!z_lzx(t,k,o+p,ul)) ok=false; p+=ul; }
    pl_suelta(t); if(!ok||p!=h[2]){ pl_suelta(o); return 0; } *tot=h[2]; return o; }
// ---- archivos ----
struct Dato{ u8* p; u32 n; u32 clave; };
static u32 mezclaClave(u32 x,const void* b,u32 n){ for(u32 i=0;i<n;i++) x=(x^((const u8*)b)[i])*16777619u; return x; }
static u32 claveDe(const W* p){ static Busca f; H h=FindFirstFileW(p,&f); if(h==(H)-1) return 0; FindClose(h); u32 k[3]={f.t[4],f.t[5],f.bajo}; return mezclaClave(2166136261u,k,12); }
static bool delJuego(const W* rel,W* o){ Ruta a(g_juego,w_("\\BIO4\\"),rel); if(hay(a)){ wc(o,a); return true; } Ruta b(a,w_(".lfs")); if(hay(b)){ wc(o,b); return true; } return false; }      // igual que el juego: primero el suelto
static Dato abrir(const W* p){ Dato d={0,0,0}; d.p=(u8*)leer(p,&d.n); if(d.p&&d.n>28&&*(u32*)d.p==0x584C4452){ u32 n=0; u8* q=deLfs(d.p,d.n,&n); libera(d.p); d.p=q; d.n=n; } return d; }
static bool escribirB(const W* p,const u8* b,u32 n){ Ruta t(p,w_(".tmp")); H f=CreateFileW(t,0x40000000,0,0,2,0x80,0); if(f==(H)-1) return false; u32 k=0; bool ok=WriteFile(f,b,n,&k,0)&&k==n; CloseHandle(f); if(ok&&MoveFileExW(t,p,1)) return true; DeleteFileW(t); return false; }
// ---- .udas: cabecera, una lista de partes con su marca de tres letras, y el sonido ----
enum{ MAXP=300 }; struct Udas{ u8* d; u32 n,ini,cant; u32 of[MAXP],lar[MAXP]; const char* marca(u32 i)const{ return (const char*)d+ini+16+4*cant+4*i; } const u8* parte(u32 i)const{ return d+ini+of[i]; } };
static bool partes(Udas& u,const Dato& a){
    memset(&u,0,sizeof u); if(!a.p||a.n<0x100) return false; const u32* h=(const u32*)(a.p+0x20); u.d=a.p; u.n=a.n; u.ini=h[3]; u32 tam=h[1]; if(h[0]||u.ini<0x40||u.ini>=a.n||tam>a.n-u.ini||tam<32) return false; u.cant=*(u32*)(a.p+u.ini); if(!u.cant||u.cant>MAXP||16+8*u.cant>tam) return false;
    memcpy(u.of,a.p+u.ini+16,4*u.cant); for(u32 i=0;i<u.cant;i++){ if(u.of[i]>tam) return false; u32 f=tam; for(u32 j=0;j<u.cant;j++) if(u.of[j]>u.of[i]&&u.of[j]<f) f=u.of[j]; u.lar[i]=f-u.of[i]; } return true; }
static bool es3(const char* a,const char* b){ return a[0]==b[0]&&a[1]==b[1]&&a[2]==b[2]; }
static bool mismas(const u8* a,u32 n,const u8* b,u32 m){ u32 k=n<m?n:m; for(u32 i=0;i<k;i++) if(a[i]!=b[i]) return false; for(u32 i=k;i<n;i++) if(a[i]) return false; for(u32 i=k;i<m;i++) if(b[i]) return false; return true; }
static bool visual(const char* t,bool arma){ static const char* const V[]={"BIN","TPL","EFF","SMD","SMX","SHD","LIT","TEX","ETM"}; for(int i=0;i<(arma?3:9);i++) if(es3(t,V[i])) return true; return false; }
static int laMisma(const Udas& u,u32 i,const Udas& z){ u32 k=0; for(u32 j=0;j<i;j++) if(es3(u.marca(j),u.marca(i))) k++; for(u32 j=0;j<z.cant;j++) if(es3(z.marca(j),u.marca(i))&&!k--) return (int)j; return -1; }      // la que ocupa el mismo lugar entre las de su clase
// 0: no hace falta, 1: armado, -1: no se pudo
static int armar(const Udas& u,const Udas& z,const Udas* objetos,bool arma,const W* sal){
    static const u8* p[MAXP]; static u32 l[MAXP]; bool cambia=false; if(arma&&u.cant!=z.cant) return -1; const u32* s1=(const u32*)(u.d+0x40); bool son=s1[0]==4; if(!son&&s1[0]!=0xFFFFFFFF) return -1; u32 fin=son?s1[3]:u.n; if(fin<u.ini||fin>u.n) return -1;
    for(u32 i=0;i<u.cant;i++){ p[i]=u.parte(i); l[i]=u.lar[i]; const Udas* q=0; int j=-1; if(!arma&&es3(u.marca(i),"ITM")){ q=objetos; j=laMisma(u,i,*q); } else if(visual(u.marca(i),arma)){ q=&z; j=laMisma(u,i,z); } if(j>=0&&!mismas(p[i],l[i],q->parte((u32)j),q->lar[j])){ p[i]=q->parte((u32)j); l[i]=q->lar[j]; cambia=true; } }
    if(!cambia) return 0; U64 tot=(16+8*(U64)u.cant+31)/32*32; u32 cab=(u32)tot; for(u32 i=0;i<u.cant;i++) tot+=(l[i]+31)/32*32; u32 resto=u.n-fin; if(tot>0x8000000) return -1; u8* o=(u8*)pl_pide(u.ini+tot+resto); if(!o) return -1;
    memcpy(o,u.d,u.ini); u8* b=o+u.ini; memcpy(b,u.d+u.ini,16); memcpy(b+16+4*u.cant,u.d+u.ini+16+4*u.cant,4*u.cant); u32 k=cab; for(u32 i=0;i<u.cant;i++){ ((u32*)(b+16))[i]=k; memcpy(b+k,p[i],l[i]); k+=(l[i]+31)/32*32; }
    memcpy(b+k,u.d+fin,resto); *(u32*)(o+0x24)=k; if(son) *(u32*)(o+0x4C)=u.ini+k; bool ok=escribirB(sal,o,u.ini+k+resto); pl_suelta(o); return ok?1:-1; }
// ---- el maletin: el HD Project dejo la TMP de HUNK sin cambiar en las piezas de Leon, que en el mod usan todos ----
static int armarMaletin(const Dato& a,const Dato& b,const W* sal){
    const u32 B=124,T=125; if(!a.p||!b.p||a.n<0x2000||b.n<0x2000) return -1; const u32 *x=(const u32*)a.p,*y=(const u32*)b.p; if(x[0]!=408||y[0]!=408) return -1;
    auto fin=[](const Dato& d,u32 k){ const u32* o=(const u32*)d.p; u32 f=d.n; for(u32 i=0;i<408;i++) if(o[4+i]>o[4+k]&&o[4+i]<f) f=o[4+i]; return f; };
    u32 xb=x[4+B],yb=y[4+B],xt=x[4+T],yt=y[4+T]; if(!xb||!yb||!xt||!yt||xb>=a.n||yb>=b.n||xt+0xA8>a.n||yt+0xA8>b.n) return -1; u32 lb=fin(b,B)-yb,lt=fin(b,T)-yt,lx=fin(a,T)-xt; if(mismas(a.p+xb,fin(a,B)-xb,b.p+yb,lb)) return 0; if(lt!=lx||lt<0x98) return -1;
    u32 d0=*(const u32*)(b.p+yt+0x2C); if(d0!=0x90&&d0!=0x98){ d0=0x90; } u32 n=(a.n+31)/32*32,m=n+(lb+31)/32*32; u8* o=(u8*)pl_pide(m+lt+64); if(!o) return -1; memcpy(o,a.p,a.n); memcpy(o+n,b.p+yb,lb); memcpy(o+m,a.p+xt,lt); memcpy(o+m,b.p+yt,0x90);      // el modelo nuevo; las texturas, las de este paquete
    ((u32*)o)[4+B]=n; ((u32*)o)[4+T]=m; bool ok=escribirB(sal,o,m+(lt+31)/32*32); pl_suelta(o); return ok?1:-1; }
// ---- todo junto ----
static void hexW(W* o,u32 v){ for(int i=0;i<8;i++) o[i]=(W)"0123456789abcdef"[v>>(28-4*i)&15]; o[8]=0; }
static char g_marca[16000],g_marcaN[16000]; static int g_prepHechos,g_prepMal;
static bool yaEsta(const char* l){ u32 n=largo(l); for(const char* s=g_marca;*s;){ u32 i=0; while(i<n&&s[i]==l[i]) i++; if(i==n) return true; while(*s&&*s!='\n') s++; if(*s) s++; } return false; }
static void unPreparado(const W* nom,const char* clase,const W* origen,const W* fuente,const W* otra,const W* rel){     // clase: m mapa, a arma, p piezas del maletin
    u32 c=claveDe(origen),v=PREP_V,dep=mezclaClave(claveDe(fuente),&v,4); if(otra){ u32 x=claveDe(otra); dep=mezclaClave(dep,&x,4); } W hx[10]; hexW(hx,c); Ruta raiz(g_juego,w_("\\Bin32\\mercenario\\_preparado")),dir(raiz,w_("\\"),nom,w_(".")); wp(dir.s,hx); Ruta sal(dir,rel);
    char l[300],t[200]; aU(nom,t,180); copia(l,clase,300); pega(l," ",300); pega(l,t,300); W h2[10]; char q[12]; hexW(h2,c); aU(h2,q,12); pega(l," ",300); pega(l,q,300); hexW(h2,dep); aU(h2,q,12); pega(l," ",300); pega(l,q,300); pega(l," ",300); u32 k=largo(l);
    int r=-1; char si[304],no[304]; copia(si,l,304); pega(si,"1",304); copia(no,l,304); pega(no,"0",304); if(yaEsta(no)) r=0; else if(yaEsta(si)&&hay(sal)) r=1;
    else{ g_prepHechos++; if(hay(dir)) borrarArbol(dir); Dato a=abrir(origen),b=abrir(fuente),e={0,0,0}; if(otra) e=abrir(otra); CreateDirectoryW(raiz,0); CreateDirectoryW(dir,0); W s2[LP]; wc(s2,sal); u32 n0=wl(dir),n1=wl(s2); for(u32 i=n0+1;i<n1;i++) if(s2[i]=='\\'){ s2[i]=0; CreateDirectoryW(s2,0); s2[i]='\\'; }
        if(clase[0]=='p') r=armarMaletin(a,b,sal); else{ static Udas U,Zo,R; if(partes(U,a)&&partes(Zo,b)&&(!otra||partes(R,e))) r=armar(U,Zo,&R,clase[0]=='a',sal); } libera(a.p); libera(b.p); libera(e.p); if(r!=1) borrarArbol(dir); if(r<0) g_prepMal++; }
    l[k]=r==1?'1':r==0?'0':'x'; l[k+1]=0; pega(g_marcaN,l,16000); pega(g_marcaN,"\r\n",16000); }
static void preparar(){                                  // corre al tocar Jugar, despues de copiar
    Ruta me(g_juego,w_("\\Bin32\\mercenario")),raiz(me,w_("\\_preparado")); g_marcaN[0]=0; g_marca[0]=0; g_prepHechos=g_prepMal=0; char* b=leer(Ruta(raiz,w_("\\marca.txt"))); if(b){ copia(g_marca,b,16000); libera(b); }
    static Busca f; W r4[LP]; bool hay4=delJuego(w_("St4\\r400.udas"),r4); H h=hay4?FindFirstFileW(Ruta(me,w_("\\mapas\\*")),&f):(H)-1;
    if(h!=(H)-1){ do{ if(!(f.at&0x10)||f.nom[0]=='.'||f.nom[0]=='_') continue; W nom[260]; wc(nom,f.nom); Ruta m(me,w_("\\mapas\\"),nom),o(m,w_("\\st4\\r400.udas")); char* t=leer(Ruta(m,w_("\\mapa.ini"))); if(!t) continue; int paq=0; const char* s=t; char k[64],v[512]; while(dato(s,k,v)) if(igual(k,"paquete")) paq=ent(v); libera(t); if(paq<=0||paq>0xFFF||!hay(o)) continue;
            W z[]={'S','t',0,'\\','r',0,0,0,'.','u','d','a','s',0}; const char* X="0123456789abcdef"; z[2]=(W)X[paq>>8]; z[5]=(W)X[paq>>8]; z[6]=(W)X[paq>>4&15]; z[7]=(W)X[paq&15]; W zo[LP]; if(delJuego(z,zo)) unPreparado(nom,"m",o,zo,r4,w_("\\st4\\r400.udas")); }while(FindNextFileW(h,&f)); FindClose(h); }
    static Busca g; h=FindFirstFileW(Ruta(me,w_("\\personajes\\_comun\\ada\\Em\\wep*.udas")),&g); if(h!=(H)-1){ do{ W nom[260],w[20]; wc(nom,g.nom); u32 n=wl(nom); if(n!=10) continue; Ruta o(me,w_("\\personajes\\_comun\\ada\\Em\\"),nom); W j[LP]; if(!delJuego(Ruta(w_("Em\\"),nom),j)) continue; wc(w,w_("ada_")); nom[5]=0; wp(w,nom); nom[5]='.'; unPreparado(w,"a",o,j,0,Ruta(w_("\\em\\"),nom)); }while(FindNextFileW(h,&g)); FindClose(h); }
    static const W* const ID[]={w_("eng"),w_("esp"),w_("fra"),w_("ger"),w_("ita"),w_("jpn"),w_("chs"),w_("cht")}; for(auto i:ID){ W a[LP],c[LP]; if(!delJuego(Ruta(w_("SS\\"),i,w_("\\ss_pzzl.dat")),a)||!delJuego(Ruta(w_("SS\\"),i,w_("\\omk_pzzl.dat")),c)) continue; Ruta n(w_("maletin_"),i); unPreparado(n,"p",a,c,0,w_("\\ss_pzzl.dat")); }
    // lo que quedo de antes se borra
    if(!hay(raiz)&&!g_prepHechos) return; CreateDirectoryW(raiz,0); h=FindFirstFileW(Ruta(raiz,w_("\\*")),&f); if(h!=(H)-1){ do{ if(!(f.at&0x10)||f.nom[0]=='.') continue; char t[300]; aU(f.nom,t,300); int p=(int)largo(t)-9; bool vive=false; if(p>0&&t[p]=='.'){ t[p]=' '; u32 n=largo(t); for(const char* s=g_marcaN;*s;){ const char* q=s+2; u32 i=0; while(i<n&&q[i]==t[i]) i++; if(i==n&&q[n]==' '&&q[n+10]=='1') vive=true; while(*s&&*s!='\n') s++; if(*s) s++; } } if(!vive) borrarArbol(Ruta(raiz,w_("\\"),f.nom)); }while(FindNextFileW(h,&f)); FindClose(h); }
    if(!igual(g_marca,g_marcaN)) escribir(Ruta(raiz,w_("\\marca.txt")),g_marcaN); }
