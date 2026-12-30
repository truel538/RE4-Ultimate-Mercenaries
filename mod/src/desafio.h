// ---------- modo desafio ----------
// Un reto por vez, escrito en pantalla con su cuenta. Al cumplirlo da tiempo y un premio; cumplidos todos, mision completada. Cual toca se sortea, de
// faciles a dificiles, y nunca sale uno que no se pueda hacer: ni de un arma que todavia no dio, ni de algo que no queda en el mapa.
// El cartel usa la imagen del nombre de otro personaje: el juego carga las cinco y muestra una sola
enum { PI=1,ES=2,RI=4,TM=8,MA=16,CU=32,GR=64,PA=128 };                      // con que se mata
enum { MATAR,RAPIDO,GOLPE,RACHA,OBJETO,QUIETO,CAJAS,RELOJES,CABEZA,MEDALLA,JUNTOS,INTACTO,VARIAS,DEBIL,CABEZAS,JEFE };
struct Reto{ u8 que,n,con,seg,fam; const char* t; };                        // que se cuenta, cuanto, con que arma, en cuantos segundos, y familia: no salen dos seguidos de la misma
static const Reto RETOS[]={
    {MATAR,8,0,0,1,"Mata 8 enemigos"},{MATAR,5,PI,0,2,"Mata 5 con la pistola"},{MATAR,3,CU,0,3,"Mata 3 con el cuchillo"},{GOLPE,3,0,0,4,"Da 3 patadas"},
    {RACHA,5,0,0,5,"Haz una racha de 5"},{OBJETO,3,0,0,6,"Recoge 3 objetos del piso"},{RAPIDO,2,0,10,7,"Mata 2 en menos de 10 segundos"},{QUIETO,20,0,0,8,"Aguanta 20 segundos sin que te golpeen"},
    {MATAR,4,ES,0,9,"Mata 4 con la escopeta"},{MATAR,1,GR,0,10,"Mata 1 con una granada"},{CAJAS,3,0,0,11,"Rompe 3 cajas o barriles"},{RELOJES,1,0,0,12,"Recoge un reloj de tiempo"},
    {CABEZA,2,0,0,13,"Revienta 2 cabezas a tiros"},{MEDALLA,1,0,0,14,"Rompe un medallón azul"},
    {MATAR,15,0,0,1,"Mata 15 enemigos"},{RACHA,10,0,0,5,"Haz una racha de 10"},{MATAR,5,CU,0,3,"Mata 5 con el cuchillo"},{MATAR,3,PA,0,4,"Mata 3 a patadas"},
    {MATAR,8,ES,0,9,"Mata 8 con la escopeta"},{MATAR,5,RI,0,15,"Mata 5 con el rifle"},{MATAR,10,TM,0,16,"Mata 10 con la TMP"},{QUIETO,45,0,0,8,"Aguanta 45 segundos sin que te golpeen"},
    {RAPIDO,5,0,20,7,"Mata 5 en 20 segundos"},{JUNTOS,2,GR,0,10,"Mata 2 con la misma granada"},{CABEZA,5,0,0,13,"Revienta 5 cabezas a tiros"},{INTACTO,6,0,0,8,"Mata 6 seguidos sin que te golpeen"},
    {VARIAS,3,0,0,17,"Mata con 3 armas distintas"},{DEBIL,3,0,0,18,"Mata 3 estando con poca vida"},
    {MATAR,25,0,0,1,"Mata 25 enemigos"},{RACHA,20,0,0,5,"Haz una racha de 20"},{INTACTO,10,0,0,8,"Mata 10 seguidos sin que te golpeen"},{MATAR,8,CU,0,3,"Mata 8 con el cuchillo"},
    {JUNTOS,3,GR,0,10,"Mata 3 con la misma granada"},{MATAR,5,MA,0,19,"Mata 5 con la magnum"},{RAPIDO,10,0,30,7,"Mata 10 en 30 segundos"},{QUIETO,90,0,0,8,"Aguanta 90 segundos sin que te golpeen"},
    {MATAR,5,PA,0,4,"Mata 5 a patadas"},{JUNTOS,3,ES,0,9,"Mata 3 de un solo tiro de escopeta"},{CABEZAS,3,0,0,13,"Mata 3 seguidos reventándoles la cabeza"},{VARIAS,5,0,0,17,"Mata con 5 armas distintas"},
    {JEFE,1,0,0,20,"RETO FINAL: mata a un jefe"},{JEFE,2,0,0,20,"RETO FINAL: mata a 2 jefes"},{MATAR,30,0,0,20,"RETO FINAL: mata 30 enemigos"} };
