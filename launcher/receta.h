// ---------- los mapas se arman con el juego de cada uno: receta.bin dice que partes copiar y trae lo poco que es propio (recetas/recetas.js) ----------
// Se hace una vez por mapa, en su carpeta, y se compara con lo que tiene que dar. Con el HD Project, las piezas que cambio salen de sus archivos
static struct RecF{ char n[41]; u32 h; Dato d; Udas u; bool visto,udas,igual; } g_rf[40]; static u32 g_nrf;
struct RecL{ const u8* p; const u8* f; bool mal; u32 u(){ if(f-p<4){ mal=true; return 0; } u32 v; memcpy(&v,p,4); p+=4; return v; } const u8* b(u32 n){ if((U64)(f-p)<n){ mal=true; return 0; } const u8* r=p; p+=n; return r; } };
static u32 fnvB(const u8* b,u32 n){ u32 h=2166136261u; for(u32 i=0;i<n;i++) h=(h^b[i])*16777619u; return h; }
static struct RecC{ char n[41]; Dato d; } g_rcache[24]; static int g_nrc;      // los del juego, abiertos una sola vez para todos los mapas
static RecF* recAbre(u32 i){
    if(i>=g_nrf) return 0; RecF& r=g_rf[i]; if(r.visto) return r.d.p?&r:0; r.visto=true; for(int k=0;k<g_nrc;k++) if(igual(g_rcache[k].n,r.n)) r.d=g_rcache[k].d;
    if(!r.d.p){ W w[60],o[LP]; int k=0; for(;r.n[k]&&k<50;k++) w[k]=r.n[k]=='/'?'\\':(W)r.n[k]; w[k]=0; if(!delJuego(w,o)) return 0; r.d=abrir(o); if(!r.d.p) return 0; if(g_nrc<24){ copia(g_rcache[g_nrc].n,r.n,41); g_rcache[g_nrc++].d=r.d; } }
    u32 l=largo(r.n); r.udas=l>5&&igual(r.n+l-5,".udas"); if(r.udas&&!partes(r.u,r.d)){ r.d.p=0; return 0; } r.igual=fnvB(r.d.p,r.d.n)==r.h; return &r; }
static const u8* recParte(RecF& r,u32 p,u32* n){
    if(!r.udas){ *n=r.d.n; return r.d.p; } if(p==1000){ *n=r.u.ini; return r.d.p; } if(p==1001){ const u32* s=(const u32*)(r.d.p+0x40); u32 f=s[0]==4?s[3]:r.d.n; if(f>r.d.n) f=r.d.n; *n=r.d.n-f; return r.d.p+f; } if(p>=r.u.cant){ *n=0; return r.d.p; } *n=r.u.lar[p]; return r.u.parte(p); }
static bool recOps(RecL& l,u8* o,u32 n){                    // false si algo no estaba: igual se lee toda la lista. Sin o, solo la pasa de largo
    u32 k=0,c=l.u(); bool ok=true; for(u32 i=0;i<c&&!l.mal;i++){ u32 a=l.u(),s=a&255,p=a>>8; if(s==255){ u32 m=l.u(); const u8* b=l.b(m); if(l.mal||m>n-k) return false; if(o) memcpy(o+k,b,m); k+=m; } else if(s==254){ u32 m=l.u(); if(m>n-k) return false; if(o) memset(o+k,0,m); k+=m; }
        else{ u32 d=l.u(),m=l.u(),t=0; if(l.mal||m>n-k) return false; if(!o){ k+=m; continue; } RecF* r=recAbre(s); const u8* b=r?recParte(*r,p,&t):0; if(!b||d>t||m>t-d) ok=false; else memcpy(o+k,b+d,m); k+=m; } }
    return ok&&!l.mal&&k==n; }
