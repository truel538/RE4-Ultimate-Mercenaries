// ---------- Debes morir ----------
// Una sola ronda: aguantar vivo hasta que el tiempo llegue a cero. El tiempo solo baja. Quien nace y cuando lo decide el mod en todos los mapas; en los
// cuatro originales se le dice que no a los pedidos del juego. El lugar sale siempre de la lista del mapa. Cada familia de enemigos trae su jefe en el
// mismo archivo, asi que alcanza con cambiarle el cuerpo al renglon mientras nace
static const struct{ int min; u8 tope,cada,juntos; } AGU[3]={{5,15,20,1},{7,10,5,2},{10,0,0,0}};      // minutos, cuantos a la vez, un jefe cada cuantos y cuantos jefes juntos; en dificil son todos
static const struct{ u8 id,cuerpo; u32 como; u16 vida; } AJEFE[]={{0x16,11,0x10000000,6500},{0x16,4,0x10000000,4500},{0x16,12,0x10000000,6500},{0x1C,10,0,2600},{0x1C,13,0x10,3000},{0x1D,2,0x80,3000},{0x20,22,0x80,4000}};
static struct Agu{ bool listo,mapa,fin,termino,guardado,hayJ,hayN,fam; int muertes,jefes,seguidos,vaJ,minutos,flash; float q; u32 flashT,nacidos,paso; char l1[64],l2[96]; } g_e; static u8 g_jefeS[256];
static bool aguGano(){ return g_e.fin; } static bool aguTermino(){ return g_e.termino; }
static void aguanteCero(){ g_porN=0; g_porVa=false; memset(&g_e,0,sizeof g_e); memset(g_jefeS,0,sizeof g_jefeS); logx("game: You Must Die, difficulty ",(u32)g_eDif); }
static int ranura(const u8* e){ const u8* b=*(u8**)(0xBFCB08+g_delta); u32 p=*(u32*)(0xBFCB10+g_delta); if(!b||!p||e<b) return -1; u32 i=(u32)(e-b)/p; return i<256?(int)i:-1; }
static bool familia(u8 id){ return id==0x16||id==0x1C||id==0x1D||id==0x20; }
static const char* jefeNombre(const u8* r){ switch(r[1]){ case 0x16: return r[2]==4?X("El de la motosierra","Chainsaw man"):X("Una hermana Bella","A Bella sister"); case 0x1C: return X("Un Garrador","A Garrador"); case 0x1D: return X("J.J. con la ametralladora","J.J. with the gatling gun"); case 0x20: return X("Súper Salvador","Super Salvador"); case 0x2B: return "El Gigante"; case 0x2C: return "Verdugo"; case 0x35: return "Méndez"; case 0x36: return r[2]==2?X("La doncella de hierro","Iron Maiden"):X("Un regenerador","A Regenerador"); case 0x39: return "Krauser"; case 0x32: return "U-3"; } return X("Un jefe","A boss"); }
static void aguTexto(const char* a,const char* b,int ms){ join(g_e.l1,a,""); join(g_e.l2,b,""); g_e.flash=ms; g_e.flashT=GetTickCount(); }
u32 a_crea; static bool g_mio=false; static u32 g_pideT=0;      // cuando nacio el ultimo que pidio el juego
// con un maximo elegido en el launcher, el mapa no pasa de ahi: a los que pide de mas se les dice que no hay lugar. Los jefes entran siempre
static int vivosAhora(); static bool filaJefe(const u8* r);
static bool sobra(const u8* r){ if(g_mio||g_mapa||!r||!(*(u32*)(*(u8**)a_pG+0x54)&0x40000000)||r[1]<0x10||r[1]>0x20||r[1]==0x18) return false; int t=topeMapa(); return t&&(comp()&&filaJefe(r)||(vivosAhora()>=t&&!filaJefe(r))); }
extern "C" u32 __fastcall hk_crea(u32* h,void*,int i,int a,int b,int c,int d){      // en este modo, los que pide el mapa no nacen: el juego lo toma como que no habia lugar
    if(!g_mio&&(aguante()||(i>=0&&i<255&&sobra(renglon((u32)i))))){ h[0]=0; *(u16*)(h+1)=(u16)i; ((u8*)h)[7]=0; return 0; } u32 r=((u32(__thiscall*)(void*,int,int,int,int,int))a_crea)(h,i,a,b,c,d); if(!g_mio&&(u8)r==1) g_pideT=GetTickCount(); return r; }