static const char* const RETOS_EN[]={"Kill 8 enemies","Kill 5 with the handgun","Kill 3 with the knife","Land 3 kicks","Get a combo of 5","Pick up 3 items","Kill 2 within 10 seconds","Go 20 seconds without being hit","Kill 4 with the shotgun","Kill 1 with a grenade","Break 3 crates or barrels","Grab a time bonus","Shoot 2 heads off","Break a blue medallion","Kill 15 enemies","Get a combo of 10","Kill 5 with the knife","Kill 3 with kicks","Kill 8 with the shotgun","Kill 5 with the rifle","Kill 10 with the TMP","Go 45 seconds without being hit","Kill 5 in 20 seconds","Kill 2 with a single grenade","Shoot 5 heads off","Kill 6 in a row without being hit","Kill with 3 different weapons","Kill 3 while low on health","Kill 25 enemies","Get a combo of 20","Kill 10 in a row without being hit","Kill 8 with the knife","Kill 3 with a single grenade","Kill 5 with the magnum","Kill 10 in 30 seconds","Go 90 seconds without being hit","Kill 5 with kicks","Kill 3 with one shotgun blast","Kill 3 in a row with headshots","Kill with 5 different weapons","FINAL: kill a boss","FINAL: kill 2 bosses","FINAL: kill 30 enemies"};
static const char* retoTexto(int k){ return ingles()?RETOS_EN[k]:RETOS[k].t; }
enum { DESDE1=14,DESDE2=28,DESDE3=40,NRETOS=sizeof(RETOS)/sizeof(RETOS[0]) };
// por dificultad: cuantos de cada nivel, cada cuantos da un arma, segundos que da cada nivel, vida de los enemigos y sprays del principio
static const struct{ u8 niv[3],arma,seg[3],vida,sprays; u8 armas[6]; } DES[3]={
    {{5,4,0},2,{40,60,75},80,3,{44,48,46,41,0,0}},{{7,7,5},3,{30,45,60},100,2,{44,48,46,37,41,53}},{{10,10,9},5,{20,35,50},130,1,{44,48,46,41,53,0}} };
static struct Des{ int van,act,ant,val,base,flash; u32 marca,ms,msReto,semilla,usados[2],armas,t,flashT,muereT[32]; u8 muereC[32]; int muertes,vistas,cabezas,cabVista,golpes,golVista,relojes,relVista,hp,objetos; u32 cabT,golpeT,ultMuerte,desde; bool fin,termino,guardado,inicio,listo; char l1[64],l2[96]; } g_d;
static int g_dDif=1; static bool g_pideJefe=false; static u8 g_rotos[64];
static bool desafio(){ return g_modo==2&&(*(u32*)(*(u8**)a_pG+0x54)&0x40000000); }
static int desTotal(){ const u8* n=DES[g_dDif].niv; return n[0]+n[1]+n[2]+1; }
static u32 azar(u32 n){ u32& s=g_d.semilla; s^=GetTickCount(); s=s*1664525u+1013904223u; return n?(s>>11)%n:0; }
static const u8 CLASE_IDS[][2]={{35,PI},{33,PI},{37,PI},{39,PI},{3,PI},{44,ES},{148,ES},{45,ES},{71,ES},{46,RI},{47,RI},{48,TM},{62,TM},{52,TM},{41,MA},{42,MA},{55,MA}};
static u32 conQue(u32 t){                                // el codigo que el juego le anota al que muere -> con que fue
    if(t==0x10) return CU; if(t==0x14||t==0x24||t==0x25) return PA; if(t==0x13||t==0x15||t==0x16||t==0x18) return GR;
    if(t) for(auto& c:CLASE_IDS) if(t==(((u32(__cdecl*)(u32))(0x401CC1+g_delta))(c[0])&0xFF)) return c[1]; return 0; }
static bool tiene(u32 con){ if(con==CU||con==PA||con==GR||!con) return true; for(auto& c:CLASE_IDS) if((c[1]&con)&&((Item1)a_itemFind)(bolsa(),c[0])) return true; return false; }
static u32 armaDe(u32 con){ for(auto& c:CLASE_IDS) if((c[1]&con)&&((Item1)a_itemFind)(bolsa(),c[0])) return c[0]; return 0; }
// ---------- que hay en el mapa ----------
static bool esCaja(u32 m){ return m==1||m==2||m==0x11||m==0x1E||m==0x1F||m==0x2E||m==0x2F; }
static int mapaTiene(int que){                           // cajas enteras, medallones enteros o relojes sin agarrar
    int n=0; if(que==RELOJES){ for(u32 i=0;i<64;i++){ const u8* b=((u8*(__cdecl*)(u32))(0x401D84+g_delta))(0x80|i); if(b&&b[0x35]==3&&(b[0x34]&1)&&*(const u16*)(b+0x78)==0x73) n++; } return n; }
    const u8* T=(const u8*)(0xC55110+g_delta); for(int i=0;i<64;i++){ const u32* t=(const u32*)(T+12*i); if(t[0]!=1||!t[1]||!t[2]) continue; u32 m=*(const u16*)t[1]; if(que==MEDALLA?m!=0x1A:!esCaja(m)) continue;
        const u8* e=(const u8*)t[2]; if((*(const u32*)(e+4)&0x201)==1&&*(const short*)(e+0x324)>0) n++; } return n; }
static int rotos(int que){                               // las que estaban enteras y ya no
    int n=0; const u8* T=(const u8*)(0xC55110+g_delta); for(int i=0;i<64;i++){ const u32* t=(const u32*)(T+12*i); bool es=t[0]==1&&t[1]&&t[2]; u32 m=es?*(const u16*)t[1]:0; bool va=es&&(que==MEDALLA?m==0x1A:esCaja(m)),vive=false;
        if(va){ const u8* e=(const u8*)t[2]; vive=(*(const u32*)(e+4)&0x201)==1&&*(const short*)(e+0x324)>0; } if(vive) g_rotos[i]=1; else if(g_rotos[i]==1){ g_rotos[i]=2; n++; } } return n; }
