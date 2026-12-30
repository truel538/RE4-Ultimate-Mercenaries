// ---------- los que se mueven como Ada ----------
// Quieto, caminar y correr con un arma en la mano salen del archivo del arma. Para los que usan los movimientos de Ada se arman aparte, con el juego de cada
// uno, en personajes\_comun\ada. Antes solo los armaba el creador: quien bajaba un personaje ya hecho y no lo abria se quedaba sin ellos. Es la misma cuenta
// que conversor.js (armaAda y patadaAda) y tiene que dar los mismos archivos, byte por byte
typedef signed char i8;
struct AdaL{ i8 f[7],s[7]; };
struct AdaU{ i8 arma[9]; AdaL l; i8 de; AdaL a; i8 v[6],va[6]; };
struct AdaD{ i8 arma[7]; i8 f[7]; i8 de; i8 a[7]; };
#define PIS_ {{7,9,11,13,15,17,19},{8,10,12,14,16,18,20}}
#define PISA_ {{7,17,19,9,11,13,15},{8,18,20,10,12,14,16}}
#define SUE_(a,s) {{a,a+5,a+6,a+1,a+2,a+3,a+4},{-1,s+4,s+5,s,s+1,s+2,s+3}}
static const AdaU ADA_U[]={
    {{1,2,3,4,5,6,15,18,-1},PIS_,38,PISA_,{21,22,23,24,25,26},{23,24,25,26,21,22}},
    {{17,-1},{{6,7,8,9,10,11,12},{-1,23,24,25,26,27,28}},38,PISA_,{63,64,65,66,67,68},{21,22,23,24,25,26}},
    {{11,20,-1},{{9,10,12,14,16,18,20},{-1,11,13,15,17,19,21}},39,{{9,18,20,10,12,14,16},{-1,19,21,11,13,15,17}},{48,49,50,51,52,53},{48,49,50,51,52,53}},
    {{0,-1},SUE_(0,7),34,SUE_(0,7),{13,14,15,16,17,18},{13,14,15,16,17,18}},
    {{19,-1},SUE_(4,22),30,SUE_(4,22),{28,29,30,31,32,33},{28,29,30,31,32,33}},
    {{13,-1},SUE_(4,30),30,SUE_(4,22),{36,37,38,39,40,41},{28,29,30,31,32,33}},
    {{16,-1},{{4,10,11,5,6,8,9},{-1,27,28,23,24,25,26}},30,SUE_(4,22),{46,47,48,49,50,51},{28,29,30,31,32,33}}};
static const AdaD ADA_D[]={{{7,33,8,-1},{6,8,10,12,14,16,18},48,{6,8,10,12,14,16,18}},{{9,21,24,10,31,32,-1},{10,11,12,13,14,15,20},40,{10,11,12,13,14,15,20}},{{12,55,-1},{9,10,12,14,16,18,20},49,{9,10,12,14,16,18,20}},{{14,25,51,52,-1},{7,8,9,10,11,12,13},48,{6,8,10,12,14,16,18}},{{46,-1},{4,9,10,5,6,7,8},48,{6,8,10,12,14,16,18}}};
static const u8 ADA_DE[]={30,34,38,39,40,48,49};
// un movimiento, abierto por huesos
struct MovE{ u16 c; const u8* t; const u8* x; u16 nt[2048]; }; struct MovH{ u8 ti,fo,id,z; MovE e[3]; }; struct Mov{ u16 fr; u8 n; MovH h[255]; };
static u16 r16(const u8* p){ return (u16)(p[0]|p[1]<<8); } static u32 r32(const u8* p){ return p[0]|p[1]<<8|p[2]<<16|(u32)p[3]<<24; }
static bool movLee(const u8* d,u32 n,Mov& m){
    static const u8 PESO[11]={12,8,6,0,10,6,4,0,9,5,3}; if(n<8) return false; m.fr=r16(d); m.n=d[2]; u32 c=m.n,p=(3+3*c+3)&~3u; if(p+4+4*c>n) return false;
    for(u32 k=0;k<c;k++){ MovH& h=m.h[k]; h.ti=d[3+2*k]; h.fo=d[4+2*k]; h.id=d[3+2*c+k]; u32 y=h.fo>>4; h.z=y<11?PESO[y]:0; if(!h.z) return false; u32 q=r32(d+p+4+4*k);
        for(int a=0;a<3;a++){ if(q>n||n-q<2) return false; MovE& e=h.e[a]; e.c=r16(d+q); q+=2; U64 l=2*(U64)e.c+(U64)e.c*h.z; if(e.c>2048||l>n-q) return false; for(u32 i=0;i<e.c;i++) e.nt[i]=r16(d+q+2*i); e.x=d+q+2*e.c; q+=(u32)l; } } return true; }