static bool recUdas(RecL& l,const W* sal,u32 tot,u32 hash){
    static u8 cab[0x4000]; RecF* z=recAbre(0); if(!z) return false; u32 ini=l.u(); if(ini<0x50||ini>sizeof cab||!recOps(l,cab,ini)) return false; const u8* pre=l.b(16); u32 c=l.u(); if(l.mal||!c||c>MAXP) return false;
    u32 cap=tot+0x2000000,k=(16+8*c+31)/32*32; u8* o=(u8*)pl_pide(cap); if(!o) return false; memcpy(o,cab,ini); u8* b=o+ini; memcpy(b,pre,16); char* mar=(char*)b+16+4*c; bool ok=true,otra=false;
    for(u32 i=0;i<c&&ok;i++){ const u8* t=l.b(4); u32 co=l.u(),n=0; if(l.mal||ini+(U64)k+64>cap){ ok=false; break; } memcpy(mar+4*i,t,4);
        if(co!=0xFFFFFFFF){ u32 e=l.u(),h=l.u(),m=0; RecF* r=recAbre(co&255); const u8* q=r?recParte(*r,co>>8,&m):0; if(l.mal||!q||!m||!r->udas||!es3(r->u.marca(co>>8),(const char*)t)||ini+(U64)k+(m>e?m:e)+64>cap){ ok=false; break; } n=m>e?m:e; memset(b+k,0,n); memcpy(b+k,q,m); if(m!=e&&fnvB(b+k,e)==h) n=e; else{ n=m; if(m!=e||fnvB(b+k,m)!=h) otra=true; } }      // copia de una parte del juego: la que tenga el instalado
        else{ u32 v=l.u(); bool ya=false; if(v>4) l.mal=true; for(u32 x=0;x<v&&!l.mal;x++){ u32 e=l.u(),h=l.u(); if(ini+(U64)k+e+64>cap){ l.mal=true; break; } if(ya){ recOps(l,0,e); continue; } if(recOps(l,b+k,e)&&fnvB(b+k,e)==h){ ya=true; n=e; if(x) otra=true; } } if(!ya||l.mal){ ok=false; break; } }
        ((u32*)(b+16))[i]=k; u32 r=(n+31)/32*32; memset(b+k+n,0,r-n); k+=r; }
    if(ok){ u32 hc=l.u(),nc=l.u(); u32 v=l.u(); bool ya=false; ok=!l.mal&&v<=4&&ini+k+(U64)nc<=cap; for(u32 x=0;x<v&&ok&&!l.mal;x++){ if(ya) recOps(l,0,nc); else ya=recOps(l,b+k,nc)&&fnvB(b+k,nc)==hc; } ok=ok&&ya&&!l.mal; if(ok){ *(u32*)(o+0x24)=k; if(*(u32*)(o+0x40)==4) *(u32*)(o+0x4C)=ini+k; u32 n=ini+k+nc; ok=(otra||(n==tot&&fnvB(o,n)==hash))&&escribirB(sal,o,n); } }
    pl_suelta(o); return ok; }
struct RecW{ const u8* d; u32 n,seg[10],cant; const u8* fila(u32 k)const{ return d+seg[2]+24*k; } };
static bool recOndas(const Dato& a,RecW& w){ if(!a.p||a.n<128||*(u32*)a.p!=0x444E4257) return false; w.d=a.p; w.n=a.n; memcpy(w.seg,a.p+12,40); if(w.seg[0]+0x60>a.n) return false; w.cant=*(u32*)(a.p+w.seg[0]+4); return w.cant<4000&&(U64)w.seg[2]+24*(U64)w.cant<=a.n&&(U64)w.seg[8]+w.seg[9]<=a.n; }
static bool recBanco(RecL& l,const W* sal,u32 tot,u32 hash){       // las ondas de la zona y, atras, las que se agregan de otras salas
    u32 s=l.u(),n0=l.u(),mas=l.u(); RecF* r=recAbre(s); RecW w; if(l.mal||mas>4000||!r||!recOndas(r->d,w)||w.cant!=n0) return false; bool mismo=r->igual; u32 ini=w.seg[2],dat=ini+24*(n0+mas); dat+=(4-dat%4)%4; if(!mas) return (!mismo||fnvB(w.d,w.n)==hash)&&escribirB(sal,w.d,w.n);
    U64 cap=(U64)dat+w.seg[9]; const u8* q=l.p; for(u32 k=0;k<mas;k++){ u32 a=l.u(),j=l.u(); RecF* x=recAbre(a); RecW y; if(l.mal||!x||!recOndas(x->d,y)||j>=y.cant) return false; cap+=((const u32*)y.fila(j))[3]+4; } if(cap>0x8000000) return false; u8* o=(u8*)pl_pide(cap); if(!o) return false;
    memcpy(o,w.d,ini+24*n0); memcpy(o+dat,w.d+w.seg[8],w.seg[9]); u32 k=w.seg[9]; l.p=q; bool ok=true; for(u32 i=0;i<mas&&ok;i++){ u32 a=l.u(),j=l.u(); RecF* x=recAbre(a); RecW y; recOndas(x->d,y); if(!x->igual) mismo=false; u32 f[6]; memcpy(f,y.fila(j),24); if((U64)y.seg[8]+f[2]+f[3]>y.n){ ok=false; break; } k+=(4-k%4)%4; memcpy(o+dat+k,y.d+y.seg[8]+f[2],f[3]); f[2]=k; memcpy(o+ini+24*(n0+i),f,24); k+=f[3]; }
    if(ok){ *(u32*)(o+w.seg[0]+4)=n0+mas; u32* g=(u32*)(o+12); g[2]=ini; g[3]=24*(n0+mas); g[4]=dat; g[5]=0; if(!w.seg[6]){ g[6]=0; g[7]=w.seg[7]; } else{ g[6]=dat; g[7]=0; } g[8]=dat; g[9]=k; ok=(!mismo||(dat+k==tot&&fnvB(o,dat+k)==hash))&&escribirB(sal,o,dat+k); } pl_suelta(o); return ok; }