static bool filaJefe(const u8* r){ const Grande* g=grande(r[1]); if(g) return g->clase>=5; return (r[1]==0x16&&(r[7]&0x10))||(r[1]==0x1C&&(r[2]==0xA||r[2]==0xD))||(r[1]==0x1D&&r[2]==2)||(r[1]==0x20&&r[2]==22); }
static bool hayJefe(){ if(!g_mapa) return true; for(u32 i=0;i<filas();i++) if(filaJefe(renglon(i))) return true; return false; }
static int objetosMios(){ static const u8 O[]={4,0x18,7,0x20,0x46,0,0x1A,0x6A,0x72,0x11,1,2,14,5,6,0x19}; int n=0; for(u8 i:O) n+=cuantos(i); return n; }
// ---------- sorteo ----------
// reventar cabezas y dar patadas solo se puede con los que tienen forma de persona. Un mapa puede traer nada mas que colmillos, novistadores, armaduras o plagas
bool hayGente(){ if(!g_mapa) return true; for(u32 i=0;i<ENEMIGOS;i++){ const u8* r=renglon(i); if(r[1]>=0x10&&r[1]<=0x20&&r[1]!=0x18&&!filaJefe(r)) return true; } return false; }
static bool sirve(int k,int nivel){
    const Reto& r=RETOS[k]; if(!tiene(r.con)) return false; if((r.que==CABEZA||r.que==CABEZAS||r.que==GOLPE||r.con==PA)&&!hayGente()) return false;
    if(r.que==CAJAS||r.que==MEDALLA||r.que==RELOJES) return (r.que!=MEDALLA||g_mapa)&&mapaTiene(r.que)>=r.n;
    if(r.que==VARIAS){ int n=2; for(u32 c=PI;c<=MA;c<<=1) if(tiene(c)) n++; return n>=r.n; } return true; }
static void desTexto(const char* a,const char* b,int ms){ join(g_d.l1,a,""); join(g_d.l2,b,""); g_d.flash=ms; g_d.flashT=GetTickCount(); }
static void sortear(){
    const u8* nv=DES[g_dDif].niv; int v=g_d.van,nivel=v<nv[0]?0:v<nv[0]+nv[1]?1:v<nv[0]+nv[1]+nv[2]?2:3; static const int D[5]={0,DESDE1,DESDE2,DESDE3,NRETOS}; int k=-1;
    if(nivel==3){ k=hayJefe()?(g_dDif==2?DESDE3+1:DESDE3):DESDE3+2; g_pideJefe=k<DESDE3+2; }
    else for(int vuelta=0;vuelta<4&&k<0;vuelta++){        // primero sin repetir ni parecerse al anterior; si no queda ninguno, se afloja
        int c[16],n=0; for(int i=D[nivel];i<D[nivel+1];i++){ bool ya=(g_d.usados[i>>5]>>(i&31))&1; if((ya&&vuelta<2)||i==g_d.ant||(g_d.ant>=0&&RETOS[i].fam==RETOS[g_d.ant].fam&&(vuelta==0||vuelta==2))||!sirve(i,nivel)) continue; c[n++]=i; }
        if(n) k=c[azar(n)]; }
    if(k<0) k=D[nivel];                                   // matar siempre se puede
    if(nivel<3) g_d.usados[k>>5]|=1u<<(k&31); const Reto& r=RETOS[k];
    g_d.act=g_d.ant=k; g_d.val=0; g_d.marca=0; g_d.msReto=0; g_d.vistas=g_d.muertes; g_d.cabVista=g_d.cabezas; g_d.golVista=g_d.golpes; g_d.relVista=g_d.relojes; g_d.base=r.que==RACHA?*(int*)(0xC6D850+g_delta):0; g_d.objetos=objetosMios(); g_d.desde=GetTickCount();
    memset(g_rotos,0,sizeof g_rotos); rotos(r.que);
    if(r.con==GR){ int q=cuantos(1); if(q<2) ((PutInCase)a_putInCase)(1,3-q,3); g_d.objetos=objetosMios(); } else if(u32 a=r.con?armaDe(r.con):0){ reponer(a); g_d.objetos=objetosMios(); }
    logx("challenge: number ",(u32)k+1); logx("  completed ",(u32)v); }
// ---------- premios ----------
static const char* armaNombre(u32 w){ return w==44?X("Escopeta","Shotgun"):w==48?"TMP":w==46?"Rifle":w==41?"Magnum":w==37?"Red9":w==53?X("Lanzacohetes","Rocket launcher"):X("Arma nueva","New weapon"); }
static const char* claseNombre(u32 a){ for(auto& c:CLASE_IDS) if(c[0]==a) return c[1]==PI?X("pistola","Handgun"):c[1]==ES?X("escopeta","Shotgun"):c[1]==TM?"TMP":c[1]==RI?X("rifle","Rifle"):X("magnum","Magnum"); return X("arma","Weapon"); }
// hay que decirle el tamano del maletin que lleva: con uno mas grande lo deja afuera de lo que se ve
// Lo que no entra no se pierde: queda en la cola y, apenas el personaje puede, se abre el maletin con el objeto en la mano para hacerle lugar, igual que cuando
// se recoge algo en el juego. Es la misma llamada que usa el juego al recoger (0x40D8AF con 4)
extern u8 g_foto; static bool g_fotoVa=false;            // g_fotoVa: estan puestos los desvios de la pantalla del maletin
struct Porta{ u16 id,n; }; static Porta g_por[8]; static int g_porN=0; static u32 g_porT=0; static u16 g_porHay=0; static int g_porObj=0; static bool g_porVa=false;
static bool abreNo(); static void porOrdenar(u32 id,u32 n){
    if(!n) return; if(n>1) for(int i=g_porVa?1:0;i<g_porN;i++) if(g_por[i].id==id){ g_por[i].n=(u16)(g_por[i].n+n); return; }
    if(g_porN>=8) return; if(!g_porN) g_porT=GetTickCount(); g_por[g_porN].id=(u16)id; g_por[g_porN++].n=(u16)n; logx("challenge: does not fit, the case will open for item ",id); }