static u32 movEscribe(const Mov& m,u8* o,u32 cap){
    u32 c=m.n,p=(3+3*c+3)&~3u,q=p+4+4*c; if(q>cap) return 0; memset(o,0,q); o[0]=(u8)m.fr; o[1]=(u8)(m.fr>>8); o[2]=(u8)c;
    for(u32 k=0;k<c;k++){ const MovH& h=m.h[k]; o[3+2*k]=h.ti; o[4+2*k]=h.fo; o[3+2*c+k]=h.id; memcpy(o+p+4+4*k,&q,4); for(int a=0;a<3;a++){ const MovE& e=h.e[a]; u32 l=e.c*h.z; if((U64)q+2+2*e.c+l+64>cap) return 0; memcpy(o+q,&e.c,2); q+=2; memcpy(o+q,e.nt,2*e.c); q+=2*e.c; memcpy(o+q,e.x,l); q+=l; } if(q&1) o[q++]=0; }
    while(q&31) o[q++]=0; u8 z[4]={(u8)(q>>24),(u8)(q>>16),(u8)(q>>8),(u8)q}; memcpy(o+p,z,4); return q; }      // el tamano va al reves que el resto
static bool deBrazo(const MovH& h){ return h.id>=5&&h.id<=16; }      // las armas largas van con las dos manos: los brazos quedan como el juego los puso para esa arma
static u32 movMezcla(const u8* l,u32 nl,const u8* a,u32 na,u8* o,u32 cap){
    Mov *L=(Mov*)pl_pide(sizeof(Mov)*3),*A=L?L+1:0,*R=L?L+2:0; u32 r=0; if(L&&movLee(l,nl,*L)&&movLee(a,na,*A)&&A->fr){
        double k=(double)L->fr/(double)A->fr; for(u32 i=0;i<A->n;i++) for(MovE& e:A->h[i].e){ int an=-1,u=(int)e.c-1; for(int j=0;j<=u;j++){ int t=e.nt[j],x=(int)(t*k+.5); if(x>(int)L->fr-(u-j)) x=(int)L->fr-(u-j); if(x<an+1) x=an+1; if(!j&&!t) x=0; an=x; e.nt[j]=(u16)x; } }
        bool hay[256]; memset(hay,0,sizeof hay); for(u32 i=0;i<L->n;i++) hay[L->h[i].id]=true; bool deA[256]; memset(deA,0,sizeof deA); for(u32 i=0;i<A->n;i++) deA[A->h[i].id]=true; u32 n=0; R->fr=L->fr;
        for(u32 i=0;i<A->n&&n<255;i++) if(!deBrazo(A->h[i])&&hay[A->h[i].id]) R->h[n++]=A->h[i]; for(u32 i=0;i<L->n&&n<255;i++) if(deBrazo(L->h[i])||!deA[L->h[i].id]) R->h[n++]=L->h[i];
        MovH* tmp=(MovH*)pl_pide(sizeof(MovH)); if(tmp){ for(u32 i=1;i<n;i++) for(u32 j=i;j&&R->h[j-1].id>R->h[j].id;j--){ memcpy(tmp,&R->h[j],sizeof(MovH)); memcpy(&R->h[j],&R->h[j-1],sizeof(MovH)); memcpy(&R->h[j-1],tmp,sizeof(MovH)); } pl_suelta(tmp); R->n=(u8)n; r=movEscribe(*R,o,cap); } }
    pl_suelta(L); return r; }