u32 a_crea2;                                            // el castillo los pide por otro lado, con el renglon en la mano
extern "C" u8* __cdecl hk_crea2(const u8* r){ const u8* L=*(u8**)a_pG+0x5410; if(r>=L&&r<L+255*32&&(aguante()||sobra(r))) return *(u8**)(0xC53820+g_delta); if(!g_mio) g_pideT=GetTickCount(); u8* e=((u8*(__cdecl*)(const u8*))a_crea2)(r); if(!g_mio&&e){ int s=ranura(e); if(s>=0) g_jefeS[s]=0; } return e; }
static bool mia(const u8* r){ return r[1]&&(g_mapa||*(const u16*)(r+24)==*(u16*)(*(u8**)a_pG+0x4FAC)); }
// cuantos de un jefe grande a la vez. En dificil de Debes morir son los unicos enemigos, asi que los que el juego junta en la historia pueden ser mas
static int juntos(const Grande* g){ return aguante()&&g_eDif==2?g->id==0x36?3:g->id==0x2B?2:g->juntos:g->juntos; }
static bool nace(bool jefe,const float* yo){
    static const float R[4]={8000.f,6000.f,4500.f,3000.f}; if(!hayLugar()) return false; const u32 NF=filas(); u32 ini=azar(NF),pr=0;
    for(int v=0;v<4;v++) for(u32 k=0;k<2*NF;k++){
        u32 i=(ini+k)%NF; if(i>=ENEMIGOS&&!jefe) continue; u8* r=renglon(i); if(!mia(r)) continue; const Grande* g=grande(r[1]); if(!g&&!familia(r[1])) continue; bool j=filaJefe(r); if(g&&j!=jefe) continue;
        const short* e=(const short*)(r+12); float x=e[0]*10.f-yo[0],z=e[2]*10.f-yo[2],d=x*x+z*z,h=e[1]*10.f-yo[1]; if(h<0) h=-h; if((d<R[v]*R[v]&&(h<2500.f||d<3000.f*3000.f))||(k<NF&&d>40000.f*40000.f)) continue;
        if(g&&((g->juntos<20&&vivosGrandes(g->id)>=(u32)juntos(g))||pegado(g,e[0]*10.f,e[2]*10.f))) continue; if(!libre(i)) continue; if(++pr>12) return false;
        u8 antes[32]; memcpy(antes,r,32);
        bool solas=jefe&&aguante()&&g_eDif==2&&r[1]==0x16;      // en dificil, en el pueblo son siempre las hermanas
        if(!g&&(j!=jefe||(solas&&r[2]==4))){
            if(jefe){ int n=sizeof(AJEFE)/sizeof(AJEFE[0]); for(int q=0;q<n;q++){ auto& J=AJEFE[(g_e.vaJ+q)%n]; if(J.id!=r[1]||(solas&&J.cuerpo==4)) continue; r[2]=J.cuerpo; r[3]=0; *(u32*)(r+4)=J.como; *(u16*)(r+8)=J.vida; g_e.vaJ=(g_e.vaJ+q+1)%n; break; } }
            else{ bool ok=false; for(u32 q=0,s=azar(ENEMIGOS);q<ENEMIGOS&&!ok;q++){ const u8* o=renglon((s+q)%ENEMIGOS); if(o[1]==r[1]&&mia(o)&&!filaJefe(o)&&*(const u16*)(o+8)<=2500){ memcpy(r+2,o+2,10); ok=true; } } if(!ok){ r[2]=r[1]==0x16?3:r[1]==0x1C?7:15; r[3]=0; *(u32*)(r+4)=0x20; *(u16*)(r+8)=r[1]==0x16?1800:800; } } }
        u32 w[8]; memset(w,0,sizeof w); g_mio=true; bool si=(u8)((u32(__thiscall*)(void*,int,int,int,int,int))(0x40D12A+g_delta))(w,(int)i,-1,1,0,1)==1&&w[0]&&(*(u32*)(w[0]+4)&0x201)==1; g_mio=false;
        if(si&&jefe&&aguante()&&g_eDif<2) aguTexto(X("¡VIENE UN JEFE!","BOSS INCOMING!"),jefeNombre(r),2600); memcpy(r+1,antes+1,31);      // el primer byte lo maneja el juego
        if(!si) continue; ((void(__thiscall*)(void*,const void*,u32))(0x40CFD6+g_delta))(w,yo,0xF); int s=ranura((const u8*)w[0]); if(s>=0) g_jefeS[s]=jefe?1:2;      // 2: comun, aunque salga del lugar de un jefe
        if(++g_e.nacidos%25==1) logx("survival: enemies so far ",g_e.nacidos); if(jefe) logx("survival: a boss appeared, type ",(u32)antes[1]); return true; }
    return false; }