static bool alMaletin(u32 id,u32 n){
    u32 a=cuantos(id); if((((int(__cdecl*)(u32,u32,u32))a_putInCase)(id,n,*(u8*)(0xC77702+g_delta))&0xFF)!=0) return true; u32 q=cuantos(id)-a; if(q>=n) return true; if(!g_fotoVa) return false; porOrdenar(id,n-q); return true; }
static void armaLista(u32 w){ u8* it=(u8*)((Item1)a_itemFind)(bolsa(),w); if(!it) return; *(u16*)(it+6)=0; llenar(it,w); }
static bool darArma(u32 w){
    if(!((Item1)a_itemFind)(bolsa(),w)) alMaletin(w,1); armaLista(w); static const u8 N[][2]={{44,10},{48,60},{46,10},{37,20},{41,8}}; for(auto& n:N) if(n[0]==w) alMaletin(usa(w),n[1]); logx("challenge: weapon ",w); return ((Item1)a_itemFind)(bolsa(),w)||g_porN; }
// justo donde el juego mira si se apreto la tecla del maletin: ahi ya comprobo que el personaje puede abrirlo
extern "C" void __cdecl abreParaOrdenar(){
    if(!g_porN||g_porVa||g_foto||!(desafio()?!g_d.termino&&!g_d.fin:aguante()&&!abreNo())) return; u8* G=*(u8**)a_pG; if(G[0x20]!=3||*(u32*)(0xC77484+g_delta)||GetTickCount()-g_porT<700) return;
    *(u16*)(0xC7774E+g_delta)=g_por[0].id; *(u16*)(0xC77750+g_delta)=g_por[0].n; g_porHay=cuantos(g_por[0].id); g_porObj=objetosMios();
    if((((int(__cdecl*)(u32,u32))(0x40D8AF+g_delta))(4,0)&0xFF)!=0) g_porVa=true; }
static void porCerro(){                                  // ya cerro el maletin: si guardo el arma, va cargada; si no quiso el objeto, se pierde como en el juego
    if(!g_porVa||*(u32*)(0xC77484+g_delta)) return; g_porVa=false; u32 id=g_por[0].id; for(int i=1;i<g_porN;i++) g_por[i-1]=g_por[i]; g_porN--; g_porT=GetTickCount()-300;
    if(id>20&&((Item1)a_itemFind)(bolsa(),id)&&id!=0x20&&id!=0x18) armaLista(id); logx(cuantos(id)>g_porHay?"challenge: placed by hand, item ":"challenge: not kept, item ",id);
    if(id>20&&id!=0x20&&id!=0x18&&!((Item1)a_itemFind)(bolsa(),id)&&g_porN&&g_por[0].id==usa(id)){ for(int i=1;i<g_porN;i++) g_por[i-1]=g_por[i]; g_porN--; }      // sin el arma, sus balas no hacen falta
    int o=objetosMios()-g_porObj; if(o>0) g_d.objetos+=o; }      // lo que se regala no cuenta para el reto de recoger
static void premio(int seg){
    const auto& D=DES[g_dDif]; char t[96]; join(t,"+",""); cat(t,(u32)seg); join(t+slen(t),X(" segundos"," seconds"),"");
    int k=g_d.van/D.arma-1; if(g_d.van%D.arma==0&&k>=0&&k<6&&D.armas[k]&&darArma(D.armas[k])) { join(t+slen(t),"\n+",armaNombre(D.armas[k])); }
    else{ int r=g_d.van%3; u32 a=0; if(r==0){ static const u8 M[]={PI,ES,TM,RI,MA}; for(int i=0,b=(int)azar(5);i<5&&!a;i++) a=armaDe(M[(b+i)%5]); }
        if(a){ static const u8 N[][2]={{4,20},{0x18,8},{7,8},{0x20,45},{0,5}}; for(auto& n:N) if(n[0]==usa(a)&&alMaletin(n[0],n[1])){ join(t+slen(t),X("\n+Balas de ","\n+"),claseNombre(a)); if(ingles()) join(t+slen(t)," ammo",""); } }
        else if(r==1){ if(alMaletin(1,1)) join(t+slen(t),X("\n+Granada","\n+Grenade"),""); } else if(alMaletin(5,1)) join(t+slen(t),X("\n+Spray","\n+First aid spray"),""); }
    desTexto(X("¡CUMPLIDO!","DONE!"),t,2600); }
// ---------- records: mapa|personaje|dificultad|retos|segundos ----------
struct RD{ char k[120]; u32 n,s; }; enum { MAXRD=400 }; static RD* g_rd=0; static int g_nrd=0;
static const char* rdPath(){ static char p[340]; join(p,g_dir,"mercenario_records_desafio.txt"); return p; }
static void leerRD(){
    if(g_rd) return; g_rd=(RD*)VirtualAlloc(0,sizeof(RD)*MAXRD,0x3000,4); if(!g_rd) return; u32 n=0; u8* b=readAll(rdPath(),&n); if(!b) return; b[n]=0;
    for(const char* s=(const char*)b;*s&&g_nrd<MAXRD;){ const char* f=s; int barras=0; while(*f&&*f!='\n'&&barras<3){ if(*f=='|') barras++; f++; } u32 l=(u32)(f-s); if(barras==3&&l<120){ RD& r=g_rd[g_nrd]; memcpy(r.k,s,l); r.k[l-1]=0; f=num(f,&r.n); r.s=0; if(*f=='|') num(f+1,&r.s); g_nrd++; } while(*s&&*s!='\n') s++; while(*s=='\n'||*s=='\r') s++; }
    freeB(b); }