// rearma el .udas con las partes nuevas, en el mismo orden que el creador
static struct AdaN{ const u8* p; u32 n; } g_adaN[MAXP];
static u8* adaPaquete(const Udas& u,u32* tot){
    u32 tam=r32(u.d+0x24),s2=r32(u.d+0x4C),un[MAXP],m=0; U64 cap=(U64)u.n+0x1000; for(u32 i=0;i<u.cant;i++) cap+=g_adaN[i].n+64; u8* o=(u8*)pl_pide(cap); if(!o) return 0;
    for(u32 i=0;i<u.cant;i++){ u32 j=0; while(j<m&&un[j]<u.of[i]) j++; if(j<m&&un[j]==u.of[i]) continue; for(u32 k=m;k>j;k--) un[k]=un[k-1]; un[j]=u.of[i]; m++; }
    u32 b=0x400,q=un[0]; if(u.n<0x400||u.ini+(U64)tam>u.n){ pl_suelta(o); return 0; } memcpy(o,u.d,0x400); memcpy(o+b,u.d+u.ini,q); u32* t=(u32*)(o+b+16);
    for(u32 i=0;i<m;i++){ u32 sig=i+1<m?un[i+1]:tam,n=0,nv=0; const u8* p=u.d+u.ini+un[i]; n=sig-un[i]; for(u32 k=0;k<u.cant;k++) if(u.of[k]==un[i]) nv++; if(nv==1) for(u32 k=0;k<u.cant;k++) if(u.of[k]==un[i]&&g_adaN[k].p){ p=g_adaN[k].p; n=g_adaN[k].n; } for(u32 k=0;k<u.cant;k++) if(u.of[k]==un[i]) t[k]=q; memcpy(o+b+q,p,n); q+=n; while(q&31) o[b+q++]=0; }
    for(u32 k=0;k<u.cant;k++) if(g_adaN[k].p){ u32 nv=0; for(u32 j=0;j<u.cant;j++) if(u.of[j]==u.of[k]) nv++; if(nv>1){ t[k]=q; memcpy(o+b+q,g_adaN[k].p,g_adaN[k].n); q+=g_adaN[k].n; while(q&31) o[b+q++]=0; } }
    *(u32*)(o+0x24)=q; if(s2>=0x400&&s2<u.n){ *(u32*)(o+0x4C)=0x400+q; memcpy(o+b+q,u.d+s2,u.n-s2); *tot=b+q+u.n-s2; } else *tot=b+q; return o; }
static bool adaPasa(const Udas& u,int i,const Udas& x,int j,const char* t){ if(i<0||j<0) return true; if((u32)i>=u.cant||(u32)j>=x.cant||!es3(u.marca(i),t)||!es3(x.marca(j),t)) return false; g_adaN[i].p=x.parte(j); g_adaN[i].n=x.lar[j]; return true; }
static u8* adaArma(int n,const Udas& u,const Udas* de,u32* tot){
    memset(g_adaN,0,sizeof g_adaN); auto cual=[&](int a)->const Udas&{ int i=0; while(ADA_DE[i]!=a) i++; return de[i]; };
    for(auto& U:ADA_U) for(int q=0;U.arma[q]>=0;q++) if(U.arma[q]==n){ const Udas& x=cual(U.de); for(int k=0;k<7;k++) if(!adaPasa(u,U.l.f[k],x,U.a.f[k],"FCV")||!adaPasa(u,U.l.s[k],x,U.a.s[k],"SEQ")) return 0; for(int k=0;k<6;k++) if(!adaPasa(u,U.v[k],x,U.va[k],"FCV")) return 0; return adaPaquete(u,tot); }
    for(auto& D:ADA_D) for(int q=0;D.arma[q]>=0;q++) if(D.arma[q]==n){ const Udas& x=cual(D.de); const u32 C=0x40000; u8* b=(u8*)pl_pide(7*(U64)C); if(!b) return 0; bool ok=true; for(int k=0;k<7&&ok;k++){ u32 i=D.f[k],j=D.a[k]; if(i>=u.cant||j>=x.cant||!es3(u.marca(i),"FCV")||!es3(x.marca(j),"FCV")){ ok=false; break; } u32 r=movMezcla(u.parte(i),u.lar[i],x.parte(j),x.lar[j],b+k*C,C); if(!r) ok=false; g_adaN[i].p=b+k*C; g_adaN[i].n=r; } u8* o=ok?adaPaquete(u,tot):0; pl_suelta(b); return o; }
    return 0; }