// En dificil son solo jefes. El pueblo y el castillo traen enemigos comunes ya puestos al entrar (5 y 8), que ademas ocupaban el lugar de los jefes: se sacan
static void soloJefes(){
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta),c=0; if(!base||!paso) return; if(n>256) n=256;
    for(u32 i=0;i<n;i++){ u8* e=base+i*paso; if((*(u32*)(e+4)&0x201)!=1){ g_jefeS[i]=0; continue; } u8 id=e[0x100]; if(id<0x10||id>0x20||id==0x18||g_jefeS[i]==1||*(short*)(e+0x324)<=0) continue; sacar(e,g_vig[i],"survival: regular enemy removed "); c++; }
    if(c) logx("survival: regular enemies that came with the map ",c); }
static void aguantePaso(){                               // corre con el mapa
    if(g_eDif==2&&(*(u8**)a_pG)[0x20]==3&&*(u8**)(0xC537D4+g_delta)&&!g_e.termino&&(!g_e.mapa||g_e.hayJ)) soloJefes();
    const u8* yo=*(u8**)(0xC537D4+g_delta); u8* G=*(u8**)a_pG; if(!yo||G[0x20]!=3||!g_e.listo||g_e.termino) return; porCerro();
    if(!g_e.mapa){ g_e.mapa=true; if(!g_mapa){ ENEMIGOS=255; g_pisoMin=1e9f; memset(g_vig,0,sizeof g_vig); memset(g_gran,0,sizeof g_gran); }
        for(u32 i=0;i<filas();i++){ const u8* r=renglon(i); if(!mia(r)) continue; if(!g_mapa){ float y=((const short*)(r+12))[1]*10.f; if(y<g_pisoMin) g_pisoMin=y; } const Grande* g=grande(r[1]); if(familia(r[1])) g_e.fam=g_e.hayJ=g_e.hayN=true; else if(g){ if(g->clase>=5) g_e.hayJ=true; else g_e.hayN=true; } }
        logs(g_e.hayJ?g_e.hayN?"survival: this map has regular enemies and bosses":"survival: this map has bosses only":"survival: this map has regular enemies only"); }
    if(++g_e.paso%24) return; const float* p=(const float*)(yo+0x94); vigilar(p); g_muertos=cuerpos();
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta); int vivos=0,jef=0,hay=0; if(!base||!paso) return; if(n>256) n=256;
    for(u32 i=0;i<n;i++){ const u8* e=base+i*paso; if((*(u32*)(e+4)&0x201)!=1){ g_jefeS[i]=0; continue; } u8 id=e[0x100]; const Grande* g=grandeDe(e); if(!g&&!(id>=0x10&&id<=0x20&&id!=0x18)) continue; hay++; if(*(const short*)(e+0x324)<=0) continue; vivos++; if(g_jefeS[i]==1||(g&&g->clase>=5)) jef++; }
    const auto& D=AGU[g_eDif]; int seg=D.min*60-(int)(g_e.q/30.f); bool todos=g_eDif==2||!g_e.hayN; int tope=g_eDif==2?seg<480?6+seg/60:14:todos?2+(seg>=D.min*20)+(seg>=D.min*40):topeMapa()?topeMapa():D.tope;      // en dificil empiezan 6 a la vez y se suma uno por minuto, hasta 14
    if(vivos>=tope||hay>=tope+10) return; bool jefe=todos||(g_e.seguidos>=D.cada&&jef<D.juntos); if(!g_e.hayJ) jefe=false;
    if(nace(jefe,p)){ if(jefe) g_e.seguidos=0; else g_e.seguidos++; } else if(jefe&&g_eDif<2&&g_e.hayN) nace(false,p); }      // en dificil, solo jefes