static RD* rdDe(bool crear){
    leerRD(); if(!g_rd) return 0; char k[160]; if(g_mapa) join(k,g_mapaDir,"|"); else{ join(k,"mapa ",""); cat(k,(u32)(*(u16*)(*(u8**)a_pG+0x4FAC)&0xF)); join(k+slen(k),"|",""); } join(k+slen(k),pjNombre(),"|"); cat(k,(u32)g_dDif); if(slen(k)>118) return 0;
    for(int i=0;i<g_nrd;i++) if(ieq(g_rd[i].k,k)) return g_rd+i; if(!crear||g_nrd>=MAXRD) return 0; RD& r=g_rd[g_nrd++]; join(r.k,k,""); r.n=r.s=0; return &r; }
static bool escribeRD(){
    u8* o=(u8*)VirtualAlloc(0,g_nrd*150+16,0x3000,4); if(!o) return false; u32 m=0; for(int i=0;i<g_nrd;i++){ char l[160]; join(l,g_rd[i].k,"|"); cat(l,g_rd[i].n); u32 z=slen(l); l[z]='|'; l[z+1]=0; cat(l,g_rd[i].s); for(u32 q=0;l[q];q++) o[m++]=(u8)l[q]; o[m++]='\r'; o[m++]='\n'; }
    logs(writeAll(rdPath(),o,m)?"challenge: record saved":"ERROR: could not save the challenge record"); freeB(o); return true; }
static bool guardaRD(){                                  // mas retos es mejor; con los mismos, menos tiempo
    if(g_d.guardado) return false; g_d.guardado=true; if(g_pr.ya||!g_d.van) return false; RD* r=rdDe(true); u32 s=g_d.ms/1000; if(!r||(u32)g_d.van<r->n||((u32)g_d.van==r->n&&r->s&&s>=r->s)) return false; r->n=(u32)g_d.van; r->s=s;
    return escribeRD(); }
// ---------- cartel ----------
static u8* g_let=0; static bool g_letNo=false; enum { PW=512,PH=128 }; static u8 g_tga[18+PW*PH*4]; static u8 g_borde[PW*PH];
static bool letras(){ if(g_let) return true; if(g_letNo) return false; char p[340]; join(p,g_dir,"mercenario\\mapas\\_comun\\letras.bin"); u32 n=0; g_let=readAll(p,&n); if(!g_let||n<5000||*(u32*)g_let!=0x3154454C){ g_let=0; g_letNo=true; logs("challenge: letras.bin is missing"); return false; } return true; }
static u32 letra(const char*& s){ u8 c=(u8)*s++; if(c==0xC2&&*s) return (u8)*s++; if(c==0xC3&&*s) return (u8)(*s++|0x40); return c; }
static const u8* ficha(int tam,u32 c,u32* w,u32* h,u32* b){ const u8* t=g_let+8+tam*(4+224*6); *h=t[0]; *b=t[1]; if(c<32) c=32; t+=4+6*(c-32); *w=*(const u16*)t; return g_let+*(const u32*)(t+2); }
static int ancho(int tam,const char* s,const char* e){ int x=0; u32 w,h,b; while(s<e){ ficha(tam,letra(s),&w,&h,&b); if(w) x+=(int)(w-2*b); } return x; }
static void escribe(int tam,int x,int y,const char* s,const char* e,u32 color){
    u32 w,h,b; while(s<e){ const u8* f=ficha(tam,letra(s),&w,&h,&b); if(!w) continue; const u8* o=f+w*h;
        for(u32 j=0;j<h;j++) for(u32 i=0;i<w;i++){ int X=x+(int)i-(int)b,Y=y+(int)j-(int)b; if(X<0||Y<0||X>=PW||Y>=PH) continue; u8* p=g_tga+18+4*(Y*PW+X); u32 a=f[j*w+i],q=o[j*w+i]; if(q>p[3]) p[3]=(u8)q;
            if(a) for(int k=0;k<3;k++){ u32 c=(color>>(8*k))&255; p[k]=(u8)((c*a+p[k]*(255-a))/255); } }
        x+=(int)(w-2*b); } }
static void caja(int x0,int y0,int x1,int y1,u32 color,u8 a){ for(int y=y0;y<y1;y++) for(int x=x0;x<x1;x++) if(x>=0&&y>=0&&x<PW&&y<PH){ u8* p=g_tga+18+4*(y*PW+x); for(int k=0;k<3;k++) p[k]=(u8)(color>>(8*k)); p[3]=a; } }
#include "botones.h"
static int fila(int tam,int x,int y,const char* s,u32 color,bool pinta=true){ u32 w,h,b; ficha(tam,'A',&w,&h,&b); int L=(int)(h-2*b),alto=28; return conBotones(pinta?g_tga+18:0,PW,PH,x,y,alto,(alto-L)/2,s,[&](int X_,const char* t,bool n){ const char* e=t+slen(t); if(pinta) escribe(tam,X_,y,t,e,n?0xFFB046:color); return ancho(tam,t,e); }); }
// una fila entera: si no entra, los espacios dobles pasan a ser de uno
static void filaJusta(int tam,int x,int y,const char* s,u32 color){ if(x+fila(tam,x,y,s,color,false)<=PW-6){ fila(tam,x,y,s,color); return; } char t[160]; u32 n=0; for(;*s&&n<158;s++) if(!(*s==' '&&s[1]==' ')) t[n++]=*s; t[n]=0; fila(tam,x,y,t,color); }
static void filaDer(int tam,int y,const char* s,u32 color){ fila(tam,PW-8-fila(tam,0,y,s,color,false),y,s,color); }
static int parrafo(int tam,int y,const char* s,u32 color){ // corta en renglones; devuelve donde termina
    u32 w,h,b; ficha(tam,'A',&w,&h,&b); int paso=(int)(h-2*b); while(*s){ const char *e=s,*u=0,*p=s; for(;;){ while(*p&&*p!=' ') p++; if(ancho(tam,s,p)>PW-8&&u) break; u=p; if(!*p) break; while(*p==' ') p++; } e=u; escribe(tam,4,y,s,e,color); y+=paso; s=e; while(*s==' ') s++; } return y; }