static int recMapa(const W* dir){                          // 0: no hacia falta, 1: armado, -1: no se pudo
    u32 n=0; char* b=leer(Ruta(dir,w_("\\receta.bin")),&n); if(!b) return 0; RecL l={(u8*)b,(u8*)b+n,false}; int r=0; if(l.u()!=0x31434552) l.mal=true; g_nrf=l.mal?0:l.u(); if(g_nrf>40) l.mal=true;
    for(u32 i=0;i<g_nrf&&!l.mal;i++){ memset(&g_rf[i],0,sizeof(RecF)); const u8* t=l.b(40); if(t) memcpy(g_rf[i].n,t,40); g_rf[i].h=l.u(); } u32 c=l.mal?0:l.u(); struct{ W s[LP]; } *S=(decltype(S))pl_pide(sizeof(W)*LP);
    { RecL q=l; (void)q; } bool falta=false; static const char* const TODOS[]={"st4\\r400.udas","st4\\r400.xsb","st4\\r400.xwb","st4\\r400f.xsb","st4\\r400f.xwb","etc\\omake01.esl"}; for(u32 i=0;i<c&&i<6;i++){ W w[60]; aW(TODOS[i],w,60); if(!hay(Ruta(dir,w_("\\"),w))) falta=true; }
    if(l.mal||c!=6) r=-1; else if(falta){ r=1; CreateDirectoryW(Ruta(dir,w_("\\st4")),0); CreateDirectoryW(Ruta(dir,w_("\\etc")),0);
        for(u32 i=0;i<c&&r>0;i++){ const u8* t=l.b(40); u32 tot=l.u(),h=l.u(),q=l.u(); if(l.mal||tot>0x4000000){ r=-1; break; } W w[60]; aW(TODOS[i],w,60); wc(S->s,Ruta(dir,w_("\\"),w)); bool ok; if(q==1) ok=recUdas(l,S->s,tot,h); else if(q==2) ok=recBanco(l,S->s,tot,h); else{ u8* o=(u8*)pl_pide(tot+16); ok=o&&recOps(l,o,tot)&&fnvB(o,tot)==h&&escribirB(S->s,o,tot); pl_suelta(o); } if(!ok) r=-1; }
        if(r<0) for(int i=0;i<6;i++){ W w[60]; aW(TODOS[i],w,60); DeleteFileW(Ruta(dir,w_("\\"),w)); } }      // a medias no se deja nada
    pl_suelta(S); libera(b); return r; }
static volatile int g_recHechos=0,g_recMal=0;
static void recetas(){                                     // todos los que falten
    W d[LP]; if(!A.hayJuego||!dirMapas(d)) return; g_recHechos=g_recMal=0; g_nrc=0; Busca* f=(Busca*)VirtualAlloc(0,sizeof(Busca)*2,0x3000,4); H h=FindFirstFileW(Ruta(d,w_("\\*")),f);
    if(h!=(H)-1){ do{ if(!(f->at&0x10)||f->nom[0]=='.'||f->nom[0]=='_') continue; int r=recMapa(Ruta(d,w_("\\"),f->nom)); if(r>0) g_recHechos++; if(r<0) g_recMal++; }while(FindNextFileW(h,f)); FindClose(h); }
    libera(f); for(int i=0;i<g_nrc;i++) libera(g_rcache[i].d.p); g_nrc=0; }