static void aguMuerte(const u8* e,u32 clase){ if(!aguante()||g_e.termino) return; g_e.muertes++; int i=ranura(e); if(clase==2||clase==5||clase==8||(i>=0&&g_jefeS[i]==1)){ g_e.jefes++; if(i>=0) g_jefeS[i]=0; } }
static bool abreNo(){ return g_e.termino||g_e.fin; }
// ---------- lo que llega cada minuto ----------
static void suministro(){
    static const u8 M[]={PI,ES,TM,RI,MA}; static const u8 N[][2]={{4,30},{0x18,12},{7,10},{0x20,60},{0,8}}; int dio=0,quiso=0; u32 b=azar(5); char t[96]; t[0]=0;
    for(int i=0;i<5&&dio<2;i++) if(u32 a=armaDe(M[(b+i)%5])) for(auto& n:N) if(n[0]==usa(a)){ quiso++; if(alMaletin(n[0],n[1])) join(t+slen(t),dio++?X(" y "," and "):X("+Balas de ","+"),claseNombre(a)); }
    if(dio&&ingles()) join(t+slen(t)," ammo",""); bool sp=g_e.minutos%2==0; quiso++; bool ex=alMaletin(sp?5:1,1); if(!ex){ sp=!sp; ex=alMaletin(sp?5:1,1); }      // si no entra uno, prueba con el otro
    if(ex) join(t+slen(t),dio?"\n":"",sp?X("+Spray","+First aid spray"):X("+Granada","+Grenade")); if(!t[0]) join(t,X("No hay lugar en el maletín","No room in the case"),""); aguTexto(X("SUMINISTROS","SUPPLIES"),t,3200);
    logx("survival: supplies for minute ",(u32)g_e.minutos); logx("  items that fit ",(u32)(dio+(ex?1:0))); if(dio+(ex?1:0)<quiso) logs("  something did not fit"); }
// ---------- records: van con los del Modo Desafio, dificultad 3 a 5: segundos aguantados y muertes ----------
static RD* aguRecord(bool crear){ int d=g_dDif; g_dDif=3+g_eDif; RD* r=rdDe(crear); g_dDif=d; return r; }
static bool aguGuarda(){
    if(g_e.guardado) return false; g_e.guardado=true; if(g_pr.ya) return false; u32 s=(u32)(AGU[g_eDif].min*60-(int)(g_e.q/30.f)); if(!s) return false; RD* r=aguRecord(true); if(!r||s<r->n||(s==r->n&&(u32)g_e.muertes<=r->s)) return false; r->n=s; r->s=(u32)g_e.muertes; return escribeRD(); }
static void reloj2(char* o,u32 s){ cat(o,s/60); join(o+slen(o),":",s%60<10?"0":""); cat(o,s%60); }
static void aguDibujar(int seg){
    memset(g_tga,0,sizeof g_tga); g_tga[2]=2; g_tga[12]=PW&255; g_tga[13]=PW>>8; g_tga[14]=PH&255; g_tga[15]=PH>>8; g_tga[16]=32; g_tga[17]=0x28; if(!letras()) return; char t[96];
    if(g_e.flash){ int y=parrafo(ancho(2,g_e.l1,cola(g_e.l1))>PW-8?0:2,2,g_e.l1,g_e.l1[0]=='S'?VERDE:0xFF5A46); premios(y-6,g_e.l2); return; }
    const char* a=g_eDif==0?X("DEBES MORIR  ·  FÁCIL","YOU MUST DIE  ·  EASY"):g_eDif==1?X("DEBES MORIR  ·  NORMAL","YOU MUST DIE  ·  NORMAL"):X("DEBES MORIR  ·  DIFÍCIL","YOU MUST DIE  ·  HARD"); escribe(1,4,1,a,cola(a),0xFFB046); join(t,X("Muertes ","Kills "),""); cat(t,(u32)g_e.muertes); join(t+slen(t),X("  ·  Jefes ","  ·  Bosses "),""); cat(t,(u32)g_e.jefes); escribe(0,4,30,t,cola(t),0xFFFFFF);
    int T=AGU[g_eDif].min*60; caja(4,84,PW-8,100,0x000000,200); caja(6,86,6+(PW-16)*seg/T,98,0xFFB046,255); for(int m=1;m<AGU[g_eDif].min;m++){ int x=6+(PW-16)*m/AGU[g_eDif].min; caja(x,84,x+2,100,0x000000,255); } }      // una rayita por minuto