static const u32 VERDE=0x7CE07C;
static void premios(int y,const char* s){                // lo que se gana, en verde y un renglon por cosa. Lo demas, en blanco
    char t[96]; while(*s){ u32 n=0; while(*s&&*s!='\n'&&n<94) t[n++]=*s++; t[n]=0; if(*s=='\n') s++; y=parrafo(0,y,t,t[0]=='+'?VERDE:0xFFFFFF); } }
static const char* cola(const char* s){ return s+slen(s); }
static void dibujar(){
    memset(g_tga,0,sizeof g_tga); g_tga[2]=2; g_tga[12]=PW&255; g_tga[13]=PW>>8; g_tga[14]=PH&255; g_tga[15]=PH>>8; g_tga[16]=32; g_tga[17]=0x28; if(!letras()) return; char t[96];
    if(g_d.flash){ int y=parrafo(2,2,g_d.l1,g_d.l1[0]=='R'||g_d.l1[1]=='H'?0xFFFFFF:VERDE); premios(y-6,g_d.l2); return; }
    if(g_d.act<0) return; const Reto& r=RETOS[g_d.act]; const char* rt=retoTexto(g_d.act); bool ult=g_d.act>=DESDE3; join(t,X("RETO ","CHALLENGE "),""); cat(t,(u32)g_d.van+1); join(t+slen(t)," / ",""); cat(t,(u32)desTotal()); escribe(1,4,1,t,cola(t),0xFFB046);
    if(!ult){ filaDer(1,1,conControl()?X("Mantén {l}{r} cambiar (-30 s)","Hold {l}{r} skip (-30 s)"):X("Mantén [T] cambiar (-30 s)","Hold [T] skip (-30 s)"),0xB8B8B8); }
    int y=parrafo(ancho(0,rt,cola(rt))>2*(PW-20)?1:0,28,rt,0xFFFFFF); int v=g_d.val>r.n?r.n:g_d.val; t[0]=0; cat(t,(u32)v); join(t+slen(t)," / ",""); cat(t,r.n); if(r.que==QUIETO) join(t+slen(t)," s","");
    int an=ancho(1,t,cola(t)),B=PW-14-an; if(y<100) y=100; escribe(1,PW-6-an,y-1,t,cola(t),0xFFFFFF); caja(4,y+7,B,y+19,0x000000,200); caja(6,y+9,6+(B-8)*v/r.n,y+17,0xFFB046,255); }
static int panelBase(){ u8 pl=(*(u8**)a_pG)[0x4FC8]; for(int b=0;b<5;b++) if(BASES[b].pl!=pl&&g_pic[b].tex) return b; return -1; }
static u32 g_visto=0;                                    // lo que tiene dibujado la imagen; tambien la usa la carrera
static void panel(){
    int b=panelBase(); if(b<0) return; void* m=(void*)(0xC55F08+g_delta); u8* u=((UnitPtrH)a_unitPtr)(m,cartelDe(BASES[b].pl),0x21); if(!u||u[3]!=cartelDe(BASES[b].pl)) return;
    u32 h=2166136261u; h=(h^(u32)g_d.act)*16777619u; h=(h^(u32)g_d.van)*16777619u; h=(h^(u32)g_d.val)*16777619u; h=(h^(u32)(g_d.flash?1:0)^(conControl()?2u:0u))*16777619u; if(g_d.flash) h^=fnv((const u8*)g_d.l2,slen(g_d.l2)); if(!h) h=1;
    if(h!=g_visto||g_pic[b].shown!=-3){ dibujar(); ((void(__cdecl*)())(0x403C0B+g_delta))(); bool ok=paint(g_pic[b].tex,g_tga,sizeof g_tga); ((void(__cdecl*)())(0x407068+g_delta))(); static bool dije=false; if(!dije){ dije=true; logs(ok?"challenge: panel on screen":"challenge: could not draw the panel"); } g_visto=h; g_pic[b].shown=-3; }
    // debajo del tiempo y los puntos. Se ubica desde su esquina de arriba a la izquierda, a partir del medidor de vida
    *u|=8; *(float*)(u+0x94)=-513.f; *(float*)(u+0x98)=208.f; *(float*)(u+0xDC)=190.f; *(float*)(u+0xE0)=47.5f; u[0xEC]=u[0xED]=u[0xEE]=u[0xEF]=0xFF; }