static bool usaAda(){                                    // hay algun personaje que se mueva como ella?
    bool r=false; Busca* f=(Busca*)VirtualAlloc(0,sizeof(Busca)*2,0x3000,4); Ruta per(g_raiz,w_("personajes")); H h=FindFirstFileW(Ruta(per,w_("\\*")),f);
    if(h!=(H)-1){ do{ if(!(f->at&0x10)||f->nom[0]=='.'||f->nom[0]=='_') continue; char* b=leer(Ruta(Ruta(per,w_("\\"),f->nom),w_("\\personaje.ini"))); if(!b) continue; const char* s=b; static char k[64],v[512]; bool mov=false,ada=false; while(dato(s,k,v)){ if(igual(k,"movimientos")&&v[0]){ mov=true; ada=igual(v,"ada"); } } (void)mov; if(ada) r=true; libera(b); }while(!r&&FindNextFileW(h,f)); FindClose(h); } libera(f); return r; }
static int g_adaMal=0;
static void armasAda(){
    static const u8 N[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,24,25,31,32,33,46,51,52,55}; g_adaMal=0; if(!A.hayJuego||!g_raiz[0]) return; Ruta co(g_raiz,w_("personajes\\_comun")),d1(co,w_("\\ada")),d2(d1,w_("\\Em"));
    auto nom=[](W* w,int n){ static const W* const P=w_("wep"); for(int i=0;i<3;i++) w[i]=P[i]; w[3]=(W)('0'+n/10); w[4]=(W)('0'+n%10); const W* s=w_(".udas"); int i=0; do w[5+i]=s[i]; while(s[i++]); };
    W w[20]; Ruta pat(d1,w_("\\patada.fcv")); bool falta=!hay(pat); for(u8 n:N){ nom(w,n); if(!hay(Ruta(d2,w_("\\"),w))) falta=true; } if(!falta||!usaAda()) return; CreateDirectoryW(co,0); CreateDirectoryW(d1,0); CreateDirectoryW(d2,0); W p[LP];
    if(!hay(pat)){ Dato a={0,0,0}; if(delJuego(w_("Em\\pl0b.udas"),p)) a=abrir(p); static Udas U; Mov* m=(Mov*)pl_pide(sizeof(Mov)); if(!m||!partes(U,a)||U.cant<=33||!movLee(U.parte(33),U.lar[33],*m)||!escribirB(pat,U.parte(33),U.lar[33])) g_adaMal++; pl_suelta(m); libera(a.p); }
    static Udas X[7]; Dato dx[7]; memset(dx,0,sizeof dx); bool ok=true; for(int i=0;i<7;i++){ nom(w,ADA_DE[i]); if(!delJuego(Ruta(w_("Em\\"),w),p)){ ok=false; continue; } dx[i]=abrir(p); if(!partes(X[i],dx[i])) ok=false; }
    if(!ok) g_adaMal++; else for(u8 n:N){ nom(w,n); Ruta sal(d2,w_("\\"),w); if(hay(sal)) continue; Dato a={0,0,0}; if(delJuego(Ruta(w_("Em\\"),w),p)) a=abrir(p); static Udas U; u32 t=0; u8* o=partes(U,a)?adaArma(n,U,X,&t):0; if(!o||!escribirB(sal,o,t)) g_adaMal++; pl_suelta(o); libera(a.p); }
    for(auto& x:dx) libera(x.p); }
