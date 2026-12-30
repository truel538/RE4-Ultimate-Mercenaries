// ---------- enemigos sin fin en los cuatro mapas originales ----------
// El juego los saca de una lista y cada uno sale una sola vez: alcanza para una partida comun, pero no para la carrera ni el desafio. Mientras los siga
// mandando no se toca nada; cuando deja de mandar, el mod los hace nacer como en Debes morir
static struct Rel{ bool mapa,solo; u32 paso,nacidos,jefeT,jefeQ; int muertes,jefes; float dura; } g_rel; static void compDura(){ const u8* G=*(u8**)a_pG; if((comp()||carrera())&&G[0x20]==3&&*(float*)(0xC4D818+g_delta)>0) g_rel.dura+=*(const float*)(G+0x70); }      // lo que duro la partida, sin las pausas
static void compMuerte(){ if(comp()) g_rel.muertes++; }
static void relevoCero(){ memset(&g_rel,0,sizeof g_rel); memset(g_jefeS,0,sizeof g_jefeS); g_pideT=GetTickCount(); }
static int vivosAhora(){ u8* b=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),p=*(u32*)(0xBFCB10+g_delta); int v=0; if(!b||!p) return 0; if(n>256) n=256; for(u32 i=0;i<n;i++){ const u8* e=b+i*p; if((*(u32*)(e+4)&0x201)!=1) continue; u8 id=e[0x100]; if(id>=0x10&&id<=0x20&&id!=0x18&&*(const short*)(e+0x324)>0) v++; } return v; }
static bool nacioJefe(const u8* e){ int i=ranura(e); return !g_mapa&&i>=0&&g_jefeS[i]==1; }
static void relevoPaso(){
    const u8* yo=*(u8**)(0xC537D4+g_delta); u8* G=*(u8**)a_pG; if(!yo||G[0x20]!=3||*(short*)(G+0x4FB4)<=0||(carrera()?g_fin||g_termino:desafio()&&(g_d.fin||g_d.termino))) return;
    if(!g_rel.mapa){ g_rel.mapa=true; ENEMIGOS=255; g_pisoMin=1e9f; memset(g_vig,0,sizeof g_vig); memset(g_gran,0,sizeof g_gran); for(u32 i=0;i<ENEMIGOS;i++){ const u8* r=renglon(i); if(!mia(r)) continue; float y=((const short*)(r+12))[1]*10.f; if(y<g_pisoMin) g_pisoMin=y; } }
    if(++g_rel.paso%24) return; const float* p=(const float*)(yo+0x94); u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta); if(!base||!paso) return; if(n>256) n=256;
    if(g_rel.solo){ vigilar(p); g_muertos=cuerpos(); } int vivos=0,hay=0,jef=0;
    for(u32 i=0;i<n;i++){ const u8* e=base+i*paso; if((*(u32*)(e+4)&0x201)!=1){ g_jefeS[i]=0; continue; } u8 id=e[0x100]; if(!(id>=0x10&&id<=0x20&&id!=0x18)) continue; hay++; if(*(const short*)(e+0x324)<=0) continue; vivos++; if(g_jefeS[i]==1||(!g_jefeS[i]&&e[0x3A0]<ENEMIGOS&&filaJefe(renglon(e[0x3A0])))) jef++; }
    u32 t=GetTickCount(),hace=t-g_pideT; if(hace>0x7FFFFFFF) hace=0;
    int tope=topeMapa();
    // en la competencia los jefes no los manda el mapa: vienen cada tantas muertes
    if(comp()&&COMP[g_cDif].cada&&g_rel.muertes/COMP[g_cDif].cada>g_rel.jefes&&jef<COMP[g_cDif].juntos&&hay<tope+12&&nace(true,p)){ g_rel.jefes++; logx("competition: boss, kills ",(u32)g_rel.muertes); return; }
    // el reto final pide un jefe: si el mapa ya gasto los suyos, viene otro
    if(!pideJefe()) g_rel.jefeQ=0; else{ if(!g_rel.jefeQ) g_rel.jefeQ=t; bool lejos=jef&&jef<3&&t-g_rel.jefeQ>45000;      // hay uno pero no llega nunca
        if((jef&&!lejos)||!g_rel.jefeT) g_rel.jefeT=t; else if((lejos||t-g_rel.jefeT>8000)&&hay<(tope?tope:8)+12&&nace(true,p)){ g_rel.jefeT=t; salioJefe(); logs("relief: a boss for the challenge"); } }
    if(tope&&!g_rel.solo){ if(g_rel.paso<240) return; g_rel.solo=true; logx("relief: chosen enemies at once ",(u32)tope); } if(!tope) tope=8;
    if(!g_rel.solo){ if(!((vivos<=1&&hace>8000)||(vivos<8&&hace>30000))) return; g_rel.solo=true; logx("relief: the map stopped sending enemies, alive ",(u32)vivos); }
    if(vivos>=tope||hay>=tope+10) return; if(nace(false,p)&&++g_rel.nacidos%25==1) logx("relief: enemies so far ",g_rel.nacidos); }