// ---------- cambiar el reto: T, o los dos sticks apretados ----------
static bool teclaCambiar(){
    typedef short(__stdcall* Tec)(int); typedef void*(__stdcall* Ven)(); typedef u32(__stdcall* Pro)(void*,u32*); typedef u32(__stdcall* Pad)(u32,void*); typedef u32(__stdcall* Yo)(); static Tec tec=0; static Ven ven=0; static Pro pro=0; static Pad pad=0; static Yo quien=0; static bool ya=false;
    if(!ya){ ya=true; if(void* m=GetModuleHandleA("user32.dll")){ tec=(Tec)GetProcAddress(m,"GetAsyncKeyState"); ven=(Ven)GetProcAddress(m,"GetForegroundWindow"); pro=(Pro)GetProcAddress(m,"GetWindowThreadProcessId"); } if(void* m=GetModuleHandleA("kernel32.dll")) quien=(Yo)GetProcAddress(m,"GetCurrentProcessId");
        static const char* const X[]={"xinput1_3.dll","xinput9_1_0.dll","xinput1_4.dll"}; for(auto x:X) if(!pad) if(void* m=GetModuleHandleA(x)) pad=(Pad)GetProcAddress(m,"XInputGetState"); }
    if(tec&&ven&&pro&&quien&&(tec(0x54)&0x8000)){ u32 p=0; pro(ven(),&p); if(p==quien()) return true; }
    static u32 falta=0; u32 st[8]={0}; u32 t=GetTickCount(); if(pad&&t-falta>2000){ if(pad(0,st)) falta=t; else if((st[1]&0xC0)==0xC0) return true; } return false; }
// ---------- cada cuadro ----------
// Cuando revienta la cabeza y sale una plaga, el juego la vuelve a poner con vida: esa cabeza no cuenta. Cuenta al matar a la plaga a tiros. Se reconoce porque
// sigue vivo con la marca de "sin cabeza" (+0x4B0, 0x80) y con la plaga encima (+0x6BC, o +0x6D4 si tomo una que ya estaba)
static u8 g_plagaS[256];
static void miraPlagas(){
    const u8* b=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),p=*(u32*)(0xBFCB10+g_delta); if(!b||!p) return; if(n>256) n=256;
    for(u32 i=0;i<n;i++){ const u8* e=b+i*p; if((*(const u32*)(e+4)&0x201)!=1||e[0x100]<0x10||e[0x100]>0x20||!(*(const u32*)(e+0x4B0)&0x80)) g_plagaS[i]=0; else if(*(const short*)(e+0x324)>0&&(*(const u32*)(e+0x6BC)||*(const u32*)(e+0x6D4))) g_plagaS[i]=1; } }
static bool plagaMuerta(const u8* e){ const u8* b=*(u8**)(0xBFCB08+g_delta); u32 p=*(u32*)(0xBFCB10+g_delta); if(!b||!p||e<b) return false; u32 i=(u32)(e-b)/p; if(i>=256||!g_plagaS[i]) return false; g_plagaS[i]=0; u32 c=conQue(e[0x32E]); return c&&c!=CU&&c!=PA&&c!=GR; }
static bool nacioJefe(const u8* e); static void desMuerte(const u8* e,u32 clase){ if(!desafio()||g_d.fin) return; if(plagaMuerta(e)){ desCabeza(); static int nq=0; if(nq++<20) logs("challenge: plaga shot, counts as a head"); } int i=g_d.muertes++&31; g_d.muereT[i]=GetTickCount(); u32 c=conQue(e[0x32E]); bool jefe=clase==2||clase==5||clase==8||nacioJefe(e)||(g_mapa&&e[0x3A0]<filas()&&filaJefe(renglon(e[0x3A0]))); g_d.muereC[i]=(u8)c; static int n=0; if(n<200){ n++; logx("challenge: killed with ",e[0x32E]); }
    if(jefe&&g_d.act>=0&&RETOS[g_d.act].que==JEFE){ g_d.val++; g_pideJefe=true; } }
static void desafioCero(){ u32 s=g_d.semilla^GetTickCount(); memset(&g_d,0,sizeof g_d); g_d.semilla=s; g_d.act=g_d.ant=-1; g_pideJefe=false; memset(g_rotos,0,sizeof g_rotos); relevoCero(); g_porN=0; g_porVa=false; logs("challenge: from the start"); }
static void desafioInicio(void* self){
    logx("game: Challenge Mode, difficulty ",(u32)g_dDif); g_startAt=GetTickCount(); memset(g_seen,0,sizeof(g_seen));
    for(u32 i=0x7C;i<=0x7F;i++) ((Item1)a_itemErase)(self,i); ((Item2)a_itemGet)(self,0x7F,0); *(u8*)(0xC77702+g_delta)=*(u8*)(0xC77703+g_delta)=3;      // el maletin mas grande: las armas se van juntando
    ((PutInCase)a_putInCase)(35,1,3); u8* it=(u8*)((Item1)a_itemFind)(self,35); if(it){ *(u16*)(it+6)=0; llenar(it,35); ((Item1)a_itemArm)(self,(u32)it); } ((PutInCase)a_putInCase)(4,30,3); ((PutInCase)a_putInCase)(5,1,3); for(int i=1;i<DES[g_dDif].sprays;i++) ((PutInCase)a_putInCase)(5,1,3);
    desafioCero(); }
