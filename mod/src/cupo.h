// ---------- cupo de huesos y piezas ----------
// Todo lo que se ve en un mapa saca sus huesos y sus piezas de dos listas de largo fijo (1300 y 300). Con muchos enemigos grandes se llenaban, y al
// siguiente le tocaba nacer sin cuerpo: el juego se cerraba apenas lo movia. Aca se agrandan, en memoria propia para no sacarle a la del juego, y
// ademas no se mandan enemigos cuando queda poco lugar
static struct Pozo{ u32 quien,extra; u8* m; u32 n; } g_pozo[2]={{0xC06134,1800,0,0},{0xC06150,400,0,0}};      // huesos, piezas
typedef u32(__cdecl* Cupo)(u32); typedef u32(__thiscall* Pedir)(void*,u32); u32 a_cupo,a_pideH,a_pideP,a_sueltaH,a_sueltaP;
extern "C" u32 __cdecl hk_cupo(u32 k){
    u32 v=((Cupo)a_cupo)(k); if((k!=6&&k!=7)||v<50||v>4000||!(*(u32*)(*(u8**)a_pG+0x54)&0x40000000)) return v; Pozo& p=g_pozo[k-6];
    u32 n=(v+p.extra+300)*(k==6?0x1D8u:0x130u); if(p.n<n){ u8* m=(u8*)VirtualAlloc(0,n,0x3000,4); if(!m){ logs("ERROR: no memory for more model parts"); return v; } p.m=m; p.n=n; }
    static u32 d=0; if(d++<2) logx(k==6?"map: room for bones ":"map: room for pieces ",v+p.extra); return v+p.extra; }
static u32 pideEn(void* t,u32 n,u32 orig){ for(auto& p:g_pozo) if((u32)t==p.quien+g_delta&&p.m&&n<=p.n){ memset(p.m,0,n); return (u32)p.m; } return ((Pedir)orig)(t,n); }
static u32 sueltaEn(void* t,u32 m,u32 orig){ for(auto& p:g_pozo) if(p.m&&m==(u32)p.m) return 1; return ((Pedir)orig)(t,m); }
extern "C" u32 __fastcall hk_pideH(void* t,u32,u32 n){ return pideEn(t,n,a_pideH); }
extern "C" u32 __fastcall hk_pideP(void* t,u32,u32 n){ return pideEn(t,n,a_pideP); }
extern "C" u32 __fastcall hk_sueltaH(void* t,u32,u32 m){ return sueltaEn(t,m,a_sueltaH); }
extern "C" u32 __fastcall hk_sueltaP(void* t,u32,u32 m){ return sueltaEn(t,m,a_sueltaP); }
static bool hayLugar(){                                  // para el cuerpo de un enemigo grande con todas sus piezas
    static const u32 MIN[2]={200,24}; for(int i=0;i<2;i++){ const u32* q=(const u32*)(g_pozo[i].quien+g_delta); const u8* b=(const u8*)q[1]; u32 n=q[2],t=q[3],l=0; if(!b||!n||n>20000||t<0x100||t>0x400) continue;
        for(u32 k=0;k<n&&l<MIN[i];k++) if(!(*(const u32*)(b+k*t+4)&0x601)) l++; if(l<MIN[i]){ static u32 d=0; if(d++<6) logx(i?"map: waiting, pieces left ":"map: waiting, bones left ",l); return false; } } return true; }