static void aguPanel(){
    int b=panelBase(); if(b<0) return; void* m=(void*)(0xC55F08+g_delta); u8* u=((UnitPtrH)a_unitPtr)(m,cartelDe(BASES[b].pl),0x21); if(!u||u[3]!=cartelDe(BASES[b].pl)) return; int seg=AGU[g_eDif].min*60-(int)(g_e.q/30.f); if(seg<0) seg=0;
    u32 h=0x9E3779B9u; h=(h^(u32)g_e.muertes)*16777619u; h=(h^(u32)g_e.jefes)*16777619u; h=(h^(u32)(seg/2))*16777619u; h=(h^(u32)g_eDif)*16777619u; if(g_e.flash) h=fnv((const u8*)g_e.l1,slen(g_e.l1))*31u^fnv((const u8*)g_e.l2,slen(g_e.l2)); if(!h) h=1;
    if(h!=g_visto||g_pic[b].shown!=-3){ aguDibujar(seg); ((void(__cdecl*)())(0x403C0B+g_delta))(); bool ok=paint(g_pic[b].tex,g_tga,sizeof g_tga); ((void(__cdecl*)())(0x407068+g_delta))(); static bool dije=false; if(!dije){ dije=true; logs(ok?"survival: panel on screen":"survival: could not draw the panel"); } g_visto=h; g_pic[b].shown=-3; }
    *u|=8; *(float*)(u+0x94)=-513.f; *(float*)(u+0x98)=208.f; *(float*)(u+0xDC)=190.f; *(float*)(u+0xE0)=47.5f; u[0xEC]=u[0xED]=u[0xEE]=u[0xEF]=0xFF; }
static void aguanteReloj(){                              // cada cuadro, con el tiempo y los puntos
    u8* G=*(u8**)a_pG; float& queda=*(float*)(0xC4D818+g_delta); if(G[0x20]!=3) return; if(*(short*)(G+0x4FB4)<=0){ if(g_e.listo&&!g_e.termino&&!g_e.guardado){ logx("survival: died, seconds left ",(u32)(g_e.q/30.f)); aguGuarda(); } return; } if(g_e.termino) return;
    const auto& D=AGU[g_eDif]; u32 t=GetTickCount();
    if(queda<=0){ if(!g_e.listo) return; g_e.q=0; g_e.termino=g_e.fin=true; bool r=aguGuarda(); logs(r?"survival: won, new record":"survival: won"); return; }
    if(!g_e.listo){ g_e.listo=true; g_e.q=queda=(float)(D.min*60*30); char a[64],s[96]; char* w=a; for(const char* q=pjNombre();*q&&w<a+40;q++) *w++=(u8)*q>='a'&&(u8)*q<='z'?(char)(*q-32):*q; *w=0; join(a+slen(a),X(", DEBES MORIR",", YOU MUST DIE"),""); join(s,X("Aguanta ","Survive "),""); cat(s,(u32)D.min); join(s+slen(s),X(" minutos"," minutes"),""); if(RD* r=aguRecord(false)){ join(s+slen(s),X("  ·  Récord: ","  ·  Best: "),""); reloj2(s,r->n); } aguTexto(a,s,5000); }
    if(queda>g_e.q) queda=g_e.q; g_e.q=queda; *(u16*)(G+0x4F82)=0;      // el tiempo solo baja
    if(g_e.flash&&t-g_e.flashT>(u32)g_e.flash) g_e.flash=0; int m=(D.min*60-(int)(queda/30.f))/60; if(m>g_e.minutos&&m<D.min&&!*(u32*)(0xC77484+g_delta)){ g_e.minutos=m; suministro(); }
    aguPanel(); }