static void desafioPaso(){
    u8* G=*(u8**)a_pG; float& queda=*(float*)(0xC4D818+g_delta); u32 t=GetTickCount(),dt=t-g_d.t; g_d.t=t; if(dt>100) dt=100; int hp=*(short*)(G+0x4FB4),mx=*(short*)(G+0x4FB6);
    if(G[0x20]!=3) return; if(hp<=0){ if(g_d.listo) guardaRD(); return; } if(g_d.termino) return;
    if(queda<=0){ if(!g_d.listo) return; g_d.termino=true; guardaRD(); logs("challenge: time is up"); return; }
    miraPlagas(); porCerro();
    if(!g_d.listo){ g_d.listo=true; g_d.hp=hp; RD* r=rdDe(false); char s[96]; if(r&&r->n>=(u32)desTotal()){ join(s,X("Récord: ","Record: "),""); cat(s,r->s/60); join(s+slen(s)," min ",""); cat(s,r->s%60); join(s+slen(s)," s",""); } else if(r){ join(s,X("Tu récord: ","Your record: "),""); cat(s,r->n); join(s+slen(s),X(" de "," of "),""); cat(s,(u32)desTotal()); } else{ join(s,X("Cumple ","Complete "),""); cat(s,(u32)desTotal()); join(s+slen(s),X(" retos para ganar"," challenges to win"),""); }
        desTexto(g_dDif==0?X("RETOS: FÁCIL","CHALLENGES: EASY"):g_dDif==1?X("RETOS: NORMAL","CHALLENGES: NORMAL"):X("RETOS: DIFÍCIL","CHALLENGES: HARD"),s,4000); }
    bool abierto=*(u32*)(0xC77484+g_delta)!=0; if(!abierto) g_d.ms+=dt; bool pego=hp<g_d.hp; g_d.hp=hp; if(g_d.flash&&t-g_d.flashT>(u32)g_d.flash){ g_d.flash=0; }
    if(g_d.fin){ if(t-g_d.flashT>3000){ queda=0; g_d.termino=true; } panel(); return; }
    if(g_d.act<0){ if(!g_d.flash&&!abierto) sortear(); panel(); return; }
    const Reto& r=RETOS[g_d.act]; if(!abierto) g_d.msReto+=dt;
    int nuevas=g_d.muertes-g_d.vistas; if(nuevas>32) nuevas=32;
    for(int q=g_d.muertes-nuevas;q<g_d.muertes;q++){ u32 mt=g_d.muereT[q&31]; u8 c=g_d.muereC[q&31];
        if(r.que==CABEZAS){ if(t-mt<500) break; g_d.vistas=q+1; if(g_d.cabT&&g_d.cabT-mt+500<1000) g_d.val++; else if(g_d.val<r.n) g_d.val=0; continue; } g_d.vistas=q+1;
        if(r.que==MATAR){ if(!r.con||(c&r.con)) g_d.val++; } else if(r.que==INTACTO) g_d.val++; else if(r.que==DEBIL){ if(hp*3<=mx) g_d.val++; }
        else if(r.que==VARIAS){ if(c&&c!=PA&&!(g_d.marca&c)){ g_d.marca|=c; g_d.val++; } }
        else if(r.que==JUNTOS){ if(c&r.con){ u32 junto=r.con==GR?1500:250; if(g_d.val<r.n){ g_d.val=g_d.val&&mt-g_d.ultMuerte<=junto?g_d.val+1:1; g_d.ultMuerte=mt; } } } }
    if(r.que==JUNTOS&&g_d.val&&g_d.val<r.n&&t-g_d.ultMuerte>2500) g_d.val=0;
    if(r.que==RAPIDO&&g_d.val<r.n){ int n=0; for(int q=0;q<32&&q<g_d.muertes;q++){ u32 mt=g_d.muereT[(g_d.muertes-1-q)&31]; if(mt-g_d.desde<0x7FFFFFFF&&t-mt<=r.seg*1000u) n++; } g_d.val=n; }
    if(r.que==GOLPE) g_d.val=g_d.golpes-g_d.golVista; if(r.que==CABEZA) g_d.val=g_d.cabezas-g_d.cabVista; if(r.que==RELOJES) g_d.val=g_d.relojes-g_d.relVista;
    if(r.que==RACHA){ int c=*(int*)(0xC6D850+g_delta); if(c<g_d.base) g_d.base=0; g_d.val=c-g_d.base; }
    if(r.que==QUIETO){ if(pego) g_d.msReto=0; g_d.val=(int)(g_d.msReto/1000); } if(r.que==INTACTO&&pego&&g_d.val<r.n) g_d.val=0;
    if(r.que==CAJAS||r.que==MEDALLA) g_d.val+=rotos(r.que);
    if(r.que==OBJETO&&!abierto){ int o=objetosMios(); if(o>g_d.objetos) g_d.val++; g_d.objetos=o; }
    if(r.que==JEFE&&!g_pideJefe&&g_d.msReto>60000){ g_d.msReto=0; g_pideJefe=true; }
    if(g_d.val>=r.n&&!abierto){
        int nv=g_d.act<DESDE1?0:g_d.act<DESDE2?1:2,seg=DES[g_dDif].seg[nv]; g_d.van++; sonido(0x40); logx("challenge: done, total ",(u32)g_d.van);
        if(g_d.van>=desTotal()){ g_d.fin=true; bool rec=guardaRD(); logs("challenge: all completed"); g_d.act=-1; desTexto(X("¡GANASTE!","YOU WIN!"),rec?X("Todos los retos cumplidos. ¡Récord nuevo!","All challenges complete. New record!"):X("Todos los retos cumplidos","All challenges complete"),9000); }
        else{ darTiempo((u32)seg); premio(seg); g_d.act=-1; } panel(); return; }
    static u32 apr=0; static bool usado=false; if(!abierto&&g_d.act<DESDE3&&teclaCambiar()){ if(!apr) apr=t; if(!usado&&t-apr>=600){ usado=true; if(queda>31*30){ queda-=30*30; sonido(4); logs("challenge: switching to another one"); sortear(); } else sonido(5); } } else{ apr=0; usado=false; }
    panel(); }
