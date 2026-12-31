// RE4 UHD 1.0.6 - personajes agregados para Mercenarios.
// Se carga como X3DAudio1_7.dll (el juego la importa) y reenvia las 2 funciones originales.
// Direcciones: base 0x400000; se corrigen por ASLR con g_delta.
#define WIN __declspec(dllimport)
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern "C" {
WIN void* __stdcall GetModuleHandleA(const char*);
WIN void* __stdcall LoadLibraryA(const char*);
WIN void* __stdcall GetProcAddress(void*, const char*);
WIN u32   __stdcall GetSystemDirectoryA(char*, u32);
WIN u32   __stdcall GetModuleFileNameA(void*, char*, u32);
WIN int   __stdcall VirtualProtect(void*, u32, u32, u32*);
WIN void* __stdcall GetCurrentProcess();
WIN int   __stdcall FlushInstructionCache(void*, const void*, u32);
WIN void* __stdcall CreateFileA(const char*, u32, u32, void*, u32, u32, void*);
WIN int   __stdcall WriteFile(void*, const void*, u32, u32*, void*);
WIN int   __stdcall ReadFile(void*, void*, u32, u32*, void*);
WIN int   __stdcall CloseHandle(void*);
WIN u32   __stdcall SetFilePointer(void*, int, int*, u32);
WIN u32   __stdcall GetFileAttributesA(const char*);
WIN int   __stdcall DisableThreadLibraryCalls(void*);
WIN int   __stdcall DeleteFileA(const char*);
WIN int   __stdcall CreateDirectoryA(const char*, void*);
WIN void* __stdcall FindFirstFileA(const char*, void*);
WIN int   __stdcall FindNextFileA(void*, void*);
WIN int   __stdcall FindClose(void*);
WIN u32   __stdcall GetFileSize(void*, u32*);
WIN u32 __stdcall VirtualQuery(const void*, void*, u32);
WIN void* __stdcall VirtualAlloc(void*, u32, u32, u32);
WIN int   __stdcall VirtualFree(void*, u32, u32);
WIN u32   __stdcall GetTickCount();
WIN void  __stdcall GetSystemTimeAsFileTime(void*);
WIN void  __stdcall SetLastError(u32);
WIN void* __stdcall CreateThread(void*, u32, void*, void*, u32, u32*);
WIN void* __stdcall AddVectoredExceptionHandler(u32, void*);
WIN void  __stdcall Sleep(u32);
WIN int   __stdcall PeekMessageA(void*, void*, u32, u32, u32);
WIN int   __stdcall DispatchMessageA(const void*);
WIN int   __stdcall waveOutOpen(void**, u32, const void*, u32, u32, u32);
WIN int   __stdcall waveOutPrepareHeader(void*, void*, u32);
WIN int   __stdcall waveOutUnprepareHeader(void*, void*, u32);
WIN int   __stdcall waveOutWrite(void*, void*, u32);
WIN int   __stdcall waveOutClose(void*);
WIN int   __stdcall mciSendStringA(const char*, char*, u32, void*);

void* __cdecl memcpy(void* d, const void* s, u32 n){ u8*a=(u8*)d; const u8*b=(const u8*)s; while(n--) *a++=*b++; return d; }
void* __cdecl memset(void* d, int c, u32 n){ u8*a=(u8*)d; while(n--) *a++=(u8)c; return d; }
int _fltused = 0;
}

// el reloj del mod: en el modo foto se frena, asi los retos, las rachas y las voces siguen donde estaban
static u32 g_tPara=0,g_tDesc=0; static bool g_tQuieto=false; static u32 GetTickCountReal(){ return GetTickCount(); }
static u32 tiempo(){ return (g_tQuieto?g_tPara:GetTickCount())-g_tDesc; } static void tiempoPara(){ if(!g_tQuieto){ g_tPara=GetTickCount(); g_tQuieto=true; } } static void tiempoSigue(){ if(g_tQuieto){ g_tQuieto=false; g_tDesc+=GetTickCount()-g_tPara; } }
#define GetTickCount tiempo
// ---------- utilidades ----------
static char g_dir[260];                       // carpeta Bin32
static u32 slen(const char*s){ u32 n=0; while(s[n]) n++; return n; }
static void join(char*o,const char*a,const char*b){ while(*a)*o++=*a++; while(*b)*o++=*b++; *o=0; }
static bool g_logStarted=false;
// cuanto tarda lo que hace el mod, en millonesimas
typedef int(__stdcall* Qpc)(long long*); static Qpc g_qpc=0; static long long g_hz=0; static u32 g_modUs=0;
static long long reloj(){ long long t=0; if(g_qpc) g_qpc(&t); return t; }
struct Mide{ long long a; static int hondo; Mide(){ a=hondo++?0:reloj(); } ~Mide(){ if(!--hondo&&a&&g_hz){ long long d=reloj()-a; if(d>0) g_modUs+=(u32)((float)d*1000000.f/(float)g_hz); } } }; int Mide::hondo=0;
// que se cargo desde el cuadro anterior, para saber de donde sale un tiron
static u32 g_texUs=0,g_texN=0,g_abre=0,g_tiron=0,g_tironT=0; static char g_ultimo[80];
static void anotaArchivo(const char* p){ g_abre++; u32 n=slen(p); if(n>78) p+=n-78; int i=0; while(p[i]&&i<78){ g_ultimo[i]=p[i]; i++; } g_ultimo[i]=0; }
static void logs(const char* s){
    char p[320]; join(p,g_dir,"mercenario.log");
    void* f=CreateFileA(p,0x40000000,1,0,g_logStarted?4:2,0x80,0);
    if(f==(void*)-1) return;
    g_logStarted=true; u32 w; SetFilePointer(f,0,0,2);
    WriteFile(f,s,slen(s),&w,0); WriteFile(f,"\r\n",2,&w,0); CloseHandle(f);
}
static void logx(const char* s,u32 v){
    char b[200]; u32 n=slen(s); if(n>180)n=180; memcpy(b,s,n);
    for(int i=7;i>=0;i--) b[n++]="0123456789ABCDEF"[(v>>(i*4))&15]; b[n]=0; logs(b);
}

// ---------- estado ----------
enum { VIS=6, MARK6=0x0A, MAXCH=100, MAXIT=64 };
struct Item{ u16 id,num,lvl; u8 x,y,g; };
struct Wav{ const short* s; u32 frames,rate,ch; };
enum { FX_HIT, FX_DIE, FX_HEAD, FX_NECK, FX_NADE, FX_GRAB, FX_KICK, FX_SUPLEX, FX_KNEE, FX_PALM, FX_KICK2, FX_START, FX_HEAL, FX_BOSS, FX_CLOCK, FX_LOW, FX_END, FX_STREAK, FX_WEAK, FX_BREATH, FX_FORCE, FX_N };
struct Char{ char dir[72]; char name[40]; u8 base,costume,r,g,b,icon,tam,tamL,mov; u16 vida,fuerza; float nivel[FX_N]; int n; Item it[MAXIT]; bool loaded; Wav fx[FX_N]; char music[8]; };
struct Base{ const char* key; u8 pl,costume,pic; const char* snd; };
static const Base BASES[5]={ {"leon",0,1,0,"pl00"},{"ada",2,0,1,"pl0b"},{"krauser",4,0,2,"pl0a"},{"hunk",3,0,3,"pl06"},{"wesker",5,0,4,"pl0d"} };
static Char g_ch[MAXCH]; static int g_nCh=0;
u32 g_delta=0;
u8  g_custom=0;                               // 1 = juega un personaje agregado
static int g_cur=0, g_scroll=0;
u32 a_unitPtr,a_idSet,a_texObj,a_putInCase,a_arsenal,a_saveRec,a_pG,a_pSys,a_open,a_itemErase,a_itemGet,a_itemFind,a_itemArm,a_maxAmmo,a_itemInfo;
u32 j_6db14d,j_6db130,j_6db1b8,j_6db337,j_6db022;

static u8 low(u8 c){ return c>='A'&&c<='Z'?(u8)(c+32):c; }
static bool ieqn(const char*a,const char*b,u32 n){ for(u32 i=0;i<n;i++) if(low((u8)a[i])!=low((u8)b[i])||!a[i]) return false; return true; }
static bool ieq(const char*a,const char*b){ while(*a&&low((u8)*a)==low((u8)*b)){a++;b++;} return !*a&&!*b; }
static bool exists(const char*p){ return GetFileAttributesA(p)!=0xFFFFFFFF; }
static void charPath(char* o,int c,const char* rel){ char t[340]; join(t,g_dir,"mercenario\\personajes\\"); char u[340]; join(u,t,g_ch[c].dir); join(o,u,rel); }

static u8* readAll(const char* p,u32* size){
    void* f=CreateFileA(p,0x80000000,1,0,3,0x80,0); if(f==(void*)-1) return 0;
    u32 n=GetFileSize(f,0),r=0; u8* b=0;
    if(n&&n<0x4000000){ b=(u8*)VirtualAlloc(0,n+16,0x3000,4); if(b&&(!ReadFile(f,b,n,&r,0)||r!=n)){ VirtualFree(b,0,0x8000); b=0; } }
    CloseHandle(f); *size=n; return b;
}
static void freeB(u8* p){ if(p) VirtualFree(p,0,0x8000); }
static bool writeAll(const char* p,const void* b,u32 n){
    void* f=CreateFileA(p,0x40000000,0,0,2,0x80,0); if(f==(void*)-1) return false;
    u32 w=0; bool ok=WriteFile(f,b,n,&w,0)&&w==n; CloseHandle(f); return ok;
}

// ---------- lista de personajes: mercenario\personajes\<carpeta>\personaje.ini ----------
static const char* num(const char* s,u32* v){ while(*s==' '||*s==','||*s=='\t') s++; u32 x=0; while(*s>='0'&&*s<='9') x=x*10+(*s++-'0'); *v=x; return s; }
static u32 hex(const char* s){ while(*s==' '||*s==','||*s=='\t') s++; u32 x=0; for(;;s++){ u8 c=low((u8)*s); if(c>='0'&&c<='9') x=x*16+c-'0'; else if(c>='a'&&c<='f') x=x*16+c-'a'+10; else return x; } }
static bool loadChar(const char* dir){
    if(slen(dir)>=sizeof(g_ch[0].dir)||g_nCh>=MAXCH) return false;
    Char& c=g_ch[g_nCh]; memset(&c,0,sizeof(c)); join(c.dir,dir,""); join(c.name,"","?"); c.base=255; c.costume=255; c.r=c.g=c.b=255; c.tam=100; c.mov=255; c.vida=100;
    char p[700]; charPath(p,g_nCh,"\\personaje.ini"); u32 n=0; u8* b=readAll(p,&n);
    if(!b){ logs("character: personaje.ini is missing in"); logs(dir); return false; }
    char* s=(char*)b; b[n]=0;
    while(*s){
        char* k=s; while(*s&&*s!='\n'&&*s!='\r') s++; char* e=s; while(*s=='\n'||*s=='\r') s++; *e=0;
        while(*k==' '||*k=='\t') k++; if(*k=='#'||!*k) continue;
        char* v=k; while(*v&&*v!='=') v++; if(!*v) continue; char* ke=v; *v++=0; while(ke>k&&(ke[-1]==' '||ke[-1]=='\t')) *--ke=0;
        while(*v==' '||*v=='\t') v++; while(e>v&&(e[-1]==' '||e[-1]=='\t')) *--e=0;
        u32 x,y,z;
        if(ieq(k,"nombre")){ int i=0; for(;v[i]&&i<39;i++) c.name[i]=v[i]; c.name[i]=0; }
        else if(ieq(k,"base")){ for(int i=0;i<5;i++) if(ieq(v,BASES[i].key)) c.base=(u8)i; }
        else if(ieq(k,"movimientos")){ for(int i=0;i<5;i++) if(ieq(v,BASES[i].key)) c.mov=(u8)i; }
        else if(ieq(k,"vida")){ num(v,&x); c.vida=(u16)(x<25?25:x>300?300:x); }
        else if(ieq(k,"sonoridad_musica")){ num(v,&x); if(x>0&&x<=600) c.fuerza=(u16)x; }      // la mide el creador: decimas de LUFS, sin el menos
        else if(ieq(k,"tamano")){ num(v,&x); c.tam=(u8)(x<50?50:x>150?150:x); }
        else if(ieq(k,"traje")){ num(v,&x); c.costume=(u8)x; }
        else if(ieq(k,"color")){ num(num(num(v,&x),&y),&z); c.r=(u8)x; c.g=(u8)y; c.b=(u8)z; }
        else if(ieq(k,"objeto")&&c.n<MAXIT){ const char* q=num(num(v,&x),&y); if(x<0x110&&y&&y<1000){ // id, cantidad, nivel [, columna, fila, giro]
            u32 lu[3]={255,255,0}; int comas=0; const char* z=v; while(*z&&comas<3) if(*z++==',') comas++; if(comas==3) num(num(num(z,&lu[0]),&lu[1]),&lu[2]);
            c.it[c.n].id=(u16)x; c.it[c.n].num=(u16)y; c.it[c.n].lvl=(u16)hex(q); c.it[c.n].x=(u8)lu[0]; c.it[c.n].y=(u8)lu[1]; c.it[c.n].g=(u8)(lu[2]&3); c.n++; } }
    }
    freeB(b);
    if(c.base==255){ logs("character: invalid base (leon, ada, krauser, hunk, wesker) in"); logs(dir); return false; }
    if(c.costume==255) c.costume=BASES[c.base].costume;
    if(!c.n){ logs("character: no items in"); logs(dir); return false; }
    charPath(p,g_nCh,"\\icono.png"); c.icon=exists(p);
    g_nCh++; logs("character:"); logs(c.name); return true;
}
// ---------- ajustes del launcher: Bin32\\mercenario\\ajustes.ini. Se vuelve a leer cuatro veces por segundo durante la partida ----------
static struct Ajustes{ u32 modo,color,vel,onda,sat,sumados,mapas,merc; int medallon,aLaVez; u32 tTiempo,tRacha,tArmas,tRetos,tVida,tFoto,steam; } g_aj={0,0xFFFFFF,40,1,100,1,1,1,-1,0,100,100,100,100,100,0x78,0};
#include "tecla.h"
// enemigos a la vez en cada mapa, elegidos en el launcher: "mapa_enemigos = 20 cabana". Los cuatro del juego son @1 a @4
static struct MapaN{ char dir[64]; u8 n; } g_mapaE[72]; static int g_nMapaE=0;
static char g_oculto[4096];                             // lineas p:carpeta o m:carpeta de lo que no va en los menus
static const char* hexa(const char* s,u32* v){ while(*s==' '||*s=='='||*s=='#'||*s=='\t') s++; u32 x=0; for(;;s++){ u8 c=low((u8)*s); if(c>='0'&&c<='9') x=x*16+(c-'0'); else if(c>='a'&&c<='f') x=x*16+(c-'a'+10); else break; } *v=x; return s; }
static void leerAjustes(){
    char p[340]; join(p,g_dir,"mercenario\\ajustes.ini"); Ajustes a={0,0xFFFFFF,40,1,100,1,1,1,-1,0,100,100,100,100,100,0x78,0}; u32 n=0,k=0; u8* b=readAll(p,&n); if(!b) return; b[n]=0;
    static char oc[4096]; static MapaN me[72]; int nme=0;
    static const struct{ const char* n; u8 l; u32 Ajustes::*c; u32 max; } T[]={{"puntos_modo",11,&Ajustes::modo,2},{"arcoiris_velocidad",18,&Ajustes::vel,300},{"arcoiris_onda",13,&Ajustes::onda,1},{"arcoiris_intensidad",19,&Ajustes::sat,100},{"puntos_sumados",14,&Ajustes::sumados,1},{"mapas",5,&Ajustes::mapas,1},{"mercenarios_primero",19,&Ajustes::merc,1},
        {"tamano_tiempo",13,&Ajustes::tTiempo,100},{"tamano_racha",12,&Ajustes::tRacha,100},{"tamano_armas",12,&Ajustes::tArmas,100},{"tamano_retos",12,&Ajustes::tRetos,100},{"tamano_vida",11,&Ajustes::tVida,100},{"tecla_foto",10,&Ajustes::tFoto,255},{"tambien_desde_steam",19,&Ajustes::steam,1}};
    for(const char* s=(const char*)b;*s;){
        const char* q=s; while(*q&&*q!='='&&*q!='\n') q++;
        if(*q=='='){
            u32 l=(u32)(q-s); while(l&&(s[l-1]==' '||s[l-1]=='\t')) l--; q++; while(*q==' '||*q=='\t') q++; u32 v;
            for(auto& t:T) if(l==t.l&&ieqn(s,t.n,l)){ num(q,&v); a.*t.c=v>t.max?t.max:v; }
            if(l==12&&ieqn(s,"puntos_color",12)){ hexa(q,&v); a.color=v&0xFFFFFF; }
            if(l==8&&ieqn(s,"medallon",8)&&*q>='0'&&*q<='9'){ num(q,&v); a.medallon=v>300?300:(int)v; }
            if(l==8&&ieqn(s,"a_la_vez",8)){ num(q,&v); a.aLaVez=v>20?20:(int)v; }
            if(l==13&&ieqn(s,"mapa_enemigos",13)&&nme<72){ const char* d=num(q,&v); while(*d==' ') d++; u32 e=0; while(d[e]&&d[e]!='\n'&&d[e]!='\r') e++; while(e&&d[e-1]==' ') e--;
                if(e&&e<64&&v){ memcpy(me[nme].dir,d,e); me[nme].dir[e]=0; me[nme++].n=(u8)(v>20?20:v); } }
            if(l==16&&ieqn(s,"personaje_tamano",16)){     // "65 05 Shrek": el del launcher manda cuando cambia, asi se ve en plena partida
                const char* d=num(q,&v); while(*d==' ') d++; u32 e=0; while(d[e]&&d[e]!='\n'&&d[e]!='\r') e++; while(e&&d[e-1]==' ') e--; v=v<50?50:v>150?150:v;
                for(int i=0;i<g_nCh;i++) if(slen(g_ch[i].dir)==e&&ieqn(g_ch[i].dir,d,e)){ if(g_ch[i].tamL&&g_ch[i].tamL!=v) g_ch[i].tam=(u8)v; g_ch[i].tamL=(u8)v; } }
            bool pj=l==16&&ieqn(s,"personaje_oculto",16),mp=l==11&&ieqn(s,"mapa_oculto",11);
            if(pj||mp){ u32 e=0; while(q[e]&&q[e]!='\n'&&q[e]!='\r') e++; while(e&&q[e-1]==' ') e--; if(e&&k+e+4<sizeof oc){ oc[k++]=pj?'p':'m'; oc[k++]=':'; memcpy(oc+k,q,e); k+=e; oc[k++]='\n'; } }
        }
        while(*s&&*s!='\n') s++; while(*s=='\n'||*s=='\r') s++;
    }
    u32* ta=&a.tTiempo; for(int i=0;i<5;i++) if(ta[i]<25) ta[i]=25; if(!teclaVale((int)a.tFoto)) a.tFoto=0x78;
    g_nMapaE=0; memcpy(g_mapaE,me,sizeof me); g_nMapaE=nme;
    oc[k]=0; freeB(b); memcpy(&g_aj,&a,sizeof a); memcpy(g_oculto,oc,k+1);
}
// ---------- probar un mapa: el creador deja mercenario\\prueba.txt y abre el juego. Vale una sola vez y por cinco minutos ----------
static struct Prueba{ bool pil,ya,enemigos; char mapa[64],pj[64]; } g_pr;      // pil: pasando los menus; ya: jugando la prueba
static void leerPrueba(){
    char p[340]; join(p,g_dir,"mercenario\\prueba.txt"); u32 n=0,hora=0; u8* b=readAll(p,&n); if(!b) return; b[n]=0; DeleteFileA(p);
    for(const char* s=(const char*)b;*s;){
        const char* q=s; while(*q&&*q!='='&&*q!='\n') q++; if(*q=='='){ q++; while(*q==' ') q++; u32 e=0; while(q[e]&&q[e]!='\n'&&q[e]!='\r') e++; while(e&&q[e-1]==' ') e--;
            char* d=ieqn(s,"mapa",4)?g_pr.mapa:ieqn(s,"personaje",9)?g_pr.pj:0; if(d&&e<64){ memcpy(d,q,e); d[e]=0; } u32 v; if(ieqn(s,"enemigos",8)){ num(q,&v); g_pr.enemigos=v!=0; } if(ieqn(s,"hora",4)) num(q,&hora); }
        while(*s&&*s!='\n') s++; if(*s) s++; }
    freeB(b); u32 f[2]={0,0}; GetSystemTimeAsFileTime(f); u32 t=(f[1]<<9)|(f[0]>>23); g_pr.pil=g_pr.mapa[0]&&t-hora<360; logs(g_pr.pil?"try map:":"try map: the request is too old, ignored"); logs(g_pr.mapa);
}
static bool oculto(char t,const char* d){ if(g_pr.pil&&ieq(d,t=='m'?g_pr.mapa:g_pr.pj)) return false; u32 l=slen(d); for(const char* s=g_oculto;*s;){ if(s[0]==t&&ieqn(s+2,d,l)&&s[2+l]=='\n') return true; while(*s&&*s!='\n') s++; if(*s) s++; } return false; }
static u32 arcoiris(u32 t,u32 sat){                     // t: 0 a 1535 da la vuelta completa; devuelve 0xRRGGBB
    t%=1536; u32 k=t>>8,f=t&255,c[3]; static const u8 M[6][3]={{3,1,0},{2,3,0},{0,3,1},{0,2,3},{1,0,3},{3,0,2}};
    for(int i=0;i<3;i++){ u32 v=M[k][i]==3?255:M[k][i]==1?f:M[k][i]==2?255-f:0; c[i]=255-(255-v)*sat/100; } return c[0]<<16|c[1]<<8|c[2];
}
static void tenir(u8* u,u32 c){ if(!u) return; u[0xEC]=(u8)(c>>16); u[0xED]=(u8)(c>>8); u[0xEE]=(u8)c; }
typedef u8*(__thiscall* UnitPtrH)(void*,u32,u32);
static float g_reloj=0;
static void carreraPaso(); static void compDura();
extern "C" u32 __cdecl hk_puntos(void* o){ Mide _m;                 // el juego acaba de escribir las cifras: 0x21 a 0x27 el puntaje, 0x61 a 0x67 los puntos que se suman
    carreraPaso(); compDura();
    if(g_pr.ya){ float* q=(float*)(0xC4D818+g_delta); if(*q<g_reloj&&*q>0) *q=g_reloj; else g_reloj=*q; }      // en una prueba el tiempo no corre, solo suma
    u32 r=((u32(__cdecl*)(void*))(0x40B370+g_delta))(o); static u32 cuadro=0; static bool antes=false,sum=false; if(++cuadro%15==1) leerAjustes();
    bool si=g_aj.modo!=0,s2=si&&g_aj.sumados; if(!si&&!antes) return r;
    u32 t=GetTickCount()%1000000; t=(u32)((unsigned)(t%100000)*g_aj.vel/100*1536/1000);   // vel: centesimas de vuelta por segundo
    for(u32 i=0;i<7;i++){
        u32 c=!si?0xFFFFFF:g_aj.modo==1?g_aj.color:arcoiris(t+(g_aj.onda?i*150:0),g_aj.sat);     // la 0x21 es la de la derecha
        void* m=(void*)(0xC6D7C4+g_delta); tenir(((UnitPtrH)a_unitPtr)(m,0x21+i,0x22),c); if(s2||sum) tenir(((UnitPtrH)a_unitPtr)(m,0x61+i,0x22),s2?c:0xFFFFFF);
    }
    antes=si; sum=s2; return r;
}
static void loadChars(){
    char p[340]; join(p,g_dir,"mercenario\\personajes\\*"); static u32 fd[100];
    void* h=FindFirstFileA(p,fd); if(h==(void*)-1){ logs("characters: folder not found"); return; }
    do{ const char* n=(const char*)fd+44; if((fd[0]&0x10)&&n[0]!='.'&&n[0]!='_'&&!oculto('p',n)) loadChar(n); }while(FindNextFileA(h,fd));
    FindClose(h);
}

// ---------- menu ----------
static u8 g_menu[0x4000];
static const float SCALE=0.83f, X0=-30.0f, STEP=60.0f;
typedef void(__thiscall* IdSet)(void*,void*,u32,u32,u32,u32,u32);
typedef u8*(__thiscall* UnitPtr)(void*,u32,u32);
static u8* unit(u32 mark){ return ((UnitPtr)a_unitPtr)((void*)(0xC55F08+g_delta),mark,0x2A); }

static u8* buildMenu(const u8* src){                   // agrega el sexto casillero visible a los datos originales
    if(!g_nCh) return 0;
    const u8* base=*(const u8**)(0xC6A810+g_delta);
    if(!base||*(const u32*)base<5){ logs("menu: unexpected file"); return 0; }
    const u32* off=(const u32*)(base+0x10);
    if(base+off[3]!=src){ logs("menu: unexpected block"); return 0; }
    u32 size=off[4]-off[3], n=src[5], tbl=8+n*0x8C;
    if(*(const u32*)src!=0x30302E32||n!=16||size<tbl||size+0x8C>sizeof(g_menu)){ logs("menu: unexpected format"); return 0; }
    memcpy(g_menu,src,tbl); memcpy(g_menu+tbl+0x8C,src+tbl,size-tbl);
    int found=0; u8* ref=0;
    for(u32 i=0;i<n;i++){
        u8* e=g_menu+8+i*0x8C;
        for(int k=0x74;k<=0x88;k+=4){ u32* p=(u32*)(e+k); if(*p) *p+=0x8C; }
        float* pos=(float*)(e+0x14); float* sz=(float*)(e+0x50); float* ver=(float*)(e+0x20);
        u8 mark=e[4], un=e[5]; bool icon=mark<5, cursor=mark==0xFE||un==0x0E||un==0x09;
        if(icon){ found|=1<<mark; pos[0]=X0+STEP*mark; if(mark==3) ref=e; }
        if(icon||cursor){ sz[0]*=SCALE; sz[1]*=SCALE; for(int k=0;k<12;k++) ver[k]*=SCALE; }
    }
    if(found!=31||!ref){ logs("menu: icons missing"); return 0; }
    u8* e=g_menu+tbl; memcpy(e,ref,0x8C); e[4]=MARK6; e[5]=0x10; e[8]=7;
    ((float*)(e+0x14))[0]=X0+STEP*5; g_menu[5]=(u8)(n+1);
    return g_menu;
}
extern "C" void __fastcall hk_idSet(void* self,void*,void* data,u32 mark,u32 cls,u32 ot,u32 no,u32 attr){
    u8* m=buildMenu((const u8*)data);
    ((IdSet)a_idSet)(self,m?m:data,mark,cls,ot,no,attr);
    if(m) logs("menu: ready");
}
enum { PROPIA=0x40 };                                // numero de imagen de los personajes agregados: 0x40 + personaje
// Competencia: los cinco personajes y los cuatro mapas del juego, con tres dificultades iguales para todos. Es Los Mercenarios (g_modo 0) con esto puesto
static bool g_comp=false; static int g_cDif=1; static const struct{ int tope,cada,juntos; } COMP[3]={{0,0,0},{12,20,2},{20,10,3}};      // cuantos a la vez, un jefe cada cuantas muertes y cuantos jefes juntos
static bool comp(){ return g_comp; } static void compPone(bool si);
static int total(){ return g_comp?5:5+g_nCh; }
static bool locked(int i){ static const u8 F[5]={0,4,6,5,7}; return i>0&&i<5&&!(*(u32*)(*(u32*)a_pSys+4)&(0x80000000u>>F[i])); }
// dibuja los 6 casilleros visibles segun el desplazamiento y devuelve la marca del elegido
extern "C" u32 __cdecl drawFix(u32 idx,u8* frame){
    int i=(int)idx, max=total()>VIS?total()-VIS:0;
    if(i<g_scroll) g_scroll=i; if(i>g_scroll+VIS-1) g_scroll=i-VIS+1; if(g_scroll>max) g_scroll=max;
    if(!g_nCh) return idx;
    for(int s=0;s<VIS;s++){
        int c=s+g_scroll; u8* u=unit(s<5?s:MARK6); if(c>=total()){ u[0]&=0xF7; continue; } if(s==5) u[0]|=8; u8* ref=unit(locked(c)?0xFD:0xFC);
        u[0x8B]|=2; u[0x7A]=(u8)(c<5?c:PROPIA+c-5);
        *(u32*)(u+0xEC)=*(u32*)(ref+0xEC); *(u32*)(u+0x13C)=*(u32*)(ref+0x13C);
        if(c>=5&&!g_ch[c-5].icon){ u[0xEC]=g_ch[c-5].r; u[0xED]=g_ch[c-5].g; u[0xEE]=g_ch[c-5].b; }
    }
    if(i>=5) *(u32*)(frame-0x20)=PROPIA+i-5;                    // foto grande y maletin
    if(i>=5&&g_custom) (*(u8**)a_pG)[0x4FC9]=g_ch[i-5].costume;
    int s=i-g_scroll; return s<5?s:MARK6;
}
// raton: en los bordes la fila se corre sola
extern "C" u32 __cdecl hover(u32 slot){
    static u32 last=99,t0=0; u32 t=GetTickCount(); int max=total()>VIS?total()-VIS:0;
    if(slot!=last){ last=slot; t0=t; }
    else if(t-t0>650){ t0=t; if(slot==VIS-1&&g_scroll<max) g_scroll++; else if(slot==0&&g_scroll>0) g_scroll--; }
    u32 i=slot+g_scroll; return i<(u32)total()?i:total()-1;
}
extern "C" __declspec(naked) void hk_unitPtrMouse(){ __asm {
    cmp dword ptr [esp+4], 5
    jne ok
    mov dword ptr [esp+4], 0x0A
ok: jmp dword ptr [a_unitPtr]
}}
extern "C" __declspec(naked) void st_hover(){ __asm {
    pushad
    push dword ptr [ebp-0x24]
    call hover
    add esp, 4
    mov byte ptr [esi+0x6D], al
    popad
    jmp dword ptr [j_6db022]
}}
extern "C" __declspec(naked) void hk_unitPtrDraw(){ __asm {
    pushad
    mov eax, dword ptr [esp+36]
    push ebp
    push eax
    call drawFix
    add esp, 8
    mov dword ptr [esp+36], eax
    popad
    jmp dword ptr [a_unitPtr]
}}
static void prepare(); static void armarCuerpo();
extern "C" void __cdecl choose(u32 idx){
    g_cur=(int)idx-5; g_custom=1; const Char& c=g_ch[g_cur]; u8* G=*(u8**)a_pG;
    G[0x4FC8]=BASES[c.base].pl; G[0x4FC9]=c.costume; logs("selected:"); logs(c.name); prepare(); armarCuerpo();
}
extern "C" __declspec(naked) void st_select(){ __asm {
    mov al, byte ptr [esi+0x6D]
    cmp al, 5
    jge mine
    mov byte ptr [g_custom], 0
    cmp al, cl
    je leon
    jmp dword ptr [j_6db130]
leon: jmp dword ptr [j_6db14d]
mine:
    pushad
    movsx eax, al
    push eax
    call choose
    add esp, 4
    popad
    xor ecx, ecx
    jmp dword ptr [j_6db1b8]
}}
extern "C" __declspec(naked) void st_lock(){ __asm {
    mov al, byte ptr [esi+0x6D]
    cmp al, 5
    jl go
    xor al, al                          // los agregados nunca estan bloqueados
go: push 5
    jmp dword ptr [j_6db337]
}}

// ---------- archivos: lo que este en la carpeta del personaje le gana al original ----------
static bool playing(){ return g_custom&&(*(u32*)(*(u8**)a_pG+0x54)&0x40000000); }
// modo elegido en el menu principal: 0 Los Mercenarios, 1 carrera de armas, 2 desafio, 3 debes morir
static int g_modo=0; static int g_eDif=1;
// dificultad de la carrera: segundos por muerte, segundos por arma nueva, vida de los enemigos en porcentaje y sprays con los que se empieza
static const struct{ int muerte,arma,vida,sprays; } DIFI[3]={{7,40,80,3},{4,20,100,2},{0,15,130,1}}; static int g_dif=1; static bool g_azarosa=false; static int g_sub=0;      // g_sub: que se esta mostrando: dificultades de 1 la carrera o 2 el desafio, 3 los dos tipos de carrera, 4 dificultades de debes morir
static bool carrera(){ return g_modo==1&&(*(u32*)(*(u8**)a_pG+0x54)&0x40000000); }
static bool aguante(){ return g_modo==3&&(*(u32*)(*(u8**)a_pG+0x54)&0x40000000); } static void aguanteCero(); static void aguantePaso(); static void aguanteReloj(); static bool aguGano(); static bool aguTermino(); static void aguMuerte(const u8* e,u32 clase);
static bool g_mapa=false; static bool armas(){ return playing()||((g_modo||g_mapa)&&(*(u32*)(*(u8**)a_pG+0x54)&0x40000000)); }    // puede llevar armas que su cuerpo base no tiene
static bool ends(const char* s,u32 n,const char* t){ u32 m=slen(t); if(n<m) return false; for(u32 i=0;i<m;i++) if(low((u8)s[n-m+i])!=t[i]) return false; return true; }
// ---------- estilo: con los ataques, los movimientos y la voz de cual de los cinco va ----------
static int estilo(int c){ return g_ch[c].mov<5?g_ch[c].mov:g_ch[c].base; }
static bool comoAda(int c){ return g_ch[c].mov==1&&g_ch[c].base!=1; }
static const char* vozEstilo(){                        // el banco de voz del estilo, si no es el de la base y el modelo no trae voz propia
    const Char& c=g_ch[g_cur]; int e=estilo(g_cur); if(e==c.base) return 0; char r[32],p[700];
    for(int i=0;i<2;i++){ join(r,"\\snd\\",BASES[c.base].snd); join(r+slen(r),i?".xsb":".xwb",""); charPath(p,g_cur,r); if(exists(p)) return 0; }
    return BASES[e].snd;
}
// Que ataque sale lo decide el codigo de los enemigos mirando el numero de personaje. En esos lugares, y solo mientras juega uno agregado, mira en
// cambio este numero; todo lo que depende del cuerpo (manos, armas, texturas) sigue viendo el de verdad
static bool g_crudo=false;                              // leer el archivo del juego tal cual, sin cambiarlo por el del personaje
static u8 g_ataca=0; static u8 g_desviado=0; static bool g_sitioOk[19];
static const struct{ u32 va; u8 k; } SITIOS[]={{0x457298,3},{0x457398,2},{0x457500,2},{0x45761A,2},{0x4610D3,2},{0x461216,2},{0x46125A,2},{0x461296,2},{0x4612E1,3},{0x476829,3},{0x44A546,2},{0x449E82,2},{0x449F21,2},{0x449FA4,2},{0x44A0C9,2},{0x45890B,2},{0x4589E3,2},
    {0x6AD5BF,3},{0x6ADA95,3}};      // y estos dos eligen el archivo de los enemigos: hay uno para cada personaje, con sus golpes adentro (em1c, 4c, 5c, 6c)
static void anotaSonidos();
static bool write(u32 a,const void* s,u32 n);
// Con el enemigo de rodillas tambien mira el personaje (en 476862), pero re4_tweaks cambia esas instrucciones por el suplex de Ashley. Con un estilo
// puesto se decide un poco antes, sin pasar por ahi: Krauser el rodillazo, Leon el suplex si se puede, y los demas lo de siempre
u32 j_47681b,j_476878,j_47688a;
extern "C" __declspec(naked) void st_rodillas(){ __asm {
    mov eax, dword ptr [esi+4D0h]
    cmp byte ptr [g_desviado], 0
    je delJuego
    cmp eax, 1
    jne delJuego
    add esp, 4
    movzx eax, byte ptr [g_ataca]
    cmp eax, 4
    je abajo
    test eax, eax
    jne parado
    cmp byte ptr [esi+81Ch], 0
    jne abajo
parado: jmp dword ptr [j_476878]
abajo: jmp dword ptr [j_47688a]
delJuego: jmp dword ptr [j_47681b]
}}
static volatile int g_kickFx=FX_KICK; static volatile bool g_curo=false; static volatile int g_empieza=0;
static volatile u32 g_hitAt=0,g_fxHasta=0,g_susT=0,g_cuelloT=0; static volatile int g_susK=-1;            // cuando le pegaron, y hasta cuando habla
static volatile long g_req=0;     // bits: efectos pedidos
static void ponEstilo(){
    bool va=playing()&&estilo(g_cur)!=g_ch[g_cur].base&&(*(u8**)a_pG)[0x4FC8]==BASES[g_ch[g_cur].base].pl; if(va) g_ataca=BASES[estilo(g_cur)].pl; if(va==(g_desviado!=0)) return;
    u32 d=va?(u32)&g_ataca-*(u32*)a_pG:0x4FC8; for(u32 i=0;i<sizeof(SITIOS)/sizeof(SITIOS[0]);i++) if(g_sitioOk[i]) write(SITIOS[i].va+SITIOS[i].k+g_delta,&d,4); g_desviado=va; logs(va?"style: applied":"style: the game's own"); if(va) logs(BASES[estilo(g_cur)].key);
}
#include "preparado.h"
static bool redirect(const char* in,char* out){
    u32 n=slen(in); int a=-1,b=-1;                     // out = carpeta\<ultima carpeta>\<archivo>
    for(int i=(int)n-1;i>=0;i--) if(in[i]=='/'||in[i]=='\\'){ if(a<0) a=i; else { b=i; break; } }
    if(a<0||n-a>60||a-b>30) return false;
    char rel[128]; u32 k=0; rel[k++]='\\'; for(int i=b+1;i<a;i++) rel[k++]=in[i]; rel[k]=0;
    if(ieq(rel,"\\ImagePack")) { join(rel,"","\\ImagePackHD"); k=12; }
    rel[k++]='\\'; for(u32 i=a+1;i<n;i++) rel[k++]=in[i]; rel[k]=0;
    char test[128],p[700],q[720]; join(test,rel,"");
    if(ends(test,k,".das")) join(test+k-4,"",".udas");
    else if(ends(test,k,".pack.yz2")) test[k-4]=0;     // el mod puede traer .pack o .pack.yz2: si trae uno, el otro original no debe aparecer
    bool pk=ends(test,slen(test),".pack");
    static const char* const SUB[2]={"\\_armado",""};
    for(int i=0;i<2;i++){
        char t[200]; join(t,SUB[i],test); charPath(p,g_cur,t);
        join(q,p,".lfs");
        bool hay=exists(p)||exists(q); if(!hay&&pk){ join(q,p,".yz2"); hay=exists(q); if(!hay){ join(q,p,".yz2.lfs"); hay=exists(q); } }
        if(hay){ char u[200]; join(u,SUB[i],rel); charPath(p,g_cur,u); if(slen(p)>240) return false; join(out,p,""); return true; }
    }
    // la voz del estilo
    for(int i=0;i<2;i++){ char v[32]; join(v,"\\snd\\",BASES[g_ch[g_cur].base].snd); join(v+slen(v),i?".xsb":".xwb",""); const char* e; if(!ieq(rel,v)||!(e=vozEstilo())) continue;
        rel[7]=e[2]; rel[8]=e[3]; char t[340]; join(t,g_dir,"..\\BIO4"); join(p,t,rel); if(exists(p)){ join(out,p,""); return true; } return false; }
    // con un arma en la mano, caminar, correr y estar quieto salen del archivo del arma: los que se mueven como Ada usan los de _comun\\ada
    if(comoAda(g_cur)){ static const char E[]="\\em\\wep"; bool arma=true; for(u32 i=0;i<7&&arma;i++) arma=low((u8)rel[i])==E[i];
        if(arma){ char t[340]; join(t,g_dir,"mercenario\\personajes\\_comun\\ada"); join(p,t,test); if(exists(p)){ char w[20]; join(w,"ada_",""); u32 z=4; for(u32 i=4;i<9&&rel[i]&&rel[i]!='.';i++) w[z++]=rel[i]; w[z]=0; if(preparado(out,p,w,rel)) return true; join(p,t,rel); if(slen(p)>240) return false; join(out,p,""); return true; } } }
    return false;
}
// otros mods (OverrideCostumes de re4_tweaks) cambian el traje: se repone al cargar el personaje
typedef int(__cdecl* PlayerLoad)(u32,u32);
u32 a_playerLoad;
// el juego reserva 0x1E8000 bytes para el jugador y carga el arma justo despues. A un modelo mas pesado el arma le pisa el final (manos y
// objetos) y al abrir el maletin se cierra: esos modelos van en memoria propia
static u32 g_dcJuego=0,g_dcPropio=0,g_dcTam=0;
static const char* cuerpoDeBase(const Char& c){
    static const char* const N[5][5]={{"00","08","09","10","19"},{"0b","0c","0c","16","16"},{"0a","0a","0a","0a","0a"},{"06","06","06","06","06"},{"0d","0d","0d","0d","0d"}};
    static char r[40]; join(r,"\\Em\\pl",N[c.base][c.costume<5?c.costume:0]); join(r+slen(r),".udas",""); return r;
}
static u32 pesoModelo(const Char& c){
    const char* r=cuerpoDeBase(c); char p[700];
    for(int i=0;i<3;i++){
        if(!i){ char u[60]; join(u,"\\_armado",r); charPath(p,g_cur,u); } else charPath(p,g_cur,r); if(i==2) join(p+slen(p),".lfs",""); void* f=CreateFileA(p,0x80000000,1,0,3,0x80,0); if(f==(void*)-1) continue;
        u32 h[4]={0,0,0,0},k=0,n=GetFileSize(f,0); ReadFile(f,h,16,&k,0); CloseHandle(f); return h[0]==0x584C4452?h[2]:n; // .lfs: tamano ya descomprimido
    }
    return 0;
}
static void memoriaJugador(){
    u32* dc=(u32*)(0xC623DC+g_delta); if(*dc!=g_dcPropio||!g_dcPropio) g_dcJuego=*dc;
    if(!g_dcJuego) return; *dc=g_dcJuego; if(!playing()) return;
    u32 n=pesoModelo(g_ch[g_cur]); if(n<=0x1E0000||n>0x4000000) return;
    u32 t=n+0x100000<0x400000?0x400000:n+0x100000;
    if(t>g_dcTam){ u32 b=(u32)VirtualAlloc(0,t,0x3000,4); if(!b){ logs("not enough memory for the model"); return; } g_dcPropio=b; g_dcTam=t; } // el anterior puede seguir en uso
    *dc=g_dcPropio; logx("heavy model, using its own memory: ",n);
}
static void carreraCero(); static bool carrera(); static void desafioCero(); static bool desafio(); static void relevoCero(); static int topeMapa();
static void refrescar(); static void ponVida();
extern "C" int __cdecl hk_playerLoad(u32 pl,u32 cos){
    ponEstilo(); if((u32)__builtin_return_address(0)==0x63C7C9+g_delta){ ponVida(); g_empieza=1; }
    if((u32)__builtin_return_address(0)==0x63C7C9+g_delta) refrescar();
    // el juego la llama al empezar la partida, y otra vez al continuar o al reiniciar: ahi devuelve el maletin del principio, y la carrera tambien
    if((u32)__builtin_return_address(0)==0x63C7C9+g_delta&&carrera()) carreraCero(); if((u32)__builtin_return_address(0)==0x63C7C9+g_delta&&desafio()) desafioCero(); if((u32)__builtin_return_address(0)==0x63C7C9+g_delta&&aguante()) aguanteCero(); if((u32)__builtin_return_address(0)==0x63C7C9+g_delta&&!g_modo) relevoCero();
    if((*(u8**)a_pG)[0x4FCE]&1) memoriaJugador();      // el juego solo recarga con esta marca
    if(playing()&&(pl&0xFF)==BASES[g_ch[g_cur].base].pl){ cos=g_ch[g_cur].costume; (*(u8**)a_pG)[0x4FC9]=(u8)cos; }
    return ((PlayerLoad)a_playerLoad)(pl,cos);
}
// tamano del personaje: el juego ya sabe mover modelos a escala (calcula manos y pies al tamano normal y despues agranda todo junto). Se cambia
// despues de moverlo, asi el cuadro siguiente ya arma la matriz con la escala nueva. El muneco del maletin es otro modelo: ver acomodaMuneco
static void agarreAntes(u8* m); extern "C" void __cdecl hk_resuelve(u8* m,u32 q); extern u32 a_resuelve;
typedef void(__cdecl* Mueve)(u8*,u32); u32 a_mueve; static u8* g_escalado=0;
extern "C" void __cdecl hk_mueve(u8* m,u32 b){
    agarreAntes(m);
    ((Mueve)a_mueve)(m,b); if(m!=*(u8**)(0xC537D4+g_delta)||!m) return;
    u32 t=playing()?g_ch[g_cur].tam:100; if(t==100&&g_escalado!=m) return;
    float e=(float)t/100.0f; float* s=(float*)(m+0xAC); if(s[0]==0.0f) return; // en cero el juego lo esconde
    if(s[0]!=e||s[1]!=e||s[2]!=e){ s[0]=s[1]=s[2]=e; if(g_escalado!=m) logx("character size: ",t); } g_escalado=t==100?0:m;
}
// Lo que avanza un movimiento tambien sale multiplicado por el tamano. A lo largo esta bien (los pasos son mas largos), pero la escalera mide lo mismo:
// uno al 130 % subia un 30 % de mas y quedaba en el aire. Para arriba y para abajo se usa la medida normal
extern "C" void __cdecl hk_avanza(float* a,const float* d,float* r){
    u8* yo=*(u8**)(0xC537D4+g_delta); float t[3]={d[0],d[1],d[2]}; if(yo&&a==(float*)(yo+0x94)){ float e=*(float*)(yo+0xB0); if(e>.4f&&e<1.6f) t[1]/=e; }
    ((void(__cdecl*)(float*,const float*,float*))(0x407F81+g_delta))(a,t,r); }
typedef void*(__cdecl* Open)(const char*,u32,u32,u32,u32,u32,u32);
// ---------- mapas agregados (prueba) ----------
// Una zona de la historia ocupa el lugar del mapa 1 (sala 0x400): sus archivos salen de mercenario\\mapas\\cabana y, en vez del codigo del
// pueblo, corre este. Asi nada de la historia se ejecuta, y reloj, puntaje y resultados son los de siempre.
static u32 g_mapaT=0,g_mapaN=0,g_mapaV=0; u32 a_mapaElegido,a_mapaIni,a_mapaPaso;
static float SALIDA[3]; static float g_giro; static u32 ENEMIGOS,JEFESX=0,QUITA=0,A_LA_VEZ,MEDALLON=15,PIEZA_FINAL,PAQ_ZONA; static char g_mapaDir[64];
static void mapaPath(char* o,const char* r){ char t[340]; join(t,g_dir,"mercenario\\mapas\\"); join(t+slen(t),g_mapaDir,"\\"); join(o,t,r); }
static const char* nume(const char* s,int* v){ while(*s==' '||*s==','||*s=='\t'||*s=='=') s++; bool neg=*s=='-'; if(neg) s++; u32 x; s=num(s,&x); *v=neg?-(int)x:(int)x; return s; }
// Un mapa sin jefes trae aparte, al final de la lista, los que eligio quien lo hizo para el Desafio y Debes morir. En los otros modos es como si no estuvieran
static u32 filas(){ return ENEMIGOS+(g_mapa&&(g_modo==2||g_modo==3)?JEFESX:0); }
static bool leerMapa(const char* ini){                 // salida = x, y, z, giro en grados | a_la_vez | enemigos (cuantos de la lista se usan)
    u32 n=0; u8* b=readAll(ini,&n); if(!b) return false; b[n]=0; int f=0,v[4]; MEDALLON=15; JEFESX=QUITA=0;
    for(const char* s=(const char*)b;*s;){
        if(ieqn(s,"salida",6)){ const char* q=s+6; for(int i=0;i<4;i++) q=nume(q,&v[i]); for(int i=0;i<3;i++) SALIDA[i]=(float)v[i]; g_giro=(float)v[3]*0.0174533f; f|=1; }
        else if(ieqn(s,"a_la_vez",8)){ nume(s+8,v); if(v[0]>0&&v[0]<=20){ A_LA_VEZ=(u32)v[0]; f|=2; } }
        else if(ieqn(s,"enemigos",8)){ nume(s+8,v); if(v[0]>0&&v[0]<=255){ ENEMIGOS=(u32)v[0]; f|=4; } }
        else if(ieqn(s,"jefes",5)){ nume(s+5,v); if(v[0]>0&&v[0]<=40) JEFESX=(u32)v[0]; }
        else if(ieqn(s,"quita",5)){ nume(s+5,v); if(v[0]>0&&v[0]<256) QUITA=(u32)v[0]; }
        else if(ieqn(s,"paquete",7)){ nume(s+7,v); if(v[0]>0&&v[0]<0x1000){ PAQ_ZONA=0x44000000|(u32)v[0]; f|=8; } }
        else if(ieqn(s,"medallon",8)){ nume(s+8,v); if(v[0]>=0&&v[0]<=300) MEDALLON=(u32)v[0]; }      // segundos por medallon, opcional
        else if(ieqn(s,"final",5)){ nume(s+5,v); if(v[0]>0&&v[0]<200){ PIEZA_FINAL=(u32)v[0]; f|=16; } }
        while(*s&&*s!='\n') s++; while(*s=='\n'||*s=='\r') s++;
    }
    freeB(b); if(ENEMIGOS+JEFESX>255) JEFESX=0; return f==31;
}
// ---------- lista de mapas agregados: mercenario\\mapas\\<carpeta> con mapa.ini, st4\\r400.udas, foto.png y nombre.png ----------
struct Mapa{ char dir[64]; char nombre[48]; char nom[2][48]; u32 orden; }; enum { MAXMAPAS=60 };
static Mapa g_mapas[MAXMAPAS]; static int g_nMapas=0,g_pick=-1,g_pag=0; static bool g_selector=false;   // elegido (-1 = original), pagina del menu
static int paginas(){ return comp()?1:1+(g_nMapas+3)/4; }
static void leerMapas(){
    static bool ya=false; if(ya) return; ya=true; if(!g_aj.mapas&&!g_pr.pil){ logs("added maps: turned off in the launcher"); return; }
    char p[600]; join(p,g_dir,"mercenario\\mapas\\*"); static u32 fd[100]; void* h=FindFirstFileA(p,fd); if(h==(void*)-1) return;
    do{ const char* d=(const char*)fd+44; if(!(fd[0]&0x10)||d[0]=='.'||d[0]=='_'||oculto('m',d)||slen(d)>60||g_nMapas>=MAXMAPAS) continue;
        Mapa& q=g_mapas[g_nMapas]; join(g_mapaDir,d,""); mapaPath(p,"st4\\r400.udas"); if(!exists(p)) continue; mapaPath(p,"mapa.ini"); u32 n=0; u8* b=readAll(p,&n); if(!b) continue; b[n]=0;
        join(q.dir,d,""); join(q.nombre,d,""); q.nom[0][0]=q.nom[1][0]=0; q.orden=1000;
        for(const char* s=(const char*)b;*s;){ if(ieqn(s,"orden",5)){ int v; nume(s+5,&v); if(v>=0) q.orden=(u32)v; } else if(ieqn(s,"nombre",6)){ int en=ieqn(s+6,"_en",3)?1:0; const char* t=s+(en?9:6); while(*t==' '||*t=='\t') t++; if(*t=='='){ t++; while(*t==' ') t++; u32 z=0; while(*t&&*t!='\r'&&*t!='\n'&&z<47) q.nom[en][z++]=*t++; while(z&&(q.nom[en][z-1]==' '||((u8)q.nom[en][z-1]&0xC0)==0xC0)) z--; q.nom[en][z]=0; } } while(*s&&*s!='\n') s++; while(*s=='\n'||*s=='\r') s++; }
        if(!q.nom[0][0]) join(q.nom[0],q.nom[1][0]?q.nom[1]:"",""); if(!q.nom[0][0]){ u32 z=0; for(;d[z]&&z<47;z++) q.nom[0][z]=d[z]; q.nom[0][z]=0; } if(!q.nom[1][0]) join(q.nom[1],q.nom[0],""); freeB(b); g_nMapas++;
    }while(FindNextFileA(h,fd));
    FindClose(h); g_mapaDir[0]=0;
    for(int i=1;i<g_nMapas;i++) for(int j=i;j>0&&g_mapas[j].orden<g_mapas[j-1].orden;j--){ Mapa t; memcpy(&t,&g_mapas[j],sizeof t); memcpy(&g_mapas[j],&g_mapas[j-1],sizeof t); memcpy(&g_mapas[j-1],&t,sizeof t); }
    logx("added maps: ",(u32)g_nMapas); for(int i=0;i<g_nMapas;i++) logs(g_mapas[i].dir);
}
static bool mapaRuta(const char* in,char* out){
    int n=(int)slen(in),a=-1,b=-1; for(int i=n-1;i>=0;i--) if(in[i]=='/'||in[i]=='\\'){ if(a<0) a=i; else { b=i; break; } }
    if(a<0||n-a>40||a-b>20) return false;
    char r[80]; u32 k=0; for(int i=b+1;i<n;i++) r[k++]=in[i]=='/'?'\\':(char)low((u8)in[i]); r[k]=0;
    if(!ieqn(r,"st4\\r400",8)&&!ieq(r,"etc\\omake01.esl")) return false;
    char p[600],q[600];
    // El bosque del comienzo viene partido: el juego carga sus piezas de a poco, de st1\\r100_00.dat al _04, y las pide con el numero de sala del pueblo.
    // Se le dan las del juego instalado
    if(r[8]=='_'){ u32 z=PAQ_ZONA&0xFFF; const char* X="0123456789abcdef"; char t[40]="..\\BIO4\\St0\\r000"; t[10]=X[z>>8&15]; t[13]=X[z>>8&15]; t[14]=X[z>>4&15]; t[15]=X[z&15]; join(p,g_dir,t); join(p+slen(p),r+8,""); join(q,p,".lfs"); if(!exists(p)&&!exists(q)) return false; join(out,p,""); return true; }
    mapaPath(p,r); join(q,p,"");
    u32 m=slen(q); if(ends(q,m,".das")) join(q+m-4,".udas","");
    if(!exists(q)||slen(p)>240) return false; if((ieq(r,"st4\\r400.das")||ieq(r,"st4\\r400.udas"))&&preparado(out,q,g_mapaDir,ieq(r,"st4\\r400.das")?"\\st4\\r400.das":"\\st4\\r400.udas")) return true; join(out,p,""); return true;
}
// Los aldeanos tienen dos reglas hechas para el pueblo (sala 0x400): si el jugador esta a mas de 6 m de altura creen que subio a la torre y se
// quedan esperando abajo, y no trepan escalones. En un mapa agregado se apagan cambiando el numero de sala con el que comparan.
static bool write(u32 a,const void* s,u32 n);
static void reglasPueblo(bool si){
    static const u32 L[2]={0x4470D9,0x4556F9}; static const u8 F[6]={0x80,0xB9,0xAC,0x4F,0,0}; u8 v=si?0:0xFF;
    for(int i=0;i<2;i++){ u8* p=(u8*)(L[i]+g_delta); bool ok=p[6]==0||p[6]==0xFF; for(int k=0;k<6;k++) if(p[k]!=F[k]) ok=false; if(!ok){ logs("map: unexpected village rule"); continue; } if(p[6]!=v) write((u32)(p+6),&v,1); }
}
extern "C" void __cdecl hk_mapaElegido(u32 v){
    // mercenario\\mapas\\activo.txt dice que mapa ocupa el lugar del pueblo
    u8* G=*(u8**)a_pG; char p[600]; bool era=g_mapa; g_mapa=false; g_mapaDir[0]=0;
    if((*(u32*)(G+0x54)&0x40000000)&&*(u16*)(G+0x4FAC)==0x400){
        if(g_pick>=0&&g_pick<g_nMapas) join(g_mapaDir,g_mapas[g_pick].dir,"");
        if(g_mapaDir[0]){ mapaPath(p,"st4\\r400.udas"); g_mapa=exists(p); if(!g_mapa) logs("map: its file is missing"); }
        if(g_mapa){ mapaPath(p,"mapa.ini"); if(!leerMapa(p)){ g_mapa=false; logs("map: mapa.ini is missing or has an error"); } }
    }
    if(g_mapa){ for(int i=0;i<3;i++) *(float*)(G+0x4FD0+4*i)=SALIDA[i]; *(float*)(G+0x4FDC)=g_giro; logs("map:"); logs(g_mapaDir); }
    else if(era) logs("map: original");
    reglasPueblo(!g_mapa);
    ((void(__cdecl*)(u32))a_mapaElegido)(v);
}
// el juego pide el paquete de texturas 0x44000000|sala: va ese (relojes de tiempo) y tambien el de la zona de la historia
u32 a_paqPide,a_paqListo;
extern "C" void __cdecl hk_paqPide(u32 id,u32 x){ ((void(__cdecl*)(u32,u32))a_paqPide)(id,x); if(g_mapa&&id==0x44000400) ((void(__cdecl*)(u32,u32))a_paqPide)(PAQ_ZONA,x); }
extern "C" int __cdecl hk_paqListo(u32 id){ int r=((int(__cdecl*)(u32))a_paqListo)(id); return r&&g_mapa&&id==0x44000400?((int(__cdecl*)(u32))a_paqListo)(PAQ_ZONA):r; }
// arranque.txt: lo que el codigo de la historia acomodaba al entrar a la zona, ya grabado. Solo cambia piezas del escenario:
//   v pieza 0/1 (a la vista) | a evento 0/1 | fs/fe pieza sacar poner (banderas) | ps/pe pieza desplazamiento =/+ valor | w pieza modelo textura (agua) | d hoja hoja (puerta doble)
static const char* numf(const char* s,float* f){ while(*s==' ') s++; bool g=*s=='-'; if(g) s++; float v=0,d=1; while(*s>='0'&&*s<='9') v=v*10+(float)(*s++-'0'); if(*s=='.'){ s++; while(*s>='0'&&*s<='9'){ d/=10; v+=(float)(*s++-'0')*d; } } *f=g?-v:v; return s; }
static u8* piezaS(int i){ u32* t=*(u32**)(0xC69390+g_delta); return t&&i>=0&&i<250?(u8*)t[i]:0; }
static u8* piezaE(int i){ u32 o=0; if(i<0||i>255) return 0; return ((u32(__cdecl*)(u32,u32*,u32))(0x4043EF+g_delta))((u32)i,&o,1)?(u8*)o:0; }
// reflejos del arranque: a estas piezas se les pinta encima una imagen que arma un efecto de la zona. Si el efecto no llego a armarla, el juego usa
// en su lugar la primera textura que tiene (las letras de los carteles) y tapa paredes y piso: mientras no haya imagen, la pieza va sin reflejo
static struct Reflejo{ int pieza; const u32* ref; u8 puesto; } g_refl[32]; static int g_nRefl=0; static u32 g_reflT=0;
static void reflejos(){
    if(!g_nRefl) return; g_reflT++;
    for(int i=0;i<g_nRefl;i++){
        Reflejo& r=g_refl[i]; u8* e=piezaS(r.pieza); u8* mt=e?*(u8**)(e+0x15C):0; if(!mt) continue; u8 hay=r.ref[2]==0xC8&&r.ref[1]<100&&*(u32*)(0x10C3370+g_delta+12*r.ref[1]); u16* f=(u16*)(mt+0xE8);
        if(hay) *f|=4; else *f&=0xFFFB;
        if(hay!=r.puesto){ r.puesto=hay; if(hay) logx("map: reflection ready on piece ",(u32)r.pieza); }
        else if(!hay&&g_reflT==300) logx("map: no image for the reflection of piece ",(u32)r.pieza);
    }
}
#include "abren.h"
#include "idioma.h"
static bool esArma(u32 id); static bool esAccesorio(u32 id);
// s item porcentaje: un arma larga adentro de un cofre se ve achicada, para que entre. Se aplica cuando el juego le pone el modelo al item
static u8 g_chico[128]; u32 a_ponModelo;
extern "C" u32 __cdecl hk_ponModelo(u8* it,u8* m){
    u32 r=((u32(__cdecl*)(u8*,u8*))a_ponModelo)(it,m); if(!g_mapa||!it||!m||it[0x35]!=3||!(it[0x36]&0x80)) return r;
    u8 k=g_chico[it[0x36]&0x7F]; if(k&&esArma(*(u16*)(it+0x78))){ float* s=(float*)(m+0xAC); s[0]=s[1]=s[2]=(float)k/100.0f; } return r;
}
// c zona lugar item: algo que se abre. Se registra igual que en la historia, pero sin mover la camara; el item puede faltar (-1)
extern "C" bool __cdecl abrible(int sala,int at,int ita){
    int n=0; const u32 N=sizeof(ABREN)/sizeof(ABREN[0]); u32 i=0; while(i<N&&!(ABREN[i].sala==sala&&ABREN[i].at==at)) i++;
    if(i==N) return false; while((int)i-n>0&&ABREN[i-n-1].sala==sala) n++;
    u8* a=((u8*(__cdecl*)(u32))(0x401D84+g_delta))((u32)at); if(!a) return false;      // el lugar no esta en el mapa
    if(ita>=0){ u8* b=((u8*(__cdecl*)(u32))(0x401D84+g_delta))(0x80|(u32)ita); if(!b||b[0x35]!=3) ita=-1; }
    u8* r=((u8*(__thiscall*)(void*,u32))(0x40ADB7+g_delta))((void*)(0xC63CD4+g_delta),*(u16*)(*(u8**)a_pG+0x4FAC)); if(!r) return false;
    u32 flag=24+(u32)n; if(flag>31) return false; *(u32*)(r+4)&=~(0x80000000u>>flag);     // cada partida arranca cerrado
    u32 d=ABREN[i].dato; if(d>=0x400000) d+=g_delta;
    ((void(__cdecl*)(u32,int,u32,int,u32,u32,u32,u32))(0x403238+g_delta))((u32)at,ita<0?-1:(0x80|ita),flag,-1,ABREN[i].abre+g_delta,ABREN[i].abierto+g_delta,d,ABREN[i].esconde);
    return true;
}
static void arranque(u8* sala){
    g_nRefl=0; g_reflT=0; memset(g_chico,0,sizeof g_chico);
    char p[600]; mapaPath(p,"arranque.txt"); u32 n=0; u8* b=readAll(p,&n); if(!b) return; b[n]=0; u32 hechos=0,no=0; static u32 REF[4]; static u8 DESC[4][8]; int nRef=0;
    for(const char* s=(const char*)b;*s;){
        char c=s[0],c2=s[1]; const char* q=s+1; int v[4]={0,0,0,0}; bool ok=false;
        if(c=='v'){ q=nume(nume(q,v),v+1); if(piezaS(v[0])){ ((void(__cdecl*)(int,int))(0x407BE4+g_delta))(v[0],v[1]&1); ok=true; } }
        else if(c=='a'){ q=nume(nume(q,v),v+1); ((void(__cdecl*)(int,int))(0x40275C+g_delta))(v[0],v[1]&1); ok=true; }
        else if(c=='w'){ q=nume(nume(nume(q,v),v+1),v+2); u8* e=piezaE(v[0]); u32 t=*(u32*)sala; if(e&&(u32)v[1]<t&&(u32)v[2]<t){ ((void(__thiscall*)(void*,u8*,u8*,int,int))(0x40B131+g_delta))(e,sala+*(u32*)(sala+16+4*v[1]),sala+*(u32*)(sala+16+4*v[2]),0,0); ok=true; } }
        else if(c=='d'){ q=nume(nume(q,v),v+1); u8 *x=piezaE(v[0]),*y=piezaE(v[1]); if(x&&y){ ((void(__thiscall*)(void*,void*))(0x40C88D+g_delta))(x,y); ok=true; } }
        else if((c=='f'||c=='p')&&(c2=='s'||c2=='e')){
            q=nume(s+2,v); u8* e=c2=='s'?piezaS(v[0]):piezaE(v[0]);
            if(e&&c=='f'){ nume(nume(q,v+1),v+2); u32* f=(u32*)(e+4); *f=(*f&~(u32)v[1])|(u32)v[2]; ok=true; }
            if(e&&c=='p'){ q=nume(q,v+1); while(*q==' ') q++; char m=*q++; float f; numf(q,&f); if(v[1]>=0x94&&v[1]<0xAC){ float* d=(float*)(e+v[1]); *d=m=='+'?*d+f:f; ok=true; } }
        }
        // agua que refleja lo de atras (t crea la textura, T la ajusta, e la pinta, r x y se la ponen a la pieza), E efecto de ambiente, b/m un byte de la
        // pieza o de su material, g limite de efectos
        else if(c=='t'){ nume(q,v); if(v[0]==nRef&&nRef<4&&((int(__cdecl*)(u32*))(0x4036CA+g_delta))(&REF[nRef])&&REF[nRef]){ ((u32*)REF[nRef])[1]=((u32*)REF[nRef])[2]=0; nRef++; ok=true; } }
        else if(c=='T'){ nume(nume(nume(q,v),v+1),v+2); if(v[0]>=0&&v[0]<nRef&&v[1]>=0x2C&&v[1]<=0x34){ *(u32*)(REF[v[0]]+v[1])=(u32)v[2]; ok=true; } }
        else if(c=='e'||c=='E'){
            int k=0,ix=-1,lo=0,a[10]; if(c=='e') q=nume(nume(nume(q,&k),&ix),&lo); for(int i=0;i<10;i++) q=nume(q,&a[i]);
            if(c=='E'||(k>=0&&k<nRef&&ix>=0&&ix<10)){ if(c=='e') a[ix]=*(u16*)(REF[k]+0x2A)|lo; ((void(__cdecl*)(int,int,int,int,int,int,int,int,int,int))(0x4014C9+g_delta))(a[0],a[1],a[2],a[3],a[4],a[5],a[6],a[7],a[8],a[9]); ok=true; }
        }
        else if(c=='r'||c=='x'||c=='y'||c=='m'||c=='b'){
            q=nume(nume(nume(nume(q,v),v+1),v+2),v+3); u8* e=piezaS(v[0]); u8* mt=e?*(u8**)(e+0x15C):0;
            if(c=='b'&&e&&v[1]>=0x100&&v[1]<0x200){ e[v[1]]=(u8)v[2]; ok=true; }
            else if(mt&&c=='m'&&v[1]>=0&&v[1]<0x100){ mt[v[1]]=(u8)v[2]; ok=true; }
            else if(mt&&c=='x'){ ((void(__thiscall*)(void*,u32))(0x406BEA+g_delta))(mt,(u32)v[1]); ok=true; }
            else if(mt&&c=='y'){ ((void(__thiscall*)(void*,u32))(0x406DCF+g_delta))(mt,(u32)v[1]); ok=true; }
            else if(mt&&c=='r'&&v[1]>=0&&v[1]<nRef){ u8* d=DESC[v[1]]; *(u16*)d=(u16)v[2]; d[4]=(u8)v[3]; d[5]=*(u8*)(REF[v[1]]+0x28); ((void(__thiscall*)(void*,void*))(0x405786+g_delta))(mt,d); ok=true;
                if(g_nRefl<32){ Reflejo& z=g_refl[g_nRefl++]; z.pieza=v[0]; z.ref=(const u32*)REF[v[1]]; z.puesto=0; *(u16*)(mt+0xE8)&=0xFFFB; } }
        }
        // k cual pieza capa x y z rx ry rz: pared suelta (0 jugador, 1 enemigos) | o modelo textura x y z rx ry rz banderas: objeto que ponia el codigo
        else if(c=='k'||c=='o'){
            float f[6]; q=nume(nume(q,v),v+1); if(c=='k') q=nume(q,v+2); for(int i=0;i<6;i++) q=numf(q,&f[i]); u32 t=*(u32*)sala; u32* of=(u32*)(sala+16);
            if(c=='k'&&v[1]>=0&&(u32)v[1]<t&&v[2]>=0&&v[2]<32) ok=((u32(__thiscall*)(void*,void*,u32,float*,float*,u32))(0x40B3BB+g_delta))((void*)((v[0]?0xBF8AA0:0xBF8A7C)+g_delta),sala+of[v[1]],0,f,f+3,(u32)v[2])!=0;
            if(c=='o'&&v[0]>=0&&(u32)v[0]<t&&v[1]>=0&&(u32)v[1]<t){ nume(q,v+3); u8* e=((u8*(__cdecl*)(u8*,u8*,float*,float*,u32,u32))(0x4019E2+g_delta))(sala+of[v[0]],sala+of[v[1]],f,f+3,0x10,1); if(e){ *(u32*)(e+4)|=(u32)v[3]; ok=true; } }
        }
        else if(c=='s'){ nume(nume(q,v),v+1); if(v[0]>=0&&v[0]<128&&v[1]>=20&&v[1]<=100){ g_chico[v[0]]=(u8)v[1]; ok=true; } }
        else if(c=='c'){ nume(nume(nume(q,v),v+1),v+2); ok=abrible(v[0],v[1],v[2]); if(ok) logx("map: this spot can be opened ",(u32)v[1]); }
        else if(c=='g'){ nume(q,v); ((void(__cdecl*)(u32))(0x40A61E+g_delta))((u32)v[0]); ok=true; }
        if(ok) hechos++; else no++;
        while(*s&&*s!='\n') s++; while(*s=='\n'||*s=='\r') s++;
    }
    freeB(b); logx("map: pieces placed ",hechos); if(no) logx("map: missing pieces ",no);
}
// ---------- medallones azules: cada uno que se rompe suma tiempo ----------
static u8 g_med[64];                                    // 0 no visto, 1 entero, 2 roto
u32 a_reloj;
static void darTiempo(u32 seg){                        // el cartel de arriba y, aparte, los segundos que el juego suma al contador
    ((void(__cdecl*)(u32))a_reloj)(seg); *(u16*)(*(u8**)a_pG+0x4F82)+=(u16)seg; }
static void medallones(){
    u8* T=(u8*)(0xC55110+g_delta);                      // objetos de la zona: en uso, ficha, objeto
    for(int i=0;i<64;i++){
        u32* t=(u32*)(T+12*i); if(g_med[i]==2) continue;
        bool es=t[0]==1&&t[1]&&*(u16*)t[1]==0x1A&&t[2]; if(!es) continue;
        u8* e=(u8*)t[2]; bool vive=(*(u32*)(e+4)&0x201)==1&&e[0x100]==0x5C&&*(short*)(e+0x324)>0;
        if(vive) g_med[i]=1;
        else if(g_med[i]==1){                           // el mismo aviso que al agarrar un reloj: suma los segundos y suena
            g_med[i]=2; if(!carrera()&&!aguante()) darTiempo(g_aj.medallon>=0?(u32)g_aj.medallon:MEDALLON); ((void(__cdecl*)(int,int,int,int,int,int))(0x40ADD0+g_delta))(0,0x40,0,0,0,0); logx("map: medallion broken ",(u32)i);
        }
    }
}
// ---------- enemigos que se quedan parados ----------
// La orden de ir hasta el jugador se cumple al llegar a donde estaba en ese momento; si ya se fue, se quedan ahi hasta oirlo. Se les renueva, y al
// que no se mueve hace rato lejos y sin verlo se lo saca para que su lugar lo ocupe otro.
static struct Vig{ float x,z; u8 quieto,espera,muerto; u16 perdido; } g_vig[256]; static u32 g_reord,g_sacados; static float g_pisoMin;
static float d2(float a,float b,const float* p){ a-=p[0]; b-=p[2]; return a*a+b*b; }
static u32 g_muertos;
// Cada renglon de la lista tiene una marca (2) de "este ya esta puesto", que el juego borra cuando el enemigo se va por las suyas. Al sacarlo a mano
// quedaba puesta y ese renglon no servia mas: despues de un rato no quedaba ninguno
static u8* renglon(u32 i){ return *(u8**)a_pG+0x5410+32*i; }
static bool libre(u32 i){                              // se puede usar el renglon? si la marca quedo colgada, se la saca
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta); if(!base||!paso) n=0;
    for(u32 k=0;k<n;k++){ const u8* e=base+k*paso; if((*(u32*)(e+4)&0x201)==1&&e[0x3A0]==(u8)i) return false; }
    *renglon(i)&=0xFD; return true;
}
// Algunas muertes traen su propia toma de camara. En la historia despues viene una escena que la corta; aca quedaba clavada en el cuerpo para siempre
static bool sueltaCamara(const u8* e){
    u32* c=(u32*)(0xC6CA50+g_delta); bool s=false; for(int k=0;k<3;k++) if(c[4+k]==(u32)e){ ((void(__thiscall*)(void*,u32,const u8*))(0x40A9E8+g_delta))(c,c[1+k],e); s=true; } return s; }
static void sacar(u8* e,Vig& v,const char* por){
    if(sueltaCamara(e)) logs("map: the camera was on an enemy that left");
    if(g_sacados++<40){ logx(por,*(u32*)(e+0xFC)); }
    u8 i=e[0x3A0]; ((void(__thiscall*)(void*,void*))(0x4012CB+g_delta))((void*)(0xBFCB04+g_delta),e); if(i<filas()) *renglon(i)&=0xFD; v.quieto=v.muerto=0; v.perdido=0; v.espera=4;
}
// ---------- enemigos de la historia ----------
// No comparten codigo con los ganados: no reciben ordenes, no suman al contador del juego ni avisan cuando mueren. Eso lo hace el mod
struct Grande{ u8 id,juntos,clase; }; static const Grande GRANDES[]={{0x2B,1,8},{0x2C,1,8},{0x35,1,8},{0x36,2,5},{0x39,1,8},{0x32,1,8},{0x22,20,0},{0x2D,20,0},{0x3C,20,0},{0x25,20,0}};      // gigante, Verdugo, Mendez, regenerador y doncella, Krauser mutado, U3, colmillos, novistadores, armaduras, plagas
static const Grande* grande(u8 id){ for(const Grande& g:GRANDES) if(g.id==id) return &g; return 0; }
// U3 y las plagas tambien los crea el juego por su cuenta, como parte de otro enemigo: esos no son de la lista y no se tocan
static const Grande* grandeDe(const u8* e){ u8 id=e[0x100]; const Grande* g=grande(id); if(g&&(id==0x25||id==0x32)&&(e[0x3A0]>=filas()||renglon(e[0x3A0])[1]!=id)) return 0; return g; }
static u8 g_gran[256],g_granR[256]; static void muerteGrande(const u8* e,u32 clase);       // 1 vivo, 2 en adelante: medios segundos con la vida en cero, 255 ya contado
static u32 vivosGrandes(u8 id){                        // id 0: todos
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta),c=0; if(!base||!paso) return 0; if(n>256) n=256;
    for(u32 i=0;i<n;i++){ const u8* e=base+i*paso; if((*(u32*)(e+4)&0x201)==1&&(id?e[0x100]==id:grandeDe(e)!=0)&&(id||g_gran[i]!=255)) c++; } return c; }
static bool pegado(const Grande* g,float x,float z){       // ya hay uno de estos parado ahi? Naciendo en el mismo lugar quedan metidos uno adentro del otro
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta); if(!base||!paso) return false; if(n>256) n=256;
    for(u32 i=0;i<n;i++){ const u8* e=base+i*paso; const Grande* o=(*(u32*)(e+4)&0x201)==1?grandeDe(e):0; if(!o) continue; float r=g->juntos<20||o->juntos<20?6000.f:1500.f; if(d2(x,z,(const float*)(e+0x94))<r*r) return true; } return false; }
// Los dos estan hechos para su sala de la historia, que es la que les va diciendo cuando cambiar.
// U3: hasta la ultima forma el juego no deja que la vida le baje de 1. La sala lo pone en la pelea final, con la vida entera y permiso para cambiar de
// forma a la mitad; sin eso no se muere nunca. Es lo mismo que hace el juego (0x508E17), sin llevarlo a su lugar de la isla
// Krauser: cerca de un punto fijo de su sala se queda en guardia esperando el final
// Armaduras: en la historia duermen hasta que se las mira de frente a un paso o se les pega, y si hay una o dos peleando las demas esperan. Aca despiertan
// al nacer, igual que si las hubieran visto, y se esperan recien cuando hay cinco mas cerca del jugador
// Plagas: con el modo 0 nacen dormidas y sin vida, esperando salir de otro enemigo; con el 1 andan sueltas (0x49CE5B). Sueltas se mueren solas a los 30
// segundos, cuando el reloj de +0x790 llega a cero: aca no corre
typedef u32(__cdecl* Espera)(u8*);
extern "C" u32 __cdecl hk_armEspera(u8* e){
    if(!g_mapa) return ((Espera)(0x568EB0+g_delta))(e);
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta),c=0; if(!base||!paso) return 0; if(n>256) n=256;
    for(u32 i=0;i<n;i++){ const u8* o=base+i*paso; if(o!=e&&(*(u32*)(o+4)&0x201)==1&&o[0x100]==0x3C&&*(short*)(o+0x324)>0&&*(float*)(o+0x444)<*(float*)(e+0x444)) c++; }
    return c>=5?((Espera)(0x568EB0+g_delta))(e):0; }
static void ajustaGrande(u8* e){
    u32& f=*(u32*)(e+0x408); if(e[0xFC]!=1) return;
    if(e[0x100]==0x25){ *(float*)(e+0x790)=900.f; return; }
    if(e[0x100]==0x3C){ if(!(f&0x480)){ static u32 k=0; if(k++<8) logs("map: armor awake"); f|=0x80; } return; }
    if(e[0x100]==0x32&&!(f&0x100000)){
        short tope=*(short*)(e+0x326); if(tope<100) *(short*)(e+0x326)=tope=4500; if(e[0xD9B]==0) e[0xD9B]=1; *(short*)(e+0x324)=tope; f|=0x100000;
        void* cara=*(void**)(e+0xD2C); if(cara){ f|=0x40000; ((void(__thiscall*)(void*))(0x405E98+g_delta))(cara); } logx("map: U3 ready for the final fight, health ",(u32)tope); }
    if(e[0x100]==0x39){ f&=~0x20000u; if(e[0xFD]==0x26) *(u32*)(e+0xFC)=0x401; }
}
// Una plaga muerta no desaparece: el juego la deja dormida, y el garrador y los ganados toman cualquiera que este asi para llevarla encima (0x44B1B0).
// Si se la saca mientras otro la tiene anotada, el juego se cierra cuando la va a buscar
static bool enUso(const u8* e){
    if(*(const u16*)(e+0xFC)!=1&&(*(const u32*)(e+0x664)||*(const u32*)(e+0x798))) return true;      // dormida se sabe por los demas: esas marcas pueden quedar viejas
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta); if(!base||!paso) return true; if(n>256) n=256;
    for(u32 i=0;i<n;i++){ const u8* o=base+i*paso; if(o==e||(*(u32*)(o+4)&0x201)!=1) continue; for(u32 k=0x400;k+4<=paso;k+=4) if(*(const u32*)(o+k)==(u32)e) return true; }
    return false; }
static void vigilaGrande(u8* e,u32 i,const Grande* g,Vig& v,const float* yo){
    u8& k=g_gran[i]; if(k&&g_granR[i]!=e[0x3A0]) k=0; if(!k){ k=1; g_granR[i]=e[0x3A0]; v.quieto=v.muerto=0; v.x=v.z=0; logx("map: story enemy, type ",g->id); }
    ajustaGrande(e); const float* p=(const float*)(e+0x94); bool caido=p[1]<g_pisoMin-4000.f;
    if(k==255&&*(short*)(e+0x324)>0){ v.muerto=0; return; }      // ya se conto: aunque le vuelva la vida un momento, no suma dos veces
    if(k==255&&g->id==0x25){ if(v.muerto<250) v.muerto++; if((*(u16*)(e+0xFC)==1||v.muerto>=30)&&!enUso(e)) sacar(e,v,"map: large body removed, state "),k=0; return; }      // dormida y sin dueno: se va enseguida
    if(k==255){ if(v.muerto>=10&&sueltaCamara(e)) logs("map: camera back on the player"); if(++v.muerto>=(g_muertos>6?16:30)) sacar(e,v,"map: large body removed, state "),k=0; return; }      // 15 segundos para que termine de morir
    if(*(short*)(e+0x324)<=0){ bool fin=!(*(u32*)(e+0x3CC)&0x20); if(++k>=(fin?2:9)){ k=255; v.muerto=0; muerteGrande(e,g->clase); } return; } k=1;      // el gigante arrodillado puede quedar en cero un momento
    if(caido&&(g->id!=0x25||!enUso(e))){ sacar(e,v,"map: enemy fell out of the map, state "); k=0; return; }
    if(d2(v.x,v.z,p)<200.f*200.f){ if(v.quieto<250) v.quieto++; } else v.quieto=0; v.x=p[0]; v.z=p[2];
    if(v.quieto>=120&&d2(p[0],p[2],yo)>15000.f*15000.f){ sacar(e,v,"map: enemy stuck, state "); k=0; } }      // un minuto clavado lejos: su lugar lo ocupa otro
// La muerte de U3 lo lleva al lugar de la isla donde termina esa pelea y le pone la camara encima. En los mapas agregados cae donde esta y la camara no se toca
static float g_u3Giro; static u8* g_u3;
extern "C" void __fastcall hk_u3Lugar(u8* e,void*,const float* p){ g_u3=e; g_u3Giro=*(float*)(e+0xA4); if(!g_mapa) ((void(__thiscall*)(void*,const float*))(0x401C4E+g_delta))(e,p); }
extern "C" void __fastcall hk_u3Giro(void* c,void*){ if(g_mapa&&g_u3) *(float*)(g_u3+0xA4)=g_u3Giro; ((void(__thiscall*)(void*))(0x4046AB+g_delta))(c); }
extern "C" void __cdecl hk_u3Muere(u8* e,u32 a,u32 b,u32 c,u32 d,u32 f,float g,u32 h){
    ((void(__cdecl*)(u8*,u32,u32,u32,u32,u32,float,u32))(0x40B163+g_delta))(e,a,b,c,d,f,g,h); if(g_mapa&&sueltaCamara(e)) logs("map: U3 falls without moving the camera"); }
static void vigilar(const float* yo){                   // dos veces por segundo
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta); if(!base||!paso) return; if(n>256) n=256;
    for(u32 i=0;i<n;i++){
        u8* e=base+i*paso; Vig& v=g_vig[i]; const Grande* gr=(*(u32*)(e+4)&0x201)==1?grandeDe(e):0; if(gr){ vigilaGrande(e,i,gr,v,yo); continue; } g_gran[i]=0;
        if((*(u32*)(e+4)&0x201)!=1||e[0x100]<0x10||e[0x100]>0x20||e[0x100]==0x18){ v.quieto=v.espera=v.muerto=0; v.perdido=0; continue; }
        const float* p=(const float*)(e+0x94);
        // un cuerpo que nunca termina de irse sigue contando como vivo: a los 20 segundos se lo saca
        if(*(short*)(e+0x324)<=0){ v.quieto=v.espera=0; v.perdido=0; if(++v.muerto>=(g_muertos>6?20:40)) sacar(e,v,"map: body that would not go away, state "); continue; }
        v.muerto=0;
        float mov=d2(v.x,v.z,p),d=d2(p[0],p[2],yo),alto=p[1]-yo[1]; if(alto<0) alto=-alto; v.x=p[0]; v.z=p[2];
        if(p[1]<g_pisoMin-4000.f){ sacar(e,v,"map: enemy fell out of the map, state "); continue; }
        if(mov<200.f*200.f){ if(v.quieto<250) v.quieto++; } else v.quieto=0;
        bool ve=*(u32*)(e+0x4B0)&1,aparte=d>7000.f*7000.f||alto>2500.f; u32 orden=*(u32*)(e+0x710);
        if(ve||!aparte) v.perdido=0; else if(v.perdido<60000) v.perdido++;
        if(v.espera){ v.espera--; continue; }
        if(!ve&&((v.quieto>=40&&d>15000.f*15000.f)||(v.quieto>=90&&aparte))){ sacar(e,v,"map: enemy stuck, state "); continue; }   // 20 segundos clavado lejos, 45 si esta cerca
        if(v.perdido>=240){ sacar(e,v,"map: enemy that never arrives, state "); continue; }     // 2 minutos dando vueltas sin encontrar al jugador
        bool va=orden==0xF&&d2(*(float*)(e+0x48C),*(float*)(e+0x494),yo)>4000.f*4000.f;     // va hacia un lugar viejo
        bool parado=orden==0&&d>3000.f*3000.f&&v.quieto>=(ve?6:3);
        bool lejos=orden==0&&!ve&&d>10000.f*10000.f;
        if(!va&&!parado&&!lejos) continue;
        ((void(__thiscall*)(void*,const void*,u32))(*(u32**)e)[0x10])(e,yo,0xF); v.espera=4;
        if(parado&&g_reord++<12) logx("map: enemy was standing still, state ",*(u32*)(e+0xFC));
    }
}
// si el cupo esta lleno y hace un minuto que no nace nadie, se anota quien lo ocupa
static void cat(char* o,u32 v);
static void catf(char* o,float f){ int v=(int)f; if(v<0){ join(o+slen(o),"-",""); v=-v; } cat(o,(u32)v); }
// el cuerpo de un muerto cuenta como vivo hasta que desaparece, y en algunas zonas tarda: no ocupa lugar en el cupo
static u32 cuerpos(){
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta),r=0; if(!base||!paso) return 0; if(n>256) n=256;
    for(u32 i=0;i<n;i++){ const u8* e=base+i*paso; if((*(u32*)(e+4)&0x201)==1&&e[0x100]>=0x10&&e[0x100]<=0x20&&(*(u32*)(e+0x3CC)&0x20)&&*(short*)(e+0x324)<=0) r++; }
    return r;
}
static u32 g_lleno,g_listas;
static void quienOcupa(){
    if(++g_lleno<120) return; g_lleno=0; if(g_listas++>=4) return; logs("map: enemy limit full for a minute. Type, health, state and position of each one:");
    u8* base=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),paso=*(u32*)(0xBFCB10+g_delta); if(!base||!paso) return; if(n>256) n=256;
    for(u32 i=0;i<n;i++){ const u8* e=base+i*paso; if((*(u32*)(e+4)&0x201)!=1||e[0x100]<0x10||e[0x100]>0x20) continue; const float* p=(const float*)(e+0x94); char b[120]; b[0]=0;
        cat(b,e[0x100]); join(b+slen(b)," ",""); catf(b,(float)*(short*)(e+0x324)); join(b+slen(b)," ",""); cat(b,*(u32*)(e+0xFC)); for(int k=0;k<3;k++){ join(b+slen(b)," ",""); catf(b,p[k]); } logs(b); }
}
// ---------- varios tipos de ganados a la vez ----------
// Aldeanos, monjes, soldados y demas comparten codigo, y la funcion que les arma el cuerpo esta en un solo lugar: queda la del ultimo tipo que se
// cargo. Con dos tipos juntos, el otro nacia con el armado equivocado y el juego se cerraba. Antes de usarla se pone la del tipo que nace: el
// arranque de cada tipo hace justamente eso
extern "C" u32 __cdecl cuerpoDe(const u8* e){
    u32* armar=(u32*)(0xC4C8FC+g_delta); u8 id=e[0x100]; static u32 veces=0;
    if(id>=0x10&&id<=0x20) for(int i=0;i<4;i++){       // tipos cargados: +80 numero, +84 archivo, +88 codigo
        const u8* t=(const u8*)(0xC63820+g_delta+0x98*i); if(*(const u16*)(t+0x80)!=id||!*(const u32*)(t+0x84)) continue;
        const u8* c=*(const u8**)(t+0x88); void(__cdecl* ini)()=c?*(void(__cdecl**)())(c+0x34):0; if(!ini) break;
        u32* crear=(u32*)(0xC537E8+g_delta); u32 antes=*armar,cr=*crear; ini(); *crear=cr;
        if(*armar!=antes&&veces++<8) logx("mixed enemies: setting up type ",id);
        break; }
    return *armar;
}
extern "C" __declspec(naked) void st_cuerpo(){ __asm {
    push ecx
    push edx
    push dword ptr [ebp+8]
    call cuerpoDe
    add esp, 4
    pop edx
    pop ecx
    ret
}}
// Entran cuatro tipos de enemigos. Si el mapa ya usa los cuatro y ninguno es jefe, en los modos que lo necesitan un tipo le deja su lugar: sus renglones pasan a
// ser de los otros tres. La lista se lee de nuevo en cada partida
static void cedeLugar(u8* L){
    if(!QUITA||filas()==ENEMIGOS) return; u32 k=0,n=0; for(u32 i=0;i<ENEMIGOS;i++){ u8* r=L+32*i; if(r[1]!=QUITA) continue; for(u32 v=0;v<ENEMIGOS;v++){ u8* o=L+32*(k++%ENEMIGOS); if(o[1]&&o[1]!=QUITA){ memcpy(r+1,o+1,11); n++; break; } } }
    logx("map: enemies that made room for the boss ",n); }
extern "C" void __cdecl hk_mapaIni(){
    if(!g_mapa){ ((void(__cdecl*)())a_mapaIni)(); return; }
    u8* G=*(u8**)a_pG; u8* sala=*(u8**)(G+0x40); u32 t[27]; memset(t,0,sizeof t); logx("map: starting, pieces ",*(u32*)sala);
    if(*(u32*)sala<=PIEZA_FINAL){ logs("map: this is not the expected file"); ((void(__cdecl*)())a_mapaIni)(); return; }
    arranque(sala);
    // en la carrera y el desafio las armas se ganan: en lugar de las del mapa hay un spray
    if(carrera()||desafio()) for(u32 i=0;i<64;i++){ u8* b=((u8*(__cdecl*)(u32))(0x401D84+g_delta))(0x80|i); if(b&&b[0x35]==3&&(esArma(*(u16*)(b+0x78))||esAccesorio(*(u16*)(b+0x78)))){ *(u16*)(b+0x78)=5; *(u16*)(b+0x7C)=0; } }
    memcpy(t,SALIDA,12); *(float*)&t[4]=g_giro; t[7]=(u32)sala+*(u32*)(sala+0x10+4*PIEZA_FINAL); t[8]=0x7530; t[9]=1;
    for(u32 i=0;i<4;i++) t[10+i]=2+i;                  // textos, en el orden que usa el mapa del pueblo
    t[14]=(*(u8**)a_pSys)[0xB]?15:6; for(u32 i=0;i<8;i++) t[15+i]=7+i;
    ((void(__cdecl*)(void*))(0x406DB6+g_delta))(t); g_mapaT=0; g_mapaN=0; g_mapaV=0; g_reord=g_sacados=0; g_lleno=g_listas=0; g_pisoMin=SALIDA[1]; if(JEFESX) logx("map: bosses for the modes that need them ",JEFESX); cedeLugar(G+0x5410); for(u32 i=0;i<filas();i++){ u8* re=G+0x5410+32*i; if(re[1]==0x25&&!re[3]) re[3]=1; if(re[1]==0x39&&re[2]==1){ re[2]=2; re[3]=0; *(short*)(re+8)=(short)(*(short*)(re+8)*7/10); }      // los mapas de la 0.43 llevan al Krauser comun, que no pelea
         float y=((const short*)(G+0x5410+32*i+12))[1]*10.f; if(y<g_pisoMin) g_pisoMin=y; }
    // El juego lee el archivo de cada tipo de enemigo recien cuando nace el primero, y eso frenaba la partida medio segundo por tipo. Sus propios mapas los
    // piden aca, mientras carga; con los agregados se hace igual, con la misma funcion y los que haya en la lista (entran cuatro)
    u8 ids[4]; u32 ni=0; for(u32 i=0;i<filas()&&ni<4;i++){ u8 id=G[0x5410+32*i+1]; if(id<0x10) continue; u32 k=0; while(k<ni&&ids[k]!=id) k++; if(k==ni) ids[ni++]=id; }
    u32 van=0,t0=GetTickCountReal(); for(u32 i=0;i<ni;i++) if(((void*(__cdecl*)(u32,u32,u32))(0x40844F+g_delta))(ids[i],0,0)) van++; logx("map: enemy types loaded ",van<<16|ni); logx("  milliseconds ",GetTickCountReal()-t0);
    memset(g_vig,0,sizeof g_vig); memset(g_gran,0,sizeof g_gran); memset(g_med,0,sizeof g_med); g_reloj=0; g_tiron=0; g_tironT=GetTickCountReal(); { logs("map: ready"); anotaSonidos(); }
}
static bool filaJefe(const u8* r); static bool pideJefe(); static void salioJefe();
// cuantos enemigos a la vez pidio el usuario para este mapa. 0: como viene
static int topeMapa(){
    if(comp()) return COMP[g_cDif].tope;               // en la competencia no cuenta lo del launcher
    char k[4]={'@',0,0,0}; const char* d=g_mapaDir; if(!g_mapa){ u32 s=*(u16*)(*(u8**)a_pG+0x4FAC); if(s!=0x400&&(s<0x402||s>0x404)) return 0; k[1]=(char)(s==0x400?'1':'0'+s-0x400); d=k; }
    for(int i=0;i<g_nMapaE;i++) if(ieq(g_mapaE[i].dir,d)) return g_mapaE[i].n; return g_mapa&&g_aj.aLaVez>0?g_aj.aLaVez:0; }
static void relevoPaso(); static void relevoCero(); static void otrosPaso(){ if(aguante()) aguantePaso(); else if(carrera()||desafio()||topeMapa()) relevoPaso(); }      // los cuatro mapas del juego
static bool hayLugar();
extern "C" void __cdecl hk_mapaPaso(){ Mide _m;
    if(!g_mapa){ ((void(__cdecl*)())a_mapaPaso)(); otrosPaso(); return; }
    reflejos(); u8* G=*(u8**)a_pG; if(*(u32*)(G+0x501C)&0x1000) return;
    medallones(); if(aguante()){ aguantePaso(); return; } if(g_pr.ya&&!g_pr.enemigos) return;
    if(++g_mapaT%30) return;                           // dos veces por segundo, de a uno
    if(*(u8**)(0xC537D4+g_delta)) vigilar((const float*)(*(u8**)(0xC537D4+g_delta)+0x94));
    u32 vivos=((u32(__cdecl*)(u32,u32))(0x406CDF+g_delta))(0x10,0x20)+vivosGrandes(0); u32 tope=topeMapa()?(u32)topeMapa():A_LA_VEZ,muertos=g_muertos=cuerpos(); if(muertos>vivos) muertos=vivos;
    if(vivos-muertos>=tope||vivos>=tope+10){ quienOcupa(); return; } g_lleno=0; if(!hayLugar()) return;
    // La lista da vueltas sin fin: el 0 le dice al juego que no mire si ese ya murio. Si no hay lugar (los cuerpos ocupan cupo un rato) o le
    // toca un punto cerca del jugador, prueba con los siguientes y si no, dentro de medio segundo
    const u8* yo=*(u8**)(0xC537D4+g_delta); static u32 fallos=0;
    // primero los puntos a menos de 40 m, para que no tengan que cruzar todo el mapa
    // En una zona chica puede no haber ninguno a 8 m: se achica la distancia de a poco. Otro piso cuenta como lejos
    static const float R[4]={8000.f,6000.f,4500.f,3000.f}; u32 ocupados=0,fallas=0;
    u32 NF=pideJefe()?filas():ENEMIGOS;                // los jefes de aparte salen solo cuando un reto pide uno
    for(int v=0;v<4;v++) for(u32 k=0,probados=0;k<2*NF&&probados<6;k++){
        u32 i=g_mapaN++%NF; const short* e=(const short*)(G+0x5410+32*i+12);
        if(yo){ float x=e[0]*10.f-*(const float*)(yo+0x94),z=e[2]*10.f-*(const float*)(yo+0x9C); float d=x*x+z*z,h=e[1]*10.f-*(const float*)(yo+0x98); if(h<0) h=-h; if((d<R[v]*R[v]&&(h<2500.f||d<3000.f*3000.f))||(k<NF&&d>40000.f*40000.f)) continue; }
        if(pideJefe()&&k<NF&&!filaJefe(G+0x5410+32*i)) continue;
        const Grande* gr=grande(((const u8*)(G+0x5410+32*i))[1]); if(gr&&gr->juntos<20&&vivosGrandes(gr->id)>=gr->juntos) continue; if(gr&&pegado(gr,e[0]*10.f,e[2]*10.f)) continue;
        if(!libre(i)){ ocupados++; continue; }
        probados++;
        u32 h[3]={0,0,0};                              // como los mapas originales: lo crea y le ordena ir hasta donde esta el jugador
        if((u8)((u32(__thiscall*)(void*,int,int,int,int,int))(0x40D12A+g_delta))(h,(int)i,-1,1,0,1)==1&&h[0]&&(*(u32*)(h[0]+4)&0x201)==1){
            if(filaJefe(G+0x5410+32*i)) salioJefe();
            if(yo) ((void(__thiscall*)(void*,const void*,u32))(0x40CFD6+g_delta))(h,yo+0x94,0xF);
            if(!(++g_mapaV%25)||g_mapaV==1) logx("map: enemies so far ",g_mapaV); fallos=0; return; }
        fallas++;
    }
    if(++fallos==20) logx("map: no room for more enemies for 10 seconds, alive ",vivos),logx("  slots in use ",ocupados),logx("  refused by the game ",fallas);
}
u32 a_paso2,a_paso3,a_paso4;                           // los otros tres mapas originales: castillo, isla y Waterworld
extern "C" void __cdecl hk_paso2(){ ((void(__cdecl*)())a_paso2)(); otrosPaso(); }
extern "C" void __cdecl hk_paso3(){ ((void(__cdecl*)())a_paso3)(); otrosPaso(); }
extern "C" void __cdecl hk_paso4(){ ((void(__cdecl*)())a_paso4)(); otrosPaso(); }
extern "C" void* __cdecl hk_open(const char* path,u32 a,u32 b,u32 c,u32 d,u32 e,u32 f){
    char p[720]; if(path) anotaArchivo(path);
    if(path){ u32 n=slen(path); for(int i=(int)n-1;i>=0&&path[i]!='/'&&path[i]!='\\';i--) if(n<240&&i>0&&ieqn(path+i,"4300f0",6)){ join(p,path,""); if(ieqn(path+i+6,"fe",2)) memcpy(p+i,"01000000",8); else p[i+4]='0'; SetLastError(0); return ((Open)a_open)(p,a,b,c,d,e,f); } }
    if(path&&g_crudo){ SetLastError(0); return ((Open)a_open)(path,a,b,c,d,e,f); }
    if(path&&g_mapa&&mapaRuta(path,p)){ logs("map file:"); logs(p+slen(g_dir)); SetLastError(0); return ((Open)a_open)(p,a,b,c,d,e,f); }
    if(path&&playing()&&redirect(path,p)){ logs("custom file:"); logs(p+slen(g_dir)); SetLastError(0); return ((Open)a_open)(p,a,b,c,d,e,f); }
    if(path&&(*(u32*)(*(u8**)a_pG+0x54)&0x40000000)&&maletinRuta(path,p)){ logs("case: pieces from the installed game"); SetLastError(0); return ((Open)a_open)(p,a,b,c,d,e,f); }
    if(path&&g_custom) SetLastError(0);                // el juego mira el codigo de error despues de abrir
    return ((Open)a_open)(path,a,b,c,d,e,f);
}

static volatile u32 g_startAt=0; static u8 g_seen[256];
// ---------- arsenal ----------
typedef int(__cdecl* PutInCase)(u32,u32,u32);
typedef int(__thiscall* Item1)(void*,u32);
typedef int(__thiscall* Item2)(void*,u32,u32);
typedef u32(__cdecl* MaxAmmo)(u32,u32);
typedef void(__cdecl* ItemInfo)(u32,void*);
// pone un objeto en la casilla pedida (maletin de 10 x 6). El juego guarda el centro de la pieza, en medias casillas
static u32 g_ocupa[6];
static u8* ubicar(void* self,const Item& t){
    if(t.x>=10||t.y>=6) return 0;
    const u8* p=(const u8*)(0xC0A1B8+g_delta); while(*(const u16*)p!=t.id){ if(*(const u16*)p==0xFFFF) return 0; p+=0x58; }
    u32 w=p[4],h=p[5]; if(t.g&1){ u32 k=w; w=h; h=k; } if(t.x+w>10||t.y+h>6) return 0;
    u32 m=((1u<<w)-1)<<t.x; for(u32 i=0;i<h;i++) if(g_ocupa[t.y+i]&m){ logx("spot taken, the game will place it: ",t.id); return 0; }
    ((Item2)a_itemGet)(self,t.id,t.num); u8* it=*(u8**)((u8*)self+0x18); if(!it||*(u16*)it!=t.id) return 0;
    for(u32 i=0;i<h;i++) g_ocupa[t.y+i]|=m;
    it[10]=(u8)(2*t.x+w-1); it[11]=(u8)(2*t.y+h-1); it[12]=t.g; it[13]=1; return it;
}
static void carreraInicio(void* self,u32 pl); static void carreraCero(); static void desafioInicio(void* self);
extern "C" int __fastcall hk_arsenal(void* self,void*,u32 pl){
    if(g_custom&&pl!=BASES[g_ch[g_cur].base].pl) g_custom=0;
    if(g_modo==1){ carreraInicio(self,pl); return 0; } if(g_modo==2){ desafioInicio(self); return 0; }
    if(!g_custom){ logs("game: original character"); return ((Item1)a_arsenal)(self,pl); }
    const Char& c=g_ch[g_cur]; logs("game:"); logs(c.name); g_startAt=GetTickCount(); memset(g_seen,0,sizeof(g_seen));
    for(u32 i=0x7C;i<=0x7F;i++) ((Item1)a_itemErase)(self,i);
    ((Item2)a_itemGet)(self,0x7C,0);                   // maletin chico, como los demas
    memset(g_ocupa,0,sizeof(g_ocupa)); u8* pone[MAXIT]; for(int i=0;i<c.n;i++) pone[i]=ubicar(self,c.it[i]);         // primero los que tienen lugar propio
    for(int i=0;i<c.n;i++) if(!pone[i]) ((PutInCase)a_putInCase)(c.it[i].id,c.it[i].num,0);
    u32 first=0;
    for(int i=0;i<c.n;i++){
        u8 info[32]; memset(info,0,sizeof(info)); ((ItemInfo)a_itemInfo)(c.it[i].id,info);
        if(info[2]!=1) continue;                       // solo armas: nivel y cargador lleno
        u8* it=pone[i]?pone[i]:(u8*)((Item1)a_itemFind)(self,c.it[i].id); if(!it){ logx("weapon that did not fit: ",c.it[i].id); continue; }
        *(u16*)(it+6)=c.it[i].lvl;
        u32 am=((MaxAmmo)a_maxAmmo)(c.it[i].id,(c.it[i].lvl>>12)+1);
        *(u16*)(it+8)=(u16)((*(u16*)(it+8)&7)|((am&0x1FFF)<<3));
        if(!first) first=c.it[i].id;
    }
    static const u8 AC[][2]={{66,37},{67,48},{69,47},{68,46},{63,35},{170,54},{197,46},{197,47}};   // accesorio, arma: van puestos
    bool con[2]={false,false}; for(int i=0;i<8;i++){
        u8* a=(u8*)((Item1)a_itemFind)(self,AC[i][0]); u8* w=(u8*)((Item1)a_itemFind)(self,AC[i][1]); if(!a||!w) continue; if(AC[i][0]==69) con[1]=true; if(AC[i][0]==68) con[0]=true; if(i>=6){ if(con[i-6]||*(u16*)(a+6)==1) continue; }      // la infrarroja, en el rifle que no lleve ya la otra mira
        u8* t=*(u8**)((u8*)self+0x14); *(u16*)(a+8)=(u16)((w-t)/14); *(u16*)(a+6)=1; logx("attachment added to ",AC[i][1]);
    }
    if(first) ((Item1)a_itemArm)(self,(u32)((Item1)a_itemFind)(self,first));
    return 0;
}
// ---------- armas que el cuerpo base no tiene: se usan los archivos de Leon ----------
static bool esDeLeon(u32 item,u32 w,u32 pl){           // el mismo tipo de arma, pero la de Leon y no la suya
    return (pl==2&&w==7&&item==44)||((pl==3||pl==5)&&((w==0xB&&item==48)||w==0)); }
static bool nativa(u32 w){                             // tabla de archivos de arma de cada personaje (Leon tiene todas)
    static const u32 T[6]={0,0,0xC0E7D8,0xC0E960,0xC0EC70,0xC0EAE8};
    u32 pl=(*(u8**)a_pG)[0x4FC8]; w&=0xFFFF; if(!armas()||pl<2||pl>5) return true;
    if(w==0x13||w==0x16||w==0x17||w==0x19||w==0x1F||w==0x20) return true;                   // granadas y huevos
    if(esDeLeon(*(u16*)(0xC6D764+g_delta),w,pl)) return false;
    if(pl==5&&w==0xA) return true;                                                          // Wesker: la pide como la 4
    return w>0x30||*(u16*)(T[pl]+g_delta+8*w)!=0;
}
// Las especiales de cada personaje: la TMP de HUNK, el arco de Krauser, y la ballesta y la escopeta de Ada. Traen sus propios modelos y
// movimientos, asi que se carga siempre el archivo de su dueno. "tabla": 1 Ada, 2 HUNK, 3 Krauser
static const struct{ u8 item,tipo,tabla; } ESP[]={{62,0xB,2},{82,0x1C,3},{16,0x30,1},{71,7,1}};
static bool flechas(u32 item); static bool leerPasos(); static bool cohete();
static u32 deQuien(u32 item,u32 w){                    // 0: Leon; si no, uno mas que el lugar de la tabla
    u32 pl=(*(u8**)a_pG)[0x4FC8]; if(armas()&&pl!=1) for(int i=0;i<4;i++) if(ESP[i].item==item&&ESP[i].tipo==w) return ESP[i].tabla;
    return pl<2||pl>5||!nativa(w)||(armas()&&esDeLeon(item,w,pl))?0:pl-1; }
static u32 g_clave=0xFFFFFFFF; extern "C" u32 g_fte; u32 g_fte=0;
extern "C" void __cdecl fuenteArma(u32 w){
    u32 item=*(u16*)(0xC6D764+g_delta); g_fte=deQuien(item,w); g_clave=g_fte<<8|w; u32 pl=(*(u8**)a_pG)[0x4FC8];
    if(pl>=2&&pl<=5&&!g_fte) logx("Leon's weapon: ",w); if(armas()&&(w==0x1C||w==0x30)&&g_fte) if(!flechas(w)) logs("ERROR: no arrow model"); if(w==0xD&&!cohete()) logs("ERROR: no rocket launcher model"); if((g_fte>=2||pl==3||pl==5)&&!leerPasos()) logs("ERROR: no knife moves"); }
u32 j_6adcfe,j_6addb2;
extern "C" __declspec(naked) void st_wepLoad(){ __asm {
    pushad
    push ebx
    call fuenteArma
    add esp, 4
    popad
    mov eax, dword ptr [g_fte]
    test eax, eax
    je leon
    dec eax
    jmp dword ptr [j_6adcfe]
leon: jmp dword ptr [j_6addb2]
}}
// al cerrar el maletin (o en la carrera) el juego solo cambia de archivo si cambia el tipo de arma: la TMP comun y la de HUNK son del mismo
u32 a_ponArma;
// ---------- ballesta de Ada: la recarga ----------
// La mano izquierda la sostiene mientras la derecha busca la flecha, pero el juego la tiene atada a la derecha y la ballesta trae un movimiento que
// deshace, cuadro por cuadro, todo lo que hace esa mano. Con que uno vaya medio cuadro corrido, o con brazos de otro largo, salta para todos lados.
// Aca se la pone donde la tendria Ada: siempre en el mismo lugar de la mano izquierda. Las cuentas son con matrices de 3 filas por 4
u32 a_matrices; typedef void(__thiscall* Matrices)(u8*);
static void por(float* o,const float* a,const float* b){ float r[12]; for(int i=0;i<3;i++) for(int j=0;j<4;j++) r[4*i+j]=a[4*i]*b[j]+a[4*i+1]*b[4+j]+a[4*i+2]*b[8+j]+(j==3?a[4*i+3]:0); for(int i=0;i<12;i++) o[i]=r[i]; }
static bool inversa(float* o,const float* a){
    float c0=a[5]*a[10]-a[6]*a[9],c1=a[6]*a[8]-a[4]*a[10],c2=a[4]*a[9]-a[5]*a[8],d=a[0]*c0+a[1]*c1+a[2]*c2; if(d<1e-6f&&d>-1e-6f) return false; d=1/d;
    float r[12]={c0*d,(a[2]*a[9]-a[1]*a[10])*d,(a[1]*a[6]-a[2]*a[5])*d,0, c1*d,(a[0]*a[10]-a[2]*a[8])*d,(a[2]*a[4]-a[0]*a[6])*d,0, c2*d,(a[1]*a[8]-a[0]*a[9])*d,(a[0]*a[5]-a[1]*a[4])*d,0};
    for(int i=0;i<3;i++) r[4*i+3]=-(r[4*i]*a[3]+r[4*i+1]*a[7]+r[4*i+2]*a[11]); for(int i=0;i<12;i++) o[i]=r[i]; return true; }
extern "C" void __cdecl ballesta(u8* yo,u8* b){
    static const float K[12]={-0.5603f,0.8265f,-0.0541f,-99.7f, -0.0410f,-0.0928f,-0.9948f,25.1f, -0.8273f,-0.5552f,0.0858f,-292.2f};      // la ballesta vista desde la mano, medida en los movimientos de Ada
    if(b[0x352]!=3&&b[0x352]!=5) return; float f=*(float*)(yo+0x290),n=(float)*(u16*)(yo+0x294); if(n<50||n>80) return;                      // el disparo con recarga dura 73 cuadros y la recarga sola 60
    float w=f/(b[0x352]==3?6.0f:3.0f),v=(n-1-f)/8; if(v<w) w=v; if(w<=0) return; if(w>1) w=1; w=w*w*(3-2*w);
    typedef u8*(__thiscall* Hueso)(u8*,int); Hueso hueso=(Hueso)(0x402BEE+g_delta); u8 *j0=hueso(b,0),*j1=j0?*(u8**)(j0+0xF4):0,*m=hueso(yo,16); if(!j1||!m||*(u8**)(j1+0x6C)!=j0) return; u8* der=*(u8**)(j0+0x6C); if(!der) return;
    for(int i=0;i<3;i++){ float e=*(float*)(j0+0xAC+4*i); if(e<0.99f||e>1.01f) return; }
    float q[12],t[12],guarda[12]; float *loc=(float*)(j0+0x3C),*va=(float*)(j1+0xC); por(q,(float*)(m+0xC),K); for(int i=0;i<12;i++) t[i]=va[i]+(q[i]-va[i])*w;
    float a[12],c[12]; if(!inversa(a,(float*)(der+0xC))||!inversa(c,(float*)(j1+0x3C))) return; por(t,a,t); por(t,t,c);
    for(int i=0;i<12;i++){ guarda[i]=loc[i]; loc[i]=t[i]; } ((Matrices)a_matrices)(b); for(int i=0;i<12;i++) loc[i]=guarda[i];
}
extern "C" void __fastcall hk_matrices(u8* o,void*){
    ((Matrices)a_matrices)(o); if(g_fte!=1||(*(u8**)a_pG)[0x4FC0]!=0x30) return; u8* yo=*(u8**)(0xC537D4+g_delta); if(!yo||!armas()) return;
    u8* x=*(u8**)(yo+0x7D8); u8* b=x?*(u8**)(x+0x34):0; if(!b||(o!=yo&&o!=b)||!*(u8**)(b+0xF4)) return;
    if(o==yo&&(b[0x352]==3||b[0x352]==5)) ((Matrices)a_matrices)(b); ballesta(yo,b);      // si primero se movio el arma, se la acomoda de nuevo cuando ya se movio el cuerpo
}
extern "C" void __cdecl hk_ponArma(){
    u8* G=*(u8**)a_pG; u32 item=*(u16*)(0xC6D764+g_delta),t=((u32(__cdecl*)(u32))(0x401CC1+g_delta))(item)&0xFF;
    if(armas()&&t==G[0x4FC0]&&g_clave!=0xFFFFFFFF&&(deQuien(item,t)<<8|t)!=g_clave){ G[0x4FC0]=0xFF; *(u8*)(0xC63768+g_delta)=0xFF; }
    ((void(__cdecl*)())a_ponArma)(); }
// Escopeta de Ada en otras manos: el disparo se da por terminado en el cuadro 40, o en el 37 si el personaje es Ada. El movimiento que trae el arma
// dura 38, asi que con los demas nunca llegaba y se repetia hasta recibir un golpe. Se mira de quien es el arma y no quien la lleva
u32 j_92350f;
extern "C" __declspec(naked) void st_finTiro(){ __asm {
    cmp dword ptr [g_fte], 1
    jmp dword ptr [j_92350f]
}}
// Pasar del cuchillo al arma y del arma al cuchillo son dos movimientos que trae el arma. HUNK y Krauser no los usan: en la TMP de HUNK ese lugar
// tiene el movimiento de una pieza (deformaba todo el cuerpo) y en el arco no hay nada. Se ponen los de la TMP de Leon
static bool enMerc(){ return (*(u32*)(*(u8**)a_pG+0x54)&0x40000000)!=0; }
static u8* g_paso[2][2]; extern "C" void __cdecl pasosArma(u8* yo){      // 0: las de dos manos, 1: las de una (en las propias de HUNK y Wesker tampoco estan)
    if(!enMerc()||!yo) return; u32 pl=(*(u8**)a_pG)[0x4FC8],t=g_clave&0xFF; int k=-1;
    if((t==0xB&&(g_fte==2||g_fte==4))||(t==0x1C&&g_fte==3&&pl!=4)) k=0;
    else if((pl==3||pl==5)&&g_fte==pl-1&&(t==0||t==4||t==6||t==0xA||(t>=0x13&&t<=0x20&&t!=0x1C))) k=1;
    if(k<0||!g_paso[k][0]) return; u32* m=*(u32**)(yo+0x46C); if(!m) return; m[0x15C/4]=(u32)g_paso[k][1]; m[0x16C/4]=(u32)g_paso[k][0]; m[0x160/4]=m[0x170/4]=0;
}
// HUNK solo conoce las poses de mano izquierda 0, 1 y 3 (un numero desconocido lo toma como direccion y se cierra el juego);
// las armas de Leon piden ademas 2, 4 y 5: se usa la de agarre
u32 j_8ff995;
extern "C" __declspec(naked) void st_manoHunk(){ __asm {
    mov ecx, dword ptr [ebp+8]
    cmp ecx, 2
    je agarre
    cmp ecx, 4
    je agarre
    cmp ecx, 5
    je agarre
    cmp ecx, 7
    je agarre
    cmp ecx, 8
    jne sigue
agarre: mov ecx, 1
sigue: cmp ecx, 0x63
    jmp dword ptr [j_8ff995]
}}
u32 j_8fd505;                                          // y Wesker, solo la 0, la 2 y la 4
extern "C" __declspec(naked) void st_manoWesker(){ __asm {
    mov ecx, dword ptr [ebp+8]
    cmp ecx, 9
    ja sigue
    test ecx, ecx
    je sigue
    cmp ecx, 4
    je sigue
    mov ecx, 2
sigue: cmp ecx, 0x63
    jmp dword ptr [j_8fd505]
}}
// Ada es mas chica que Leon: las armas prestadas traen la mano derecha de Leon, que le queda corrida y con otra textura.
// Si la mano que va a usar es de otro talle, se usa una de su propio modelo
static const float* vertices(const u8* b){ u32 v=*(const u32*)(b+0x30); return (const float*)((*(const u32*)(b+0x20)&0x100000)?v:(u32)b+v); }
static bool manoAjena(const u8* b){                    // distancia de la muneca al centro: Ada 600 a 614, Leon 669 a 671
    u32 n=*(const u16*)(b+0x38); const float* v=vertices(b); if(!n) return false;
    for(u32 i=0;i<n;i++){ float x=v[3*i]; if(x<0) x=-x; if(x<640.0f) return false; }
    return true;
}
extern "C" const u8* __cdecl manoAda(const u8* b,u32 izq){
    if(!armas()||!b) return b; bool chico=(u32)b<0x10000; if(!chico&&!manoAjena(b)){      // al soltar el lanzacohetes se pide la pieza 14, que en Leon es la derecha y en Ada una izquierda
        const u8* p=*(const u8**)(*(u8**)a_pG+0x50); return !izq&&vertices(b)[0]>0?p+((const u32*)(p+0x10))[13]:b; }
    const u8* pl=*(const u8**)(*(u8**)a_pG+0x50); const u32* t=(const u32*)(pl+0x10);
    if(izq) return pl+t[15];
    const u8* g=pl+t[19];                              // los modelos de kreed traen aca la derecha empunando; en la Ada original es otra izquierda
    return *(const u16*)(g+0x38)>300&&vertices(g)[0]<0&&!manoAjena(g)?g:pl+t[13];
}
// Lo mismo para los demas cuerpos: un modelo mas chico que el original (Kasumi sobre Leon) tiene la muneca en otro lado, y la mano que trae el arma
// queda flotando. Se compara con la mano del propio modelo
static bool esBin(const u8* b){                        // al usar una pieza por primera vez, el juego le suma su direccion a los punteros, incluido el primer dato
    return *(const u32*)b==0x60||((*(const u32*)(b+0x20)&0x100000)&&*(const u32*)b==(u32)b+0x60);
}
static float muneca(const u8* b){ u32 n=*(const u16*)(b+0x38); const float* v=vertices(b); float m=1e9f; for(u32 i=0;i<n;i++){ float x=v[3*i]; if(x<0) x=-x; if(x<m) m=x; } return m; }
extern "C" const u8* __cdecl manoCuerpo(const u8* b,u32 izq){
    if(armas()&&izq&&b&&(u32)b<0x10000&&(*(u8**)a_pG)[0x4FC8]==0){ const u8* q=*(const u8**)(*(u8**)a_pG+0x50); return q+((const u32*)(q+0x10))[18]; }   // Leon no conoce la pose del arco: agarra como la escopeta
    if(!armas()||(u32)b<0x10000||!esBin(b)) return b;
    const u8* g=*(u8**)a_pG; const u8* pl=*(const u8**)(g+0x50); const u8* mia=pl+((const u32*)(pl+0x10))[izq?(g[0x4FC8]==0?20:16):14];
    if(mia==b||!esBin(mia)||!*(const u16*)(mia+0x38)) return b;
    float d=muneca(mia)-muneca(b); bool igual=d<=25.0f&&d>=-25.0f;
    if(igual&&g[0x4FC8]==0&&mia[0x60]==b[0x60]){       // la muneca puede coincidir a lo ancho y no en altura: se mira tambien el hueso
        const float *p=(const float*)(mia+0x64),*q=(const float*)(b+0x64); for(u32 i=0;i<2;i++){ float e=p[i]-q[i]; if(e>8.0f||e<-8.0f) igual=false; } }
    u32 due=g_fte?g_fte+1:0; if(igual&&!(due&&due!=g[0x4FC8])) return b;                          // las armas de otro traen la mano pintada para la textura de su dueno
    static u32 aviso=0; if(aviso!=(u32)pl+(izq!=0)){ aviso=(u32)pl+(izq!=0); logs("weapon hand has a different size: using the model's own"); }
    return mia;
}
u32 j_753d18,j_753e2e,j_8ff900,j_8ff9d2,j_8fd470;
#define DERECHA(nombre,sigue) extern "C" __declspec(naked) void nombre(){ __asm push ecx __asm push 0 __asm push edi __asm call manoCuerpo __asm add esp,8 __asm mov edi,eax __asm pop ecx \
    __asm mov eax,dword ptr [ecx+50h] __asm mov edx,dword ptr [eax+44h] __asm jmp dword ptr [sigue] }
DERECHA(st_derLeon,j_753d18)
DERECHA(st_derHunk,j_8ff900)
DERECHA(st_derKrauser,j_8fd470)
extern "C" __declspec(naked) void st_izqLeon(){ __asm {
    push ecx
    push 1
    push esi
    call manoCuerpo
    add esp, 8
    mov esi, eax
    pop ecx
    mov eax, dword ptr [edi+7E4h]
    jmp dword ptr [j_753e2e]
}}
extern "C" __declspec(naked) void st_izqHunk(){ __asm {
    push ecx
    push 1
    push edi
    call manoCuerpo
    add esp, 8
    mov edi, eax
    pop ecx
    mov eax, dword ptr [esi+7E4h]
    jmp dword ptr [j_8ff9d2]
}}
u32 j_900b12,j_900c70;
extern "C" __declspec(naked) void st_derAda(){ __asm {
    push ecx
    push 0
    push esi
    call manoAda
    add esp, 8
    mov esi, eax
    pop ecx
    cmp byte ptr [ecx+4FC9h], 3
    jmp dword ptr [j_900b12]
}}
extern "C" __declspec(naked) void st_izqAda(){ __asm {
    push ecx
    push 1
    push esi
    call manoAda
    add esp, 8
    mov esi, eax
    pop ecx
    mov eax, dword ptr [edi+7E4h]
    jmp dword ptr [j_900c70]
}}
static bool esTpl(const u8* b){ u32 v=*(const u32*)b; return v==0x78563412||v==0x12345678; }
// objetos en el piso: los mapas de Mercenarios solo traen el modelo de la municion original (pistola, escopeta, TMP, rifle, granadas).
// Las minas y otras caian sin modelo, invisibles. Se usa el modelo que el propio juego muestra al examinar el objeto en el maletin
// (SS\item\idmXXX), que tiene la misma escala. Sus texturas se piden con un numero de paquete propio (4300Fxxx en vez de 43000xxx) para que el
// maletin no las descargue mientras hay cajas en el piso; hk_open lo traduce. Si algo falla, va la caja de una municion que su arsenal no use
typedef u32(__cdecl* Modelo)(u32,u32*,u32*); u32 a_modelo;
struct Caja{ u8 id,estado; u32 bin,tpl; }; static Caja g_caja[]={{0x46},{0x1A},{0x6A},{0},{0x72},{0x11},{35},{33},{37},{39},{3},{41},{42},{55},{44},{148},{45},{46},{47},{48},{52},{54},{53},{65},{62},{71},{82},{16},
    {66},{67},{68},{69},{170},{197},{63},{28},{18},{19},{20},{21},{22},{168},{8},{9},{10},{149},{151}}; static const int NCAJA=sizeof(g_caja)/sizeof(g_caja[0]),FARMAS=28,FACC=35;      // las municiones sin modelo; desde la septima, las armas; despues los accesorios, y al final curas, huevos y peces
static int cualCaja(u32 id){ for(int i=0;i<NCAJA;i++) if(g_caja[i].id==id) return i; return -1; }
static bool esArma(u32 id){ int i=cualCaja(id); return i>=6&&i<FARMAS; } static bool esAccesorio(u32 id){ int i=cualCaja(id); return i>=FARMAS&&i<FACC; }
static u32 leerJuego(const char* nombre,u32* tam){      // lee un archivo del juego (tambien .lfs) con sus propias funciones
    char p[260]; join(p,((const char*(__cdecl*)())(0x40E8C7+g_delta))(),nombre); u32 h[32]; memset(h,0,sizeof(h));
    if(!((u32(__cdecl*)(const char*,void*))(0x405993+g_delta))(p,h)) return 0;
    u32 n=h[13]; u8* b=n&&n<0x4000000?(u8*)VirtualAlloc(0,n+64,0x3000,4):0;
    if(b) ((u32(__cdecl*)(void*,void*,u32,u32,u32))(0x40C3A1+g_delta))(h,b,n,0,2);
    ((void(__cdecl*)(void*))(0x404D13+g_delta))(h); *tam=n; return (u32)b;
}
static bool leerPasos(){                               // guardar el arma y sacarla: de la TMP de Leon y de la pistola de Wesker
    for(u32 k=0;k<2;k++){
        if(g_paso[k][0]) continue; u32 n=0,i=k?46:33; u8* b=(u8*)leerJuego(k?"\\Em\\wep43.udas":"\\Em\\wep11.udas",&n); if(!b) return false; u8* d=b+*(u32*)(b+0x2C); const u32* o=(const u32*)(d+16); u8* m=0;
        if(d<b+n-0x1000&&*(u32*)d>=i+3&&*(u32*)d<200&&(u32)(d-b)+o[i+2]<=n&&o[i]<o[i+1]&&o[i+1]<o[i+2]&&o[i+2]-o[i]<0x8000&&d[o[i]+2]>=20&&d[o[i+1]+2]>=20) m=(u8*)VirtualAlloc(0,o[i+2]-o[i]+64,0x3000,4);
        if(m){ memcpy(m,d+o[i],o[i+2]-o[i]); g_paso[k][1]=m+o[i+1]-o[i]; g_paso[k][0]=m; } freeB(b); if(!m) return false; }
    return true;
}
// La primera vez que dibuja una textura, el juego escribe encima de su pedido (paquete e imagen) el numero que le toco. Los modelos propios quedan en
// memoria de una partida a la otra y ese numero pasa a ser de cualquier otra textura: hay que devolverles el pedido
struct Pedido{ u32* d; u32 a,b; }; static Pedido g_ped[256]; static u32 g_nPed=0;
static void anotar(u32* d){ if(g_nPed<256){ g_ped[g_nPed].d=d; g_ped[g_nPed].a=d[0]; g_ped[g_nPed++].b=d[1]; } }
static void refrescar(){ for(u32 i=0;i<g_nPed;i++){ g_ped[i].d[0]=g_ped[i].a; g_ped[i].d[1]=g_ped[i].b; } }
static bool cargado(u32 paq){ const u32* t=(const u32*)(0x10BA0B4+g_delta); for(int i=0;i<64;i++) if(t[3*i]==paq) return true; return false; }
// ---------- cuchillo para HUNK y Wesker ----------
// Los dos traen los movimientos del cuchillo, pero el juego no los deja sacarlo y no tienen el modelo. Se usa el de Leon, que es una pieza suelta de
// su archivo y va con la textura de su ropa (el paquete 01000000, pedido como 4300F0FE)
u32 a_cuchillo,a_iniH,a_iniW,a_derH,a_derW; static u8 *g_filo=0,*g_filoT=0;
static bool conCuchillo(){ u8 pl=(*(u8**)a_pG)[0x4FC8]; return (pl==3||pl==5)&&enMerc(); }
static bool leerFilo(){
    if(g_filo) return true; u32 n=0; u8* b=(u8*)leerJuego("\\Em\\pl00.udas",&n); if(!b) return false; u8* d=b+*(u32*)(b+0x2C); const u32* o=(const u32*)(d+16); u8* m=0;
    if(d<b+n-0x1000&&*(u32*)d>=130&&*(u32*)d<200&&(u32)(d-b)+o[10]<=n&&o[1]<o[2]&&o[9]<o[10]&&o[2]-o[1]<0x2000&&o[10]-o[9]<0x8000&&esBin(d+o[9])&&esTpl(d+o[1])&&d[o[9]+0x19]>17) m=(u8*)VirtualAlloc(0,0x10000,0x3000,4);
    if(m){ u32 t=o[2]-o[1],c=0; memcpy(m,d+o[1],t); memcpy(m+0x4000,d+o[9],o[10]-o[9]); m[0x4019]=17;      // toda la pieza cuelga del hueso 10: no hacen falta los de la ropa
        for(u32 i=0;i+4<=t;i+=4) if(*(u32*)(m+i)==0x01000000){ *(u32*)(m+i)=0x4300F0FE; anotar((u32*)(m+i)); c++; } if(c){ g_filoT=m; g_filo=m+0x4000; } }
    freeB(b); logs(g_filo?"knife: ready":"ERROR: no knife model"); return g_filo!=0;
}
extern "C" u32 __cdecl hk_cuchillo(){                  // si se esta pidiendo el cuchillo: para HUNK y Wesker el juego siempre dice que no
    u8* G=*(u8**)a_pG; u8 pl=G[0x4FC8]; if(!conCuchillo()) return ((u32(__cdecl*)())a_cuchillo)(); G[0x4FC8]=4; u32 r=((u32(__cdecl*)())a_cuchillo)(); G[0x4FC8]=pl; return r; }
static u32 g_otra=0;
static void cuidaFilo(){                               // si el juego solto la textura, se la vuelve a pedir
    static u32 n=0; if(++n%30||!g_filo||!conCuchillo()||g_otra>=3||cargado(0x4300F0FE)) return;
    g_otra++; logs("knife: texture was missing, requesting it"); refrescar(); ((void(__cdecl*)(u32,u32))(0x403EEF+g_delta))(0x4300F0FE,0); }
static void ponFilo(u8* yo){
    if(!conCuchillo()||!leerFilo()) return; g_otra=0; refrescar(); ((void(__cdecl*)(u32,u32))(0x403EEF+g_delta))(0x4300F0FE,0);
    typedef u8*(__thiscall* Une)(void*,const u8*,const u8*); u8* p=((Une)(0x4085E9+g_delta))((void*)(0xC06150+g_delta),g_filo,g_filoT); if(!p) return;
    ((Item1)(0x40444E+g_delta))(yo,(u32)p); *(u8**)(*(u8**)(yo+0x7E4)+0x2C)=p; *(u32*)(p+4)&=~8u; }      // escondido hasta que lo saque
extern "C" void __fastcall hk_iniH(u8* yo,void*){ ((void(__thiscall*)(u8*))a_iniH)(yo); ponFilo(yo); }
extern "C" void __fastcall hk_iniW(u8* yo,void*){ ((void(__thiscall*)(u8*))a_iniW)(yo); ponFilo(yo); }
#define DER_CUCHILLO(nombre,sigue) extern "C" __declspec(naked) void nombre(){ __asm { __asm cmp dword ptr [esp+4],0Bh __asm jne sigue_ __asm ret 4 __asm sigue_: __asm jmp dword ptr [sigue] } }      // 0xB: la mano queda como esta
DER_CUCHILLO(st_derCuH,a_derH)
DER_CUCHILLO(st_derCuW,a_derW)
static bool hayPaquete(u32 id){                         // si faltara el archivo de texturas, el juego se cerraria al dibujar
    char s[40],p[260]; static const char X[]="0123456789abcdef"; join(s,*(u32*)(0x10E92B8+g_delta)?"\\ImagePackHD\\":"\\ImagePack\\","430000"); u32 k=slen(s);
    s[k]=X[id>>4]; s[k+1]=X[id&15]; s[k+2]=0; join(p,((const char*(__cdecl*)())(0x40E8C7+g_delta))(),s); k=slen(p); join(p+k,".pack.yz2","");
    for(int i=0;i<2;i++){ u32 h[32]; memset(h,0,sizeof(h)); if(((u32(__cdecl*)(const char*,void*))(0x405993+g_delta))(p,h)){ ((void(__cdecl*)(void*))(0x404D13+g_delta))(h); return true; } p[k+5]=0; }      // en el HD Project vienen sin .yz2
    return false;
}
// La flecha del arco y la de la ballesta estan en el archivo de Ada (y en el de Krauser). Los demas cuerpos no la traen: se copia del archivo del
// juego y se anota al final del indice del personaje, donde solo hay nombres que ya no se usan. Va con la textura de la propia arma
static u8* g_fle[4]; static u32 g_fleN[4];
static bool flechas(u32 w){
    u8* pl=*(u8**)(*(u8**)a_pG+0x50); if(!pl) return false; if(*(u32*)pl>=137) return true; if(*(u32*)pl!=133) return false;
    if(!g_fle[0]){
        u32 n=0; u8* b=(u8*)leerJuego("\\Em\\pl0b.udas",&n); if(!b) return false; u8* d=b+*(u32*)(b+0x2C); const u32* o=(const u32*)(d+16); static const u8 Q[4]={133,133,134,136};
        bool ok=d<b+n-0x1000&&*(u32*)d>=138&&*(u32*)d<400&&(u32)(d-b)+o[137]<=n; u8* m=ok?(u8*)VirtualAlloc(0,0x10000,0x3000,4):0; u32 z=0;
        if(m) for(int i=0;i<4;i++){ u32 t=o[Q[i]+1]-o[Q[i]]; if(t<32||t>0x5000){ m=0; break; } memcpy(m+z,d+o[Q[i]],t); g_fle[i]=m+z; z+=(t+31)&~31u; }
        freeB(b); if(!m||!esBin(g_fle[0])||!esTpl(g_fle[2])){ g_fle[0]=0; return false; } logs("arrow: ready");
    }
    u8* tp=g_fle[2]; u32 a=*(u32*)(tp+0x14+8); if(a>=(u32)tp) a-=(u32)tp; if(a<0x40){ *(u32*)(tp+a)=w==0x1C?0x02000028:0x02000050; *(u32*)(tp+a+4)=2; }
    *(u32*)(pl+0x224)=(u32)(g_fle[w==0x1C?0:1]-pl); *(u32*)(pl+0x228)=(u32)(tp-pl); *(u32*)(pl+0x230)=(u32)(g_fle[3]-pl); return true;
}
// El lanzacohetes, el cohete y su movimiento (piezas 110 a 114) y la tapa que salta al disparar (118 y 119) solo estan en los archivos de Leon y HUNK.
// En los demas algunos de esos lugares estan vacios (sin nombre) y apuntan a otra cosa: el juego se cerraba. Se copian del archivo de Leon, con la
// textura pedida como la del cuchillo
static const u8 COH[7]={110,111,112,113,114,118,119}; static u8* g_coh=0; static u32 g_cohO[7]; static u32* g_cohD[3]; static u32 g_cohI[3];
static bool cohete(){
    u8* pl=*(u8**)(*(u8**)a_pG+0x50); if(!pl||*(u32*)pl<121||*(u32*)pl>400) return false; u32 c=*(u32*)pl; u32* x=(u32*)(pl+16); bool falta=false;
    for(int i=0;i<7;i++) if(!x[c+COH[i]]) falta=true; if(!falta) return true;
    if(!g_coh){
        u32 n=0; u8* b=(u8*)leerJuego("\\Em\\pl00.udas",&n); if(!b) return false; u8* d=b+*(u32*)(b+0x2C); const u32* o=(const u32*)(d+16); u8* m=0; u32 t=0;
        bool ok=d<b+n-0x1000&&*(u32*)d>=130&&*(u32*)d<200&&(u32)(d-b)+o[120]<=n; if(ok) for(int i=110;i<120;i++) if(o[i]>=o[i+1]) ok=false;
        if(ok){ t=o[120]-o[110]; ok=t<0x80000&&esBin(d+o[110])&&esTpl(d+o[111])&&esTpl(d+o[113])&&esBin(d+o[114])&&esBin(d+o[118])&&esTpl(d+o[119]); }
        if(ok) m=(u8*)VirtualAlloc(0,t+64,0x3000,4);
        if(m){ memcpy(m,d+o[110],t); int k=0; for(int i=0;i<7;i++){ g_cohO[i]=o[COH[i]]-o[110]; if(i!=1&&i!=3&&i!=6) continue;
                for(u32 j=g_cohO[i];j+8<=o[COH[i]+1]-o[110];j+=4) if(*(u32*)(m+j)==0x01000000&&k<3){ g_cohD[k]=(u32*)(m+j); g_cohI[k++]=*(u32*)(m+j+4); break; } }
            if(k==3) g_coh=m; }
        freeB(b); if(!g_coh) return false; logs("rocket launcher: ready");
    }
    for(int i=0;i<3;i++){ g_cohD[i][0]=0x4300F0FE; g_cohD[i][1]=g_cohI[i]; } for(int i=0;i<7;i++) if(!x[c+COH[i]]) x[COH[i]]=(u32)(g_coh+g_cohO[i]-pl);
    ((void(__cdecl*)(u32,u32))(0x403EEF+g_delta))(0x4300F0FE,0); return true;
}
static bool cajaPropia(u32 id,u32* bin,u32* tpl){
    for(int i=0;i<NCAJA;i++){
        Caja& c=g_caja[i]; if(c.id!=id) continue;
        if(!c.estado){
            c.estado=2; char s[]="\\SS\\item\\idm000.bin"; static const char X[]="0123456789abcdef"; s[13]=X[id>>4]; s[14]=X[id&15]; u32 n=0,m=0;
            u32 b=hayPaquete(id)?leerJuego(s,&n):0; s[16]='t'; s[17]='p'; s[18]='l'; u32 t=b?leerJuego(s,&m):0;
            if(b&&t&&n>0x60&&m>=0x40&&esBin((u8*)b)&&esTpl((u8*)t)){
                int k=0; for(u32 o=0;o+4<=m;o+=4) if(*(u32*)(t+o)==(0x43000000|id)){ *(u32*)(t+o)=0x4300F000|id; if(o+8<=m) anotar((u32*)(t+o)); k++; }
                if(k&&i>=FARMAS){ u32 nv=*(u16*)(b+0x38),po=*(u32*)(b+0x30); float mi=0; if(po+12*nv<=n){ for(u32 v=0;v<nv;v++) if(*(float*)(b+po+12*v+4)<mi) mi=*(float*)(b+po+12*v+4); for(u32 v=0;v<nv;v++) *(float*)(b+po+12*v+4)-=mi; } }      // hechos para girar en la mano, con el centro en el medio: se suben para que no queden enterrados
                if(k){ c.bin=b; c.tpl=t; c.estado=1; }
            }
            logx(c.estado==1?"custom model on the ground: ":"no custom model on the ground: ",id);
        }
        if(c.estado!=1) return false;
        ((void(__cdecl*)(u32,u32))(0x403EEF+g_delta))(0x4300F000|id,0);  // si ya esta cargado no hace nada
        *bin=c.bin; *tpl=c.tpl; return true;
    }
    return false;
}
extern "C" u32 __cdecl hk_modelo(u32 id,u32* bin,u32* tpl){
    u32 r=((Modelo)a_modelo)(id,bin,tpl); u8 b=(u8)id; if(r||!(playing()||g_mapa)||cualCaja(b)<0) return r;
    if(cajaPropia(b,bin,tpl)) return 1;
    static const u8 C[5]={0x20,7,0x18,4,0}; const Char& c=g_ch[g_cur];
    for(int i=0;i<5;i++){ bool usa=false; if(playing()) for(int k=0;k<c.n;k++) if(c.it[k].id==C[i]) usa=true; if(!usa&&(r=((Modelo)a_modelo)(C[i],bin,tpl))!=0) return r; }
    return r;
}
// si el juego se cierra por un error, deja anotado donde (direcciones de la version 1.0.6)
static long __stdcall caida(u32** ep){
    static volatile long veces=0; u32* r=ep[0]; u32* c=ep[1]; if((r[0]!=0xC0000005&&r[0]!=0xC0000094&&r[0]!=0xC000001D&&r[0]!=0xC00000FD)||veces>=6) return 0;
    u32 ip=c[46]-g_delta; bool fuera=ip<0x401000||ip>=0x1800000; veces++;
    if(fuera){ logx("ERROR outside the game at ",c[46]); logx("  code ",r[0]); } else logx("ERROR at ",ip);
    logx("  address ",r[6]); static const u8 K[7]={44,43,42,41,40,39,45}; static const char* const N[7]={"  eax ","  ecx ","  edx ","  ebx ","  esi ","  edi ","  ebp "};
    for(int i=0;i<7;i++) logx(N[i],c[K[i]]);
    if(r[0]==0xC00000FD) return 0;
    const u32* sp=(const u32*)c[49]; u32 mb[7]; if(!VirtualQuery(sp,mb,28)||mb[4]!=0x1000) return 0; u32 tope=mb[0]+mb[3];
    int k=0; for(int i=0;i<400&&k<16&&(u32)(sp+i+1)<=tope;i++){ u32 v=sp[i]-g_delta; if(v>0x401000&&v<0xA80000&&(((u8*)sp[i])[-5]==0xE8||((u8*)sp[i])[-2]==0xFF)){ logx("  from ",v); k++; } }
    return 0;
}
// ---------- muñeco del maletin: muestra el arma equipada con su pose ----------
// Cada personaje original solo tiene pose para sus propias armas. Para las prestadas se carga el archivo de Leon de esa arma (modelo y pose), el
// personaje arma su cuerpo como siempre y, donde iba a poner el cuchillo, se llama a la funcion de Leon para esa arma. Esa funcion busca las manos
// en los archivos del personaje con el orden de Leon: se le pasa un indice prestado que apunta a las manos propias
typedef u32(__cdecl* Dos)(u32,u32);
u32 a_ssName,a_pose[4],a_ssLeon; static u32 g_poseW=0,g_poseSub=0; static const u32* g_poseAux=0;
static u32 g_iPl[4+320],g_iSs[4+64];
static u32 indice(u32* f,u32 max,const u8* r){         // copia del indice de un archivo que sigue apuntando a los datos originales
    u32 n=*(const u32*)r; if(n>max) return 0;
    for(int i=0;i<4;i++) f[i]=((const u32*)r)[i];
    for(u32 i=0;i<n;i++) f[4+i]=(u32)r+((const u32*)r)[4+i]-(u32)f;
    return n;
}
static int modoPose(u32 w){                            // 0: la suya, 1: la de Leon, 2: el cuchillo
    if(nativa(w)) return 0;
    const u8* g=*(u8**)a_pG; u32 pl=g[0x4FC8]; w&=0xFFFF; if((pl!=2&&pl!=3)||w==0||(w>0x12&&w!=0x21&&w!=0x2E)) return 2;
    const u8* a=*(const u8**)(g+0x50); if(!a) return 2;
    return w!=0xD||(!esBin(a+((const u32*)a)[4+113])&&(!g_coh||a+((const u32*)a)[4+113]!=g_coh+g_cohO[3]))?1:2; // el lanzacohetes usa piezas que la Ada original no trae
}
static bool caja(const u8* b,float* m){                // medidas; solo manos sueltas (lejos del cuerpo)
    if(!esBin(b)) return false; u32 n=*(const u16*)(b+0x38); if(n<300) return false; const float* v=vertices(b);
    for(int k=0;k<3;k++) m[k]=m[k+3]=v[k];
    for(u32 i=1;i<n;i++) for(int k=0;k<3;k++){ float x=v[3*i+k]; if(x<m[k]) m[k]=x; if(x>m[k+3]) m[k+3]=x; }
    return m[1]>1200.0f&&(m[0]>590.0f||m[3]<-590.0f);
}
static const u8* manoPropia(const u8* b,const float* m){ // Ada: la misma mano pero de su modelo; si es de Leon, la suya que mas se parece
    const u8* pl=*(const u8**)(*(u8**)a_pG+0x50); const u32* t=(const u32*)(pl+0x10);
    for(int i=13;i<=21;i++){ float q[6]; if(!caja(pl+t[i],q)) continue; bool ig=true; for(int k=0;k<6;k++){ float x=q[k]-m[k]; if(x>1.5f||x<-1.5f) ig=false; } if(ig) return pl+t[i]; }
    float q[6]; if(m[0]<0&&caja(pl+t[19],q)&&q[0]<0) return pl+t[19]; // modelos de kreed: la derecha empunando
    return manoAda(b,m[0]>0);
}
// deja listo el indice prestado del arma; en pi, la mano izquierda que trae el arma, si trae
static bool prestarSs(u32 pl,const u8** pi){
    const u8* r=*(const u8**)(0xC77664+g_delta); u32 n=r?indice(g_iSs,64,r):0; const u8* izq=0; *pi=0; if(!n) return false;
    for(u32 i=0;i<n;i++){ const u8* b=(const u8*)((u32)g_iSs+g_iSs[4+i]); float m[6]; if(!caja(b,m)) continue; b=pl==2?manoPropia(b,m):manoCuerpo(b,m[0]>0); g_iSs[4+i]=(u32)b-(u32)g_iSs; if(m[0]>0) izq=b; }
    *pi=izq; return true;
}
extern "C" __declspec(naked) u32 __cdecl ssLeon(u32 buf,u32 w){ __asm { // nombre del archivo que usaria Leon
    push ebp
    mov ebp, esp
    mov ecx, dword ptr [a_pG]
    mov ecx, dword ptr [ecx]
    jmp dword ptr [a_ssLeon]
}}
// Armas especiales: se carga el archivo de su dueno (modelo y pose). El cuerpo se arma como siempre y, donde iba el cuchillo, se llama a la funcion
// del dueno para esa arma, con un indice prestado donde las manos y la textura de la piel son las del personaje
static int g_ssEsp=-1; static u32 g_poseE=0; static const u8 *g_izq,*g_piel; static u32 g_defPose[5]={0x780B60,0x7823F0,0x7836E0,0x781D40,0x782A30};
static int especial(u32 w){
    u32 pl=(*(u8**)a_pG)[0x4FC8],item=*(u16*)(0xC6D764+g_delta); if(!armas()||pl==1||pl>5) return -1;
    for(int i=0;i<4;i++) if(ESP[i].item==item&&ESP[i].tipo==(w&0xFFFF)&&pl!=(u32)ESP[i].tabla+1) return i; return -1; }
static u32 poseEsp(Dos f,u32 sub){
    u8* g=*(u8**)a_pG; u32 pl=g[0x4FC8],w=ESP[g_ssEsp].tipo; const u8* real=*(const u8**)(g+0x50); u32* ps=(u32*)(0xC77664+g_delta); u32 ss=*ps;
    if(!indice(g_iPl,320,real)||indice(g_iSs,64,(const u8*)ss)<4) return f(0x2F,sub);
    const u32* t=(const u32*)real+4; u32* q=g_iPl+4; u32 der=w==7?3:2; bool ada=w==7||w==0x30;
    const u8* suya=(const u8*)((u32)g_iSs+g_iSs[4+der]); const u8* mano=pl==2?manoAda(suya,0):real+t[14]; g_iSs[4+der]=(u32)mano-(u32)g_iSs;
    g_izq=real+t[pl==0?(w==0xB?17:18):pl==2?(w==7?17:16):pl==3?17:16]; g_piel=real+t[pl==2?(g[0x4FC9]==3?12:1):13];
    static u32 aux[320]; int n=*(const u32*)real; for(int i=0;i<n;i++) aux[i]=q[i];
    aux[12]=aux[13]=(u32)g_piel-(u32)g_iPl; aux[16]=aux[18]=(u32)g_izq-(u32)g_iPl; if(pl==3||pl==4) q[16]=aux[16];
    if(ada||pl==3||pl==4) g_izq=0;                     // la izquierda ya la pone la funcion de Ada, o el cuerpo de HUNK y el de Krauser
    g_poseE=w; g_poseAux=aux; *ps=(u32)g_iSs; *(u32*)(g+0x50)=(u32)g_iPl; u32 r=f(0x2F,sub); *(const u8**)(g+0x50)=real; *ps=ss; g_poseE=0; return r;
}
static u32 armaEsp(){
    u32 n=g_iPl[0]; for(u32 i=0;i<n;i++) g_iPl[4+i]=g_poseAux[i]; u8* yo=*(u8**)(0xC781EC+g_delta); u8* g=*(u8**)a_pG; *(float*)(yo+0xA4)=-0.5f;
    if(g_izq){ typedef u32(__thiscall* Une)(void*,const u8*,const u8*); u32 p=((Une)(0x4085E9+g_delta))((void*)(0xC77D48+g_delta),g_izq,g_piel); ((Item1)(0x40444E+g_delta))(yo,p); }
    u32 fn=g_poseE==7?0x7816D0:g_poseE==0x30?0x7819F0:g_poseE==0x1C?0x781EC0:0x782540; u8 ropa=g[0x4FC9]; g[0x4FC9]=3;      // las manos de la Ada de Mercenarios
    u32 r=((u32(__cdecl*)())(fn+g_delta))(); g[0x4FC9]=ropa; return r;
}
extern "C" u32 __cdecl hk_ssName(u32 buf,u32 w){
    if((g_ssEsp=especial(w))>=0){ u8* g=*(u8**)a_pG; u8 pl=g[0x4FC8]; g[0x4FC8]=(u8)(ESP[g_ssEsp].tabla+1); u32 r=((Dos)a_ssName)(buf,w&0xFFFF); g[0x4FC8]=pl; return r; }
    int m=modoPose(w); if(m==1) return ssLeon(buf,w&0xFFFF); return ((Dos)a_ssName)(buf,m?0:w);
}
template<int N> static u32 poseDe(u32 w,u32 sub){
    if(g_ssEsp>=0&&(w&0xFFFF)==ESP[g_ssEsp].tipo) return poseEsp((Dos)a_pose[N],sub);
    int m=modoPose(w); Dos f=(Dos)a_pose[N]; u8* g=*(u8**)a_pG; u32 pl=g[0x4FC8]; u32* ps=(u32*)(0xC77664+g_delta); u32 ss=*ps; const u8* izq=0;
    if(m==2) return f(0,0);
    if(m==0){ if(!armas()||pl!=2||!prestarSs(pl,&izq)) return f(w,sub); *ps=(u32)g_iSs; u32 r=f(w,sub); *ps=ss; return r; }
    const u8* real=*(const u8**)(g+0x50); if(!prestarSs(pl,&izq)||!indice(g_iPl,320,real)) return f(0,0);
    // manos izquierdas de Leon (16 cuchillo, 17 TMP, 18 escopeta, 20 pistola, 21 rifle) -> las del cuerpo base
    static const u8 HUNK[6]={16,17,17,17,16,17},ADA[6]={14,16,17,16,15,16}; const u32* t=(const u32*)real+4; u32* q=g_iPl+4;
    for(int i=0;i<6;i++) q[16+i]=(u32)real+t[(pl==2?ADA:HUNK)[i]]-(u32)g_iPl;
    if(pl==2) q[13]=(u32)real+t[g[0x4FC9]==3?12:1]-(u32)g_iPl;
    u32 aux[320]; int n=*(const u32*)real; for(int i=0;i<n;i++) aux[i]=q[i];
    // el cuerpo se arma con su propio orden; HUNK pone siempre la izquierda 16: que sea la misma que va a pedir el arma
    for(int i=0;i<n;i++) q[i]=(u32)real+t[i]-(u32)g_iPl;
    if(pl==3){ w&=0xFFFF; int k=w==0xB?17:w==7||w==9||w==0xA||w==0xC||w==0x21?18:w==8?21:w==0x10?16:20; q[16]=izq?(u32)izq-(u32)g_iPl:aux[k]; }
    g_poseW=w&0xFFFF; g_poseSub=sub; g_poseAux=aux; *ps=(u32)g_iSs; *(u32*)(g+0x50)=(u32)g_iPl;
    u32 r=f(0x2F,sub);                                 // un numero que no es de nadie: va a parar al cuchillo, o sea a hk_armaPose
    *(const u8**)(g+0x50)=real; *ps=ss; g_poseW=0; return r;
}
u32 a_poseLeon;
static u32 poseDeLeon(u32 w,u32 sub){ if(g_ssEsp>=0&&(w&0xFFFF)==ESP[g_ssEsp].tipo) return poseEsp((Dos)a_poseLeon,sub);      // Leon tiene todas las poses; solo hay que darle las manos de su modelo
    u32* ps=(u32*)(0xC77664+g_delta); u32 ss=*ps; const u8* izq=0; if(!armas()||!prestarSs(0,&izq)) return ((Dos)a_poseLeon)(w,sub);
    *ps=(u32)g_iSs; u32 r=((Dos)a_poseLeon)(w,sub); *ps=ss; return r;
}
// Altura y tamano del muneco. Va parado siempre en el mismo lugar, pero hay poses con las rodillas dobladas (el arco de Krauser) y modelos de cuello
// corto, y quedaba hundido. Se lo sube hasta donde llega la cabeza de los demas (1574 sobre el piso) y toma parte del tamano que tiene en el juego.
// Al agrandarlo crece hacia abajo: por arriba taparia los botones
static void acomodaMuneco(u32 w){
    if(!playing()) return; u8* yo=*(u8**)(0xC781EC+g_delta); const u8* pl=*(const u8**)(*(u8**)a_pG+0x50); if(!yo||!pl||*(float*)(yo+0xAC)!=1.f) return;
    w&=0xFFFF; float alto=w==0x1C?1492.f:w==0x1D?1538.f:1574.f,de=0; const u8* b=pl+((const u32*)pl)[4];
    if(esBin(b)){ u32 h0=*(const u32*)b; const u8* h=h0==0x60?b+h0:(const u8*)h0; u32 n=b[0x19]; for(u32 i=0;i<n;i++) if(h[16*i]<=4) de+=*(const float*)(h+16*i+8); if(de>1200.f&&de<1650.f) alto-=1650.f-de>60.f?60.f:1650.f-de; }
    float s=1.f+((float)g_ch[g_cur].tam/100.f-1.f)*.7f; if(s<.8f) s=.8f; if(s>1.25f) s=1.25f;
    float va=s<1.f?1574.f-787.f*(1.f-s):1574.f+(s-1.f)*150.f,d=va-alto*s; if(s==1.f&&d<15.f) return;
    *(float*)(yo+0xAC)=*(float*)(yo+0xB0)=*(float*)(yo+0xB4)=s; *(float*)(yo+0x98)+=d; static u8 n=0; if(n<6){ n++; logx("case: figure size ",(u32)(s*100.f+.5f)); logx("case: figure moved ",(u32)(int)d); }
}
template<int N> static u32 __cdecl hk_pose(u32 w,u32 sub){ u32 r=poseDe<N>(w,sub); acomodaMuneco(w); return r; }
extern "C" u32 __cdecl hk_poseLeon(u32 w,u32 sub){ u32 r=poseDeLeon(w,sub); acomodaMuneco(w); return r; }
template<int H> static u32 __cdecl hk_armaPose(u32 dato){      // en lugar del cuchillo
    if(g_poseE) return armaEsp(); if(H>1||!g_poseW) return ((u32(__cdecl*)(u32))(g_defPose[H]+g_delta))(dato);
    static const u32 F[19]={0,0x783540,0x7836E0,0x783880,0x783A40,0x783BE0,0x783D50,0x783EE0,0x784050,0x7841C0,0x784370,0x784510,0x7846F0,0x7848B0,0x784BC0,0x784D90,0x784F00,0x785070,0x7836E0};
    u32 n=g_iPl[0]; for(u32 i=0;i<n;i++) g_iPl[4+i]=g_poseAux[i];
    *(float*)(*(u8**)(0xC781EC+g_delta)+0xA4)=-0.3f;   // el giro con el que se ven las poses de Leon
    u32 fn=g_poseW==0x21?0x7851E0:g_poseW==0x2E?0x786580:F[g_poseW];
    return ((u32(__cdecl*)(u32))(fn+g_delta))(g_poseSub);
}
// municion que sueltan enemigos y cajas: la que sirve para las armas de su maletin
typedef u32(__cdecl* Drop5)(u32,u32*,u32*,void*,void*); typedef u32(__cdecl* Drop2)(u32*,u32*);
u32 a_drop5,a_drop2;
static u32 usa(u32 arma){                              // municion de cada arma, por si en el maletin va el arma sola
    static const u8 A[][2]={{0x23,4},{0x21,4},{0x25,4},{0x27,4},{3,4},{0x29,0},{0x2A,0},{0x37,0x1A},{0x2C,0x18},{0x94,0x18},{0x2D,0x18},{0x2E,7},{0x2F,7},{0x30,0x20},{0x34,0x6A},{0x36,0x46},{62,0x20},{71,0x18},{82,0x72},{16,0x11}};
    for(int i=0;i<20;i++) if(A[i][0]==arma) return A[i][1]; return 0xFFFF;
}
// Apuntar tiene pasos (subir el arma, disparar, recargar) y cada arma los cuenta a su manera. Si el arma cambia por otro lado en el medio, por ejemplo con un
// trainer, la nueva seguia desde el paso de la anterior: la P.R.L. 412 no tiene ese paso y el juego se cerraba. Ahora empieza desde el primero
extern "C" void __cdecl hk_apunta(u8* yo){
    static u32 antes=0; u32 f=*(u32*)(0xC76F4C+g_delta); if(f!=antes){ if(antes&&yo[0xFE]){ static int n=0; if(n++<20) logx("weapon changed while aiming, step ",yo[0xFE]); yo[0xFE]=yo[0xFF]=0; } antes=f; }
    if(f) ((void(__cdecl*)(u8*))f)(yo); }
static void cuidaApunta(){ u8* p=(u8*)(0x7630EC+g_delta); if(p[0]!=0xFF||p[1]!=0x15||*(u32*)(p+2)!=0xC76F4C+g_delta){ logs("aiming: unexpected code, left as is"); return; } u8 b[6]={0xE8,0,0,0,0,0x90}; *(u32*)(b+1)=(u32)(void*)hk_apunta-(u32)p-5; write((u32)p,b,6); }
static u32 carreraArma();
static void municion(u32* id,u32* num,bool puesta){      // puesta: la que esta en el mapa. Si el personaje la usa, queda la que eligio quien hizo el mapa
    static const struct{ u8 id,peso,cant; } M[]={{4,50,10},{0x18,30,5},{7,25,5},{0x20,45,30},{0x46,20,2},{0,10,3},{0x1A,8,2},{0x6A,20,30},{0x72,30,8},{0x11,15,3}};
    if(!armas()) return; u32 v=*id; bool bala=false; for(int i=0;i<10;i++) if(M[i].id==v) bala=true;
    if(!bala) return; if(carrera()){ u32 a=usa(carreraArma()); if(a!=0xFFFF) for(int i=0;i<10;i++) if(M[i].id==a){ *id=a; *num=M[i].cant; } return; }
    const Char& c=g_ch[g_cur]; u32 sum=0; bool mia[10],es=false,rara=false;
    for(int i=0;i<10;i++){ mia[i]=false; if(playing()&&!desafio()) for(int k=0;k<c.n;k++) if(c.it[k].id==M[i].id||usa(c.it[k].id)==M[i].id) mia[i]=true; if(!mia[i]) for(int k=6;k<NCAJA;k++) if(usa(g_caja[k].id)==M[i].id&&((Item1)a_itemFind)((void*)(0xC6D754+g_delta),g_caja[k].id)){ mia[i]=true; break; }      // tambien el arma que encontro en el mapa
        if(mia[i]){ if(M[i].id==v) es=true; if(i==4||i>=6||(i==5&&playing())) rara=true; sum+=M[i].peso; } }
    if(!sum||(es&&(!rara||puesta))) return;                      // el sorteo del juego casi nunca saca minas, magnum, Chicago, Handcannon ni flechas: si lleva algo de eso se sortea de nuevo entre todo lo suyo
     static u32 r=0; r=(r^GetTickCount())*1664525u+1013904223u; u32 x=(r>>12)%sum;
    for(int i=0;i<10;i++) if(mia[i]){ if(x<M[i].peso){ *id=M[i].id; *num=M[i].cant; return; } x-=M[i].peso; }
}
extern "C" u32 __cdecl hk_drop5(u32 t,u32* id,u32* num,void* a,void* b){ u32 r=((Drop5)a_drop5)(t,id,num,a,b); if((u8)r==1) municion(id,num,(u32)__builtin_return_address(0)==0x6BA700+g_delta&&t<0x1000); return r; }
extern "C" u32 __cdecl hk_drop2(u32* id,u32* num){ u32 r=((Drop2)a_drop2)(id,num); if(r) municion(id,num,false); return r; }
// El sorteo de cada enemigo (0x5B8CA0). El novistador es el unico con tesoros: 4 de cada 10 veces suelta un ojo (0xB9 a 0xBB), y al agarrarlo el juego abre
// la pantalla de objeto nuevo de la historia, que en Mercenarios no esta. Va municion, con el sorteo de este modo
typedef u32(__cdecl* DropE)(u32,u32*,u32*,u32); u32 a_dropE;
extern "C" u32 __cdecl hk_dropE(u32 em,u32* id,u32* num,u32 f){ u32 r=((DropE)a_dropE)(em,id,num,f); if(!r||!id||*id<0xB9||*id>0xBB||!(*(u32*)(*(u8**)a_pG+0x54)&0x40000000)) return r;
    static int n=0; if(n++<10) logx("drop: treasure replaced with ammo, was ",*id); if(!((Drop2)a_drop2)(id,num)){ *id=4; *num=10; } municion(id,num,false); return r; }

// ---------- carrera de armas ----------
// Se empieza con el cuchillo y cada tantas muertes el arma cambia sola por la siguiente. El cambio lo hace la misma funcion que usa el juego al
// cerrar el maletin; corre en la tarea que dibuja el tiempo y los puntos, que puede esperar archivos, con el resto de la partida quieto
static const u8 ESCALA[]={0,2,1,35,33,37,39,3,48,62,44,71,46,148,47,45,82,41,42,55,52,16,54,53,65}; enum { ESCALONES=sizeof ESCALA,MUERTES=5 };
static int g_niv=0,g_van=0;
// la aleatoria son las mismas armas, una vez cada una, en otro orden. g_orden dice cual de ESCALA toca en cada escalon
static u8 g_orden[ESCALONES]; static u32 g_mezcla=0;
static u32 armaDeEscalon(int i){ return ESCALA[g_orden[i]]; }
static u32 dado(u32 n){ g_mezcla=(g_mezcla^GetTickCount())*1664525u+1013904223u; return (g_mezcla>>11)%n; }
static void ordenar(bool primera){                     // al reiniciar la partida la primera no cambia: es la que quedo en el maletin del principio
    static const u8 P[]={0,3,4,5,6,7,8,10,12,14,15,17,18,19,20};      // para arrancar, un arma que se pueda tener en la mano desde el principio: ni granadas ni las raras
    int q=g_orden[0]; for(int i=0;i<ESCALONES;i++) g_orden[i]=(u8)i; if(!g_azarosa) return;
    if(primera){ int a; do a=P[dado(sizeof P)]; while(a==q); q=a; }
    g_orden[0]=(u8)q; g_orden[q]=0; for(int i=ESCALONES-1;i>1;i--){ int j=1+(int)dado((u32)i); u8 x=g_orden[i]; g_orden[i]=g_orden[j]; g_orden[j]=x; } }
 static u32 g_desde=0; static bool g_cambia=false,g_fin=false,g_carG=false;
extern "C" void __cdecl names();
static u32 g_validas=0,g_contadas=0; static bool g_termino=false;
// Con que murio cada enemigo: el juego lo anota con el numero del tipo de arma. Hasta la 0x11, mas 0x1C, 0x21, 0x2E y 0x30, son armas; 0x10 el
// cuchillo; 0x14, 0x24 y 0x25 las patadas; 0x12, 0x13 y de 0x15 a 0x18 explosiones, fuego y lo demas
static bool vale(u32 t){
    u32 arma=armaDeEscalon(g_niv); bool boom=t==0xD||t==0xE||t==0x12||t==0x13; if(arma==0) return !boom&&!(t>=0x15&&t<=0x18);
    if(arma==1) return t==0x13; if(arma==2) return t==0||t==0x15||t==0x16||t==0x18;      // la incendiaria: el que se muere quemandose queda anotado con 0
    if(boom&&(arma==53||arma==54||arma==16)) return true; if(arma==16&&t==0x1C) return true;
    return t==(((u32(__cdecl*)(u32))(0x401CC1+g_delta))(arma)&0xFF);
}
// racha: cada 10 muertes sin que pasen 8 segundos entre una y otra y sin que le peguen
static int g_racha=0; static u32 g_rachaMs=0,g_rachaGolpe=0; static bool g_dirRacha=false,g_dirVida=false;
static void sumaRacha(){ if(g_rachaGolpe!=g_hitAt){ g_rachaGolpe=g_hitAt; g_racha=0; } g_rachaMs=0; if(++g_racha%10==0){ logx("event: combo ",g_racha); g_dirRacha=true; } }
static void compMuerte(); static void momentos(const u8* yo); static void desMuerte(const u8* e,u32 clase); static void desafioPaso(); static bool desGano(); static int desVida(); static void desReloj(); static void desCabeza(); static void desGolpe(); extern "C" void __cdecl muerteDe(const u8* e,u32 clase){ if(playing()){ sumaRacha(); if(clase==2||clase==5||clase==8){ logs("event: boss"); g_req|=1<<FX_BOSS; } } desMuerte(e,clase); aguMuerte(e,clase); compMuerte(); if(!carrera()||g_fin) return; u32 t=e[0x32E]; bool si=vale(t); if(si) g_validas++; static int n=0; if(n<300){ n++; logx(si?"race: counts, killed with ":"race: does not count, killed with ",t); } }
u32 a_puntaje;
static void muerteGrande(const u8* e,u32 clase){      // lo mismo que hace el juego con un ganado: cuenta, combo, puntos y tiempo de la racha
    logx("map: a story enemy died, type ",e[0x100]); muerteDe(e,clase); ((u32(__cdecl*)(u32,u32))(0x40235B+g_delta))(clase,0); }
extern "C" __declspec(naked) void st_muerte(){ __asm {
    pushad
    push dword ptr [esp+24h]
    push ecx
    call muerteDe
    add esp, 8
    popad
    jmp dword ptr [a_puntaje]
}}
u32 j_6ad590; extern "C" void __cdecl antesDeEnemigos(){ ponEstilo(); }
extern "C" __declspec(naked) void st_enemigos(){ __asm {
    pushad
    call antesDeEnemigos
    popad
    jmp dword ptr [j_6ad590]
}}
u32 j_6ba4a6;
extern "C" u32 __cdecl sinReloj(u8* it){ if((g_modo!=1&&g_modo!=3)||*(u16*)(it+0x78)!=0x73) return 0; it[0x34]&=0xFE; return 1; }    // en la carrera el tiempo se gana matando; en Debe morir no se gana
extern "C" __declspec(naked) void st_item(){ __asm {
    push dword ptr [esp+4]
    call sinReloj
    add esp, 4
    test eax, eax
    jne nada
    push ebp
    mov ebp, esp
    sub esp, 0x24
    jmp dword ptr [j_6ba4a6]
nada: xor eax, eax
    ret
}}
static u32 carreraArma(){ return armaDeEscalon(g_niv); }
static void* bolsa(){ return (void*)(0xC6D754+g_delta); }
static u16 cuantos(u32 id){ return (u16)((Item1)(0x40EF02+g_delta))(bolsa(),id); }
static void llenar(u8* it,u32 id){ u32 am=((MaxAmmo)a_maxAmmo)(id,1); *(u16*)(it+8)=(u16)((*(u16*)(it+8)&7)|((am&0x1FFF)<<3)); }
static void reponer(u32 w){                            // las balas no se terminan
    static const u8 N[][2]={{4,30},{0x18,15},{7,15},{0x20,90},{0x46,6},{0,8},{0x1A,8},{0x6A,90},{0x72,20},{0x11,10}};
    if(w==1||w==2){ u8* it=(u8*)((Item1)a_itemFind)(bolsa(),w); if(it&&*(u16*)(it+2)<5) *(u16*)(it+2)=9; return; }
    u32 a=usa(w); if(a==0xFFFF||cuantos(a)) return; for(int i=0;i<10;i++) if(N[i][0]==a) ((PutInCase)a_putInCase)(a,N[i][1],0);
    if(!cuantos(a)){ u8* it=(u8*)((Item1)a_itemFind)(bolsa(),w); if(it&&!(*(u16*)(it+8)>>3)) llenar(it,w); }          // maletin lleno: directo al cargador
}
static void entregar(void* b){                         // saca lo anterior y deja equipada el arma del escalon
    u32 w=armaDeEscalon(g_niv); ((Item1)a_itemArm)(b,0);
    for(int i=1;i<ESCALONES;i++) for(int k=0;k<24&&((Item1)a_itemFind)(b,ESCALA[i]);k++) ((Item1)a_itemErase)(b,ESCALA[i]);
    static const u8 M[]={4,0x18,7,0x20,0x46,0,0x1A,0x6A,0x72,0x11}; for(int i=0;i<10;i++) for(int k=0;k<20&&cuantos(M[i]);k++) ((Item1)a_itemErase)(b,M[i]);
    if(!w) return;
    ((PutInCase)a_putInCase)(w,w<=2?9:1,0); u8* it=(u8*)((Item1)a_itemFind)(b,w); if(!it){ ((Item2)a_itemGet)(b,w,1); it=(u8*)((Item1)a_itemFind)(b,w); }
    if(it){ if(w>2){ *(u16*)(it+6)=0; llenar(it,w); } ((Item1)a_itemArm)(b,(u32)it); reponer(w); } else logx("race: no room for weapon ",w);
}
static void carreraCero(){ if(g_niv||g_van) logs("race: from the start"); g_niv=0; g_van=0; g_validas=g_contadas=0; g_termino=false; g_desde=0; g_cambia=false; g_fin=false; g_carG=false; relevoCero(); ordenar(false); }
static void carreraInicio(void* self,u32 pl){
    logx(g_azarosa?"game: Random Race, difficulty ":"game: Weapon Race, difficulty ",(u32)g_dif); g_startAt=GetTickCount(); memset(g_seen,0,sizeof(g_seen));
    for(u32 i=0x7C;i<=0x7F;i++) ((Item1)a_itemErase)(self,i); ((Item2)a_itemGet)(self,0x7C,0); for(int i=0;i<DIFI[g_dif].sprays;i++) ((PutInCase)a_putInCase)(5,1,0);
    carreraCero(); ordenar(true);
    entregar(self);                                    // tiene que quedar algo equipado, aunque sea el cuchillo: si no, el juego carga un arma que no existe
}
static void carreraEquipa(u8* yo){
    // mientras se cargan los archivos no hay arma en la mano: todo lo que la mira queda parado y el personaje no se dibuja, como al cerrar el maletin
    u8* G=*(u8**)a_pG; u32 quieto=*(u32*)(G+0x170); if(*(u32*)(G+0x501C)&0x40) ((void(__thiscall*)(void*))(0x402F2C+g_delta))((void*)(0xC6CA50+g_delta));      // estaba mirando por la mira
    u32 dibujo=*(u32*)(G+0x58)&0x40000000; *(u32*)(G+0x170)=0xFF7FFFBF; *(u32*)(G+0x58)|=0x40000000;
    logx("race: switching to ",armaDeEscalon(g_niv)); entregar(bolsa());
    *(u8*)(0xC77488+g_delta)&=~2; ((void(__cdecl*)())(0x402D7E+g_delta))();      // carga el arma equipada y se la pone en la mano
    for(int i=0;i<10;i++){ u8* o=*(u8**)(*(u8**)(yo+0x7D8)+0x34); if(o) ((void(__thiscall*)(u8*))(*(u32**)o)[4])(o); }
    ((void(__thiscall*)(void*,u32))(0x406C26+g_delta))((void*)(0xC4D778+g_delta),0);
    G=*(u8**)a_pG; *(u32*)(G+0x170)=quieto; *(u32*)(G+0x58)=(*(u32*)(G+0x58)&~0x40000000u)|dibujo; logs("race: ready");
}
// Vida: el medidor del juego llega a 2400. Lo que pasa de ahi (o no llega a 1200, que lo dibuja mal) se hace sacando mas o menos dano
static u32 g_vReal=0,g_vPide=0;
static void ponVida(){
    g_vReal=g_vPide=0; if(!playing()||g_ch[g_cur].vida==100) return; static const u16 B[6]={1860,600,1560,1680,2400,1860}; u8* G=*(u8**)a_pG; if(G[0x4FC8]>5) return;
    g_vPide=(u32)B[G[0x4FC8]]*g_ch[g_cur].vida/100; g_vReal=g_vPide<1200?1200:g_vPide>2400?2400:g_vPide; *(u16*)(G+0x4FB4)=*(u16*)(G+0x4FB6)=(u16)g_vReal; logx("health: ",g_vPide); }
static void ganar(int seg){ if(seg>0) darTiempo((u32)seg); }
extern "C" void __cdecl hk_reloj(u32 seg){ ((void(__cdecl*)(u32))a_reloj)(seg); desReloj(); if(seg>=30&&playing()&&!carrera()){ logx("event: clock ",seg); g_req|=1<<FX_CLOCK; } }
static void pedirFoto();
static void momentos(const u8* yo){                    // empezar, curarse, queda poco tiempo (30 s, cuando el juego lo pone en rojo) y se acabo
    static bool poco=false,fin=false; const u8* G=*(u8**)a_pG; if(!playing()||!yo||G[0x20]!=3||*(short*)(G+0x4FB4)<=0) return; float q=*(float*)(0xC4D818+g_delta);
    static u32 antes=0; static bool debil=false; u32 t=GetTickCount(),dt=t-antes; antes=t; bool abierto=*(u32*)(0xC77484+g_delta)!=0;
    if(g_empieza){ poco=fin=debil=g_dirRacha=g_dirVida=false; g_racha=0; g_rachaMs=0; g_rachaGolpe=g_hitAt; g_curo=false; if(++g_empieza>45&&q>0){ g_empieza=0; fin=true; logs("event: start"); g_req|=1<<FX_START; pedirFoto(); } return; }
    if(g_curo&&!*(u32*)(0xC77484+g_delta)){ g_curo=false; logs("event: heal"); g_req|=1<<FX_HEAL; }
    int hp=*(short*)(G+0x4FB4),mx=*(short*)(G+0x4FB6);  // la vida, contra el maximo
    if(hp*4>mx) debil=g_dirVida=false; else if(!debil){ debil=true; logs("event: low health"); g_dirVida=true; }
    if(g_rachaGolpe!=g_hitAt){ g_rachaGolpe=g_hitAt; g_racha=0; g_dirRacha=false; } if(!abierto&&g_racha){ g_rachaMs+=dt>100?100:dt; if(g_rachaMs>8000) g_racha=0; }
    if((g_dirVida||g_dirRacha)&&!abierto&&!g_req&&t-g_hitAt>400&&g_fxHasta-t-1>=3000){      // esperan a que termine de hablar
        if(g_dirVida) g_req|=1<<FX_WEAK; else if(g_rachaMs<3000) g_req|=1<<FX_STREAK; g_dirVida=g_dirRacha=false; }
    if(q>1350) poco=true; else if(poco&&q<900&&q>0&&!aguante()){ poco=false; logs("event: low time"); g_req|=1<<FX_LOW; }
    if(fin&&q<=0){ fin=false; if(!(carrera()&&g_fin)&&!desGano()&&!aguante()){ logs("event: time is up"); g_req|=1<<FX_END; } }
}
// Todo el dano pasa por la misma funcion del juego. Sacarle mas o menos es lo mismo que darles menos o mas vida
u32 a_dano; extern "C" int __cdecl hk_dano(u8* e,int cuanto,int azar,u32 q){
    int vd=carrera()?DIFI[g_dif].vida:desafio()?desVida():100; if(vd!=100&&e[0x100]>=0x10&&cuanto>0){ int v=vd; cuanto=(cuanto*100+v/2)/v; azar=azar*100/v; if(cuanto<1) cuanto=1; }
    if(!e[0x100]&&g_vPide&&g_vPide!=g_vReal&&playing()&&cuanto>0&&cuanto<3000){ cuanto=(int)(((u32)cuanto*g_vReal+g_vPide/2)/g_vPide); azar=(int)((u32)azar*g_vReal/g_vPide); if(cuanto<1) cuanto=1; }
    return ((int(__cdecl*)(u8*,int,int,u32))a_dano)(e,cuanto,azar,q); }
static void carreraPanel(); static void carreraMarca(); static void baseMarca();
static void carreraPaso(){
    u8* yo=*(u8**)(0xC537D4+g_delta); pasosArma(yo); ponEstilo(); momentos(yo); if(yo) cuidaFilo(); if(yo&&desafio()){ desafioPaso(); return; } if(yo&&aguante()){ aguanteReloj(); return; } if(!carrera()) return; u8* G=*(u8**)a_pG; if(!yo||G[0x20]!=3) return; if(*(short*)(G+0x4FB4)<=0){ carreraMarca(); return; }
    u32 t=GetTickCount(); float queda=*(float*)(0xC4D818+g_delta); if(queda<=0){ g_termino=true; carreraMarca(); }
    if(!g_fin&&g_validas>g_contadas){
        int mas=(int)(g_validas-g_contadas); g_contadas=g_validas; int van=g_van+mas;
        if(van<MUERTES){ g_van=van; ganar(DIFI[g_dif].muerte*mas); }
        else{ g_desde=t; if(g_niv+1>=ESCALONES){ g_fin=true; g_van=MUERTES; logs("race: complete"); carreraMarca(); }
            else{ g_niv++; g_van=0; g_cambia=true; ganar(DIFI[g_dif].arma+DIFI[g_dif].muerte*mas); ((void(__cdecl*)(int,int,int,int,int,int))(0x40ADD0+g_delta))(0,0x40,0,0,0,0); } }
    }
    carreraPanel();
    if(g_fin){ if(t-g_desde>2500) { *(float*)(0xC4D818+g_delta)=0; g_termino=true; } return; }                        // gano: se termina el tiempo y va a los resultados
    if(*(u32*)(0xC77484+g_delta)) return;              // maletin abierto
    u32 w=armaDeEscalon(g_niv),eq=*(u16*)(0xC6D764+g_delta); if(eq==0x800) eq=0;
    if(!g_cambia){                                     // uso el lanzacohetes, o la saco desde el maletin
        if(eq!=w&&eq!=1&&eq!=2&&eq!=14){ if(!g_desde) g_desde=t; if(t-g_desde>1200) g_cambia=true; } else { g_desde=0; static u32 cada=0; if(++cada%30==0) reponer(w); } }
    if(!g_cambia) return;
    // solo parado o caminando: ni en el medio de una patada, ni agarrado, ni en una escalera. Si sigue apuntando, se le cambia igual al rato
    u8 g=yo[0xFC],e=yo[0xFD]; bool ya=g==0&&(e<=5||(e==6&&g_desde&&t-g_desde>700)); static int listo=0; if(!ya){ listo=0; return; } if(++listo<3) return; listo=0;
    u32* mira=(u32*)(G+0x501C); if(*mira&0x400) return; u32 bit=*mira&0x40; *mira&=~0x40u; bool puede=(((u32(__cdecl*)())(0x401596+g_delta))()&0xFF)!=0; *mira|=bit; if(!puede) return;
    g_cambia=false; carreraEquipa(yo); g_desde=0;
}

static void cat(char* o,u32 v){ char t[12]; int i=0; do t[i++]=(char)('0'+v%10); while(v/=10); while(*o) o++; while(i) *o++=t[--i]; *o=0; }
// ---------- records propios de cada personaje agregado ----------
// Bin32\\mercenario_records.txt, una linea por personaje: nombre|puntaje de cada mapa|estrellas de cada mapa.
// Los del juego (partida guardada) no se tocan: la pantalla de mapas y la de resultados reciben los del personaje elegido.
struct Tabla{ struct{ u32 puntos,quien,nuevo; } mapa[4]; u32 estrellas[5][4]; };  // como la arma el juego; personajes: Leon, Ada, Krauser, HUNK, Wesker
struct Rec{ u32 puntos[4],est[4]; }; static Rec g_rec[MAXCH];
typedef void(__cdecl* SaveRec)(void*); u32 a_loadRec;
static const char* recPath(){ static char p[340]; join(p,g_dir,"mercenario_records.txt"); return p; }
static int recDe(const u8* l,u32 n){                    // que personaje es la linea
    for(int c=0;c<g_nCh;c++){ u32 k=slen(g_ch[c].name); if(k<n&&l[k]=='|'){ bool ig=true; for(u32 i=0;i<k;i++) if(l[i]!=(u8)g_ch[c].name[i]) ig=false; if(ig) return c; } }
    return -1;
}
static void leerRec(){
    u32 n=0; u8* b=readAll(recPath(),&n); if(!b) return;
    for(u32 a=0;a<n;){ u32 e=a; while(e<n&&b[e]!='\n') e++;
        int c=recDe(b+a,e-a); if(c>=0){ u32 v[8]; int q=0; bool en=false; for(int i=0;i<8;i++) v[i]=0;
            for(u32 i=a+slen(g_ch[c].name)+1;i<e&&q<8;i++){ if(b[i]>='0'&&b[i]<='9'){ if(v[q]<100000000) v[q]=v[q]*10+b[i]-'0'; en=true; } else if(en){ q++; en=false; } }
            for(int i=0;i<4;i++){ g_rec[c].puntos[i]=v[i]>9999999?9999999:v[i]; g_rec[c].est[i]=v[4+i]>5?5:v[4+i]; } }
        a=e+1; }
    freeB(b); logs("records: loaded");
}
static void escribirRec(){                              // conserva las lineas de personajes que hoy no estan
    u32 n=0; u8* b=readAll(recPath(),&n); u8* o=(u8*)VirtualAlloc(0,n+MAXCH*160+16,0x3000,4); if(!o){ freeB(b); return; } u32 m=0;
    for(u32 a=0;b&&a<n;){ u32 e=a; while(e<n&&b[e]!='\n') e++; if(e>a&&recDe(b+a,e-a)<0){ for(u32 i=a;i<e;i++) if(b[i]!='\r') o[m++]=b[i]; o[m++]='\r'; o[m++]='\n'; } a=e+1; }
    for(int c=0;c<g_nCh;c++){ bool hay=false; for(int i=0;i<4;i++) if(g_rec[c].puntos[i]) hay=true; if(!hay) continue;
        char l[160]; join(l,g_ch[c].name,"|"); for(int i=0;i<4;i++){ cat(l,g_rec[c].puntos[i]); u32 k=slen(l); l[k]=i<3?',':'|'; l[k+1]=0; }
        for(int i=0;i<4;i++){ cat(l,g_rec[c].est[i]); if(i<3){ u32 k=slen(l); l[k]=','; l[k+1]=0; } }
        for(u32 i=0;l[i];i++) o[m++]=(u8)l[i]; o[m++]='\r'; o[m++]='\n'; }
    logs(writeAll(recPath(),o,m)?"records: saved":"ERROR: could not save the records"); freeB(b); freeB(o);
}
static int recFila(){ return g_custom&&(*(u8**)a_pG)[0x4FC8]==BASES[g_ch[g_cur].base].pl?BASES[g_ch[g_cur].base].pic:-1; }
// ---------- records de los mapas agregados: mercenario_records_mapas.txt, mapa|personaje|puntos|estrellas ----------
struct RM{ char mapa[64]; char pj[40]; u32 p,e; }; enum { MAXRM=2000 }; static RM* g_rm=0; static int g_nrm=0;
static const char* rmPath(){ static char p[340]; join(p,g_dir,"mercenario_records_mapas.txt"); return p; }
static void leerRM(){
    if(g_rm) return; g_rm=(RM*)VirtualAlloc(0,sizeof(RM)*MAXRM,0x3000,4); if(!g_rm) return; u32 n=0; u8* b=readAll(rmPath(),&n); if(!b) return; b[n]=0;
    for(const char* s=(const char*)b;*s&&g_nrm<MAXRM;){ RM& r=g_rm[g_nrm]; u32 i=0; while(*s&&*s!='|'&&*s!='\n'&&i<63) r.mapa[i++]=*s++; r.mapa[i]=0; bool ok=*s=='|'; if(ok) s++; i=0; while(ok&&*s&&*s!='|'&&*s!='\n'&&i<39) r.pj[i++]=*s++; r.pj[i]=0; ok=ok&&*s=='|';
        if(ok){ s=num(s+1,&r.p); if(*s=='|') num(s+1,&r.e); else r.e=0; if(r.p>9999999) r.p=9999999; if(r.e>5) r.e=5; g_nrm++; }
        while(*s&&*s!='\n') s++; while(*s=='\n'||*s=='\r') s++; }
    freeB(b);
}
static int filaBase(){ u8 pl=(*(u8**)a_pG)[0x4FC8]; for(int i=0;i<5;i++) if(BASES[i].pl==pl) return i; return 0; }
static const char* pjNombre(){ int f=recFila(); return f>=0?g_ch[g_cur].name:BASES[filaBase()].key; }
static RM* rmDe(const char* mapa,bool crear){
    leerRM(); if(!g_rm) return 0; const char* pj=pjNombre(); for(int i=0;i<g_nrm;i++) if(ieq(g_rm[i].mapa,mapa)&&ieq(g_rm[i].pj,pj)) return g_rm+i;
    if(!crear||g_nrm>=MAXRM) return 0; RM& r=g_rm[g_nrm++]; join(r.mapa,mapa,""); join(r.pj,pj,""); r.p=r.e=0; return &r;
}
static void escribirRM(){
    u8* o=(u8*)VirtualAlloc(0,g_nrm*140+16,0x3000,4); if(!o) return; u32 m=0;
    for(int k=0;k<g_nrm;k++){ char l[160]; join(l,g_rm[k].mapa,"|"); u32 z=slen(l); join(l+z,g_rm[k].pj,"|"); cat(l,g_rm[k].p); z=slen(l); l[z]='|'; l[z+1]=0; cat(l,g_rm[k].e); for(u32 i=0;l[i];i++) o[m++]=(u8)l[i]; o[m++]='\r'; o[m++]='\n'; }
    logs(writeAll(rmPath(),o,m)?"map records: saved":"ERROR: could not save the map records"); freeB(o);
}
static int picBase(){ int f=recFila(); return f>=0?f:BASES[filaBase()].pic; }
// los de la competencia van en el mismo archivo que los mapas agregados: "@c" dificultad "/" mapa, los dos desde 1
static RM* rmComp(int i,bool crear){ char k[8]={'@','c',(char)('1'+g_cDif),'/',(char)('1'+i),0}; return rmDe(k,crear); }
static void sinTocar(Tabla* t){ Tabla o; ((SaveRec)a_loadRec)(&o); for(int p=0;p<5;p++) for(int i=0;i<4;i++) t->estrellas[p][i]=o.estrellas[p][i]; }
static void modoRec(Tabla* t); static void modoGuarda();
extern "C" void __cdecl hk_loadRec(Tabla* t){
    ((SaveRec)a_loadRec)(t); if(g_modo){ modoRec(t); return; }
    if(comp()){ int f=picBase(); for(int i=0;i<4;i++){ RM* r=rmComp(i,false); t->mapa[i].puntos=r?r->p:0; t->mapa[i].quien=f; t->mapa[i].nuevo=0; t->estrellas[f][i]=r?r->e:0; } return; }
    if(g_selector?g_pag>0:g_mapa){                      // pantalla de mapas en una pagina agregada, o resultados de un mapa agregado
        int f=picBase(); for(int i=0;i<(g_selector?4:1);i++){ int k=(g_pag-1)*4+i; const char* d=g_selector?(k<g_nMapas?g_mapas[k].dir:0):g_mapaDir; RM* r=d?rmDe(d,false):0;
            t->mapa[i].puntos=r?r->p:0; t->mapa[i].quien=f; t->mapa[i].nuevo=0; t->estrellas[f][i]=r?r->e:0; } return; }
    int f=recFila(); if(f<0) return;
    for(int i=0;i<4;i++){ t->mapa[i].puntos=g_rec[g_cur].puntos[i]; t->mapa[i].quien=f; t->mapa[i].nuevo=0; t->estrellas[f][i]=g_rec[g_cur].est[i]; }
}
extern "C" void __cdecl hk_saveRec(Tabla* t){
    if(g_modo){ modoGuarda(); Tabla o; ((SaveRec)a_loadRec)(&o); for(int p=0;p<5;p++) for(int i=0;i<4;i++) t->estrellas[p][i]=o.estrellas[p][i]; return; }      // los records son de Los Mercenarios
    if(comp()){ int f=picBase(); bool c=false; for(int i=0;i<4;i++){ if(!t->mapa[i].puntos) continue; RM* r=rmComp(i,true); if(!r) continue; if(t->mapa[i].puntos>r->p){ r->p=t->mapa[i].puntos; c=true; logx("competition: new score on map ",(u32)i+1); } if(t->estrellas[f][i]>r->e&&t->estrellas[f][i]<=5){ r->e=t->estrellas[f][i]; c=true; } }
        if(c) escribirRM(); sinTocar(t); return; }      // los del juego no se tocan
    if(g_pr.ya&&g_mapa){ Tabla o; ((SaveRec)a_loadRec)(&o); for(int p=0;p<5;p++) for(int i=0;i<4;i++) t->estrellas[p][i]=o.estrellas[p][i]; return; }      // una prueba no deja records
    if(g_mapa){                                         // los originales no se tocan
        int f=picBase(); RM* r=rmDe(g_mapaDir,true); bool c=false;
        if(r){ if(t->mapa[0].puntos>r->p){ r->p=t->mapa[0].puntos; c=true; } if(t->estrellas[f][0]>r->e&&t->estrellas[f][0]<=5){ r->e=t->estrellas[f][0]; c=true; } if(c) escribirRM(); }
        Tabla o; ((SaveRec)a_loadRec)(&o); for(int p=0;p<5;p++) for(int i=0;i<4;i++) t->estrellas[p][i]=o.estrellas[p][i]; return;
    }
    if(topeMapa()&&!g_custom){ logs("records: not saved in the game with a custom number of enemies"); Tabla o; ((SaveRec)a_loadRec)(&o); for(int p=0;p<5;p++) for(int i=0;i<4;i++) t->estrellas[p][i]=o.estrellas[p][i]; return; }
    int f=recFila(); if(f<0){ if(!g_custom){ baseMarca(); ((SaveRec)a_saveRec)(t); } return; }
    Rec& q=g_rec[g_cur]; bool c=false;
    for(int i=0;i<4;i++){ if(t->mapa[i].puntos>q.puntos[i]){ q.puntos[i]=t->mapa[i].puntos; c=true; logx("records: new score on map ",i+1); } if(t->estrellas[f][i]>q.est[i]&&t->estrellas[f][i]<=5){ q.est[i]=t->estrellas[f][i]; c=true; } }
    if(c) escribirRec();
    Tabla o; ((SaveRec)a_loadRec)(&o); for(int p=0;p<5;p++) for(int i=0;i<4;i++) t->estrellas[p][i]=o.estrellas[p][i];   // el juego cuenta despues las 5 estrellas de los originales
}

// ---------- sonidos ----------
static bool parseWav(const u8* b,u32 n,Wav* w){
    if(n<44||*(const u32*)b!=0x46464952||*(const u32*)(b+8)!=0x45564157) return false;
    u32 p=12; bool fmt=false;
    while(p+8<=n){
        u32 id=*(const u32*)(b+p),len=*(const u32*)(b+p+4); const u8* q=b+p+8;
        if(len>n-p-8) len=n-p-8;
        if(id==0x20746D66&&len>=16){
            u16 tag=*(const u16*)q; w->ch=*(const u16*)(q+2); w->rate=*(const u32*)(q+4);
            if((tag!=1&&tag!=0xFFFE)||*(const u16*)(q+14)!=16||w->ch<1||w->ch>2||w->rate<8000||w->rate>96000) return false;
            fmt=true;
        } else if(id==0x61746164){ if(!fmt) return false; w->s=(const short*)q; w->frames=len/2/w->ch; return w->frames>0; }
        p+=8+len+(len&1);
    }
    return false;
}
static u8* srcSnd(const char* bank,const char* ext,u32* n){
    char r[40],t[40],p[700]; join(t,"\\snd\\",bank); join(r,t,ext); charPath(p,g_cur,r);
    u8* b=readAll(p,n); if(b) return b;
    if(const char* e=vozEstilo()){ r[7]=e[2]; r[8]=e[3]; }
    char q[340]; join(q,g_dir,"..\\BIO4"); join(p,q,r); return readAll(p,n);
}
static float nivelar(const Wav& w);
static u8* wavOf(const char* name,Wav* w){
    char r[48],p[700]; join(r,"\\sonidos\\",name); charPath(p,g_cur,r); u32 n=0; u8* b=readAll(p,&n); if(!b) return 0;
    if(!parseWav(b,n,w)){ logs("sounds: invalid format (use 16-bit PCM WAV):"); logs(name); freeB(b); return 0; }
    logs(name); return b;
}
static u32 leerJuego(const char* nombre,u32* tam);
// Cuerpo del personaje con los movimientos y la lista de sonidos del estilo: se arma al elegirlo, con los archivos del juego, en _armado\\Em.
// Los cinco traen los movimientos en los mismos lugares. HUNK y Wesker se mueven igual que Leon salvo en su golpe (el 33); Ada y Krauser, distinto
static const u8 MOVS[]={24,25,26,28,29,30,31,32,33,38,39,40,43,45,46,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,85,89,94,95,96,97,98,99,125,126,127,128,129,130,131,132};
static void armarCuerpo(){
    const Char& c=g_ch[g_cur]; const char* r=cuerpoDeBase(c); char q[80],po[700]; join(q,"\\_armado",r); charPath(po,g_cur,q); DeleteFileA(po); if(c.mov>4) return;
    int e=c.mov; char v[340],w[32]; join(v,"\\..\\Bin32\\mercenario\\personajes\\",c.dir); join(v+slen(v),r,""); join(w,"\\Em\\",BASES[e].snd); join(w+slen(w),".udas","");
    u32 nu=0,nx=0; g_crudo=true; u8* U=(u8*)leerJuego(v,&nu); bool suyo=false; if(!U){ char m[700]; charPath(m,g_cur,r); suyo=exists(m); join(m+slen(m),".lfs",""); suyo=suyo||exists(m); if(!suyo) U=(u8*)leerJuego(r,&nu); } u8* X=(u8*)leerJuego(w,&nx); g_crudo=false; u8* O=0;
    auto sano=[](const u8* b,u32 n){ if(!b||n<0x1000) return false; const u32* h=(const u32*)b; if(h[11]<0x40||h[11]>=n||h[9]>n-h[11]||(h[19]&&(h[19]<0x400||h[19]>=n))) return false; u32 k=*(const u32*)(b+h[11]); if(k<133||k>400) return false; const u32* t=(const u32*)(b+h[11]+16); for(u32 i=0;i<k;i++) if(t[i]>=h[9]) return false; return true; };
    if(!sano(U,nu)||!sano(X,nx)){ logs("ERROR: style: could not read the bodies"); freeB(U); freeB(X); return; }
    u32 zu=*(u32*)(U+0x2C),lu=*(u32*)(U+0x24),zx=*(u32*)(X+0x2C),lx=*(u32*)(X+0x24),k=*(u32*)(U+zu),kx=*(u32*)(X+zx),fin=(lu+31)&~31u,cambios=0,mal=0; const u32* tx=(const u32*)(X+zx+16);
    u32 su=*(u32*)(U+0x4C),sx=*(u32*)(X+0x4C); bool voz=vozEstilo()!=0&&su&&sx; const u8* S=voz?X+sx:U+su; u32 ls=voz?nx-sx:su?nu-su:0;
    u32 tot=zu+fin+lx+sizeof(MOVS)*32+64+ls; O=(u8*)VirtualAlloc(0,tot,0x3000,4); if(!O){ freeB(U); freeB(X); return; } memcpy(O,U,zu+lu); u32* to=(u32*)(O+zu+16);
    for(u8 m:MOVS){
        if(m>=125&&m<132&&(e==2||c.base==1||c.base==2)) continue;                                             // el cuchillo: el de Krauser es el brazo
        u32 i=m,j=m; if(e==1&&c.base!=1) j=m==81?79:m==82?80:m; if(c.base==1&&e!=1){ if(m==81||m==82) continue; j=m==79?81:m==80?82:m; }
        const char *a=(const char*)(U+zu+16+4*k+4*i),*b=(const char*)(X+zx+16+4*kx+4*j); if(!(ieqn(a,"FCV",3)||ieqn(a,"SEQ",3))||!ieqn(b,a,3)){ mal++; continue; }
        u32 f=lx; for(u32 y=0;y<kx;y++) if(tx[y]>tx[j]&&tx[y]<f) f=tx[y]; u32 n=f-tx[j]; if(to[i]+n<=lu){ bool ig=true; for(u32 y=0;y<n&&ig;y++) ig=U[zu+to[i]+y]==X[zx+tx[j]+y]; if(ig) continue; }
        memcpy(O+zu+fin,X+zx+tx[j],n); to[i]=fin; fin=(fin+n+31)&~31u; cambios++;
    }
    if(ls) memcpy(O+zu+fin,S,ls); *(u32*)(O+0x24)=fin; if(su) *(u32*)(O+0x4C)=zu+fin;
    if(cambios||voz){ char d[700]; charPath(d,g_cur,"\\_armado"); CreateDirectoryA(d,0); charPath(d,g_cur,"\\_armado\\Em"); CreateDirectoryA(d,0); logs(writeAll(po,O,zu+fin+ls)?"style: body built":"ERROR: style: could not write the body"); logs(BASES[e].key); logx("  moves changed ",cambios); }
    if(mal) logx("  moves that do not match ",mal); freeB(U); freeB(X); freeB(O);
}
static void prepare(){                                 // arma _armado\snd con los .wav de la carpeta sonidos
    Char& c=g_ch[g_cur];
    if(!c.loaded){                                     // quedan en memoria mientras el juego este abierto
        c.loaded=true; static const char* const F[FX_N]={"golpe.wav","muerte.wav","headshot.wav","rompecuello.wav","granada.wav","agarre.wav","patada.wav","suplex.wav","rodillazo.wav","palma.wav","patada2.wav","inicio.wav","curarse.wav","jefe.wav","reloj.wav","poco_tiempo.wav","se_acabo.wav","racha.wav","poca_vida.wav","respiracion.wav","esfuerzo.wav"};
        for(int i=0;i<FX_N;i++){ if(!wavOf(F[i],&c.fx[i])) c.fx[i].s=0; c.nivel[i]=nivelar(c.fx[i]); }
        static const char* const M[3]={".mp3",".wav",".wma"}; char r2[24],p2[700];
        for(int i=0;i<3&&!c.music[0];i++){ join(r2,"\\musica",M[i]); charPath(p2,g_cur,r2); if(exists(p2)){ join(c.music,M[i],""); logs(r2+1); } }
    }
    const char* bank=BASES[g_ch[g_cur].base].snd; char r[64],t[64],px[700],pb[700];
    join(t,"\\_armado\\snd\\",bank); join(r,t,".xwb"); charPath(px,g_cur,r); join(r,t,".xsb"); charPath(pb,g_cur,r);
    DeleteFileA(px); DeleteFileA(pb);
    static Wav use[256]; static u8* mem[100]; memset(use,0,sizeof(use)); memset(mem,0,sizeof(mem));
    u32 n=0,m=0; u8 *src=0,*xsb=0,*out=0; int changed=0;
    for(int k=0;k<100;k++){ char d[8]={(char)('0'+k/10),(char)('0'+k%10),'.','w','a','v',0}; mem[k]=wavOf(d,&use[k]); if(mem[k]) changed++; else use[k].s=0; }
    if(changed){
        src=srcSnd(bank,".xwb",&n); xsb=srcSnd(bank,".xsb",&m);
        const u32* seg=(const u32*)(src+12); u32 cnt=0;
        if(!src||!xsb||n<200||*(const u32*)src!=0x444E4257||(cnt=*(const u32*)(src+seg[0]+4))>256||*(const u32*)(src+seg[0]+72)!=24||seg[8]+seg[9]>n) logs("sounds: unexpected bank");
        else {
            u32 tot=0; bool ok=true;
            for(u32 i=0;i<cnt;i++){ const u32* e=(const u32*)(src+seg[2]+i*24); if(e[2]+e[3]>seg[9]) ok=false; tot+=((use[i].s?use[i].frames*2:e[3])+3)&~3u; }
            if(ok) out=(u8*)VirtualAlloc(0,seg[8]+tot+16,0x3000,4);
            if(out){
                memcpy(out,src,seg[8]); u32 off=0;
                for(u32 i=0;i<cnt;i++){
                    u32* e=(u32*)(out+seg[2]+i*24); u8* dst=out+seg[8]+off; u32 len;
                    if(use[i].s){
                        const Wav& v=use[i]; short* o=(short*)dst; len=v.frames*2;
                        for(u32 k=0;k<v.frames;k++) o[k]=v.ch==1?v.s[k]:(short)(((int)v.s[2*k]+v.s[2*k+1])/2);
                        e[0]=(e[0]&15)|(v.frames<<4); e[1]=(1<<2)|(v.rate<<5)|(2u<<23)|0x80000000u; e[4]=0; e[5]=0;
                    } else { len=e[3]; memcpy(dst,src+seg[8]+e[2],len); }
                    e[2]=off; e[3]=len; off+=(len+3)&~3u;
                }
                ((u32*)(out+12))[9]=tot;
                char d[700]; charPath(d,g_cur,"\\_armado"); CreateDirectoryA(d,0); charPath(d,g_cur,"\\_armado\\snd"); CreateDirectoryA(d,0);
                bool w1=writeAll(px,out,seg[8]+tot), w2=w1&&writeAll(pb,xsb,m);
                if(w1&&!w2) DeleteFileA(px);
                logs(w2?"sounds: bank built":"sounds: could not write the bank");
            } else logs("sounds: invalid bank");
        }
    }
    freeB(src); freeB(xsb); freeB(out); for(int i=0;i<100;i++) freeB(mem[i]);
}
// ---------- efectos, musica y vigilancia de la vida (hilo propio) ----------
struct WFX{ u16 tag,ch; u32 rate,avg; u16 align,bits,cb; };
struct WHDR{ char* data; u32 len,rec,user,flags,loops; void* next; u32 res; };
struct Voice{ void* h; WHDR hdr; short* buf; };
static Voice g_v[8]; 
static volatile int g_hp=0;
enum { M_NONE, M_PLAY, M_FADE, M_STOP }; static volatile int g_mcmd=0,g_mchar=0; static volatile u32 g_mfade=0; static volatile bool g_mon=false;
static volatile u32 g_kickAt=0;
static const u32 MY_STREAM=0x7AB10001;

// ---------- volumen parejo ----------
// Todo lo agregado suena tan fuerte como lo del juego. Sus cinco temas de Mercenarios miden -9,4 LUFS de promedio, el banco los baja 12 dB y su ficha
// los toca a 87 de 127; las voces de los personajes miden -10 dB, con los mismos 12 menos. La tabla de 127 pasos a dB es la del juego (0xC2A3E8), y las
// opciones de musica y de efectos tambien cuentan: lo que se baja ahi baja lo agregado
static float diez(float x){ float y=x*3.321928f; if(y<-120.f) return 0; int n=(int)y; if(y<(float)n) n--; float f=y-(float)n,p=1.f+f*(.6931472f+f*(.2402265f+f*(.0555041f+f*.0096181f))); u32 b=(u32)(n+127)<<23; return p*__builtin_bit_cast(float,b); }      // 10 elevado a x
static float paso127(int v){ if(v<=0) return 0; if(v>127) v=127; return diez((float)((const int*)(0xC2A3E8+g_delta))[v]*.003111f); }
static int opcion(u32 a,u32 b){ int x=*(short*)(a+g_delta)>>8,y=*(short*)(b+g_delta)>>8; if(x<0||x>127) x=127; if(y<0||y>127) y=127; return x*y/127; }
static int volMusica(const Char& c){ float l=c.fuerza?c.fuerza*.1f:10.f; float a=diez((l-21.4f)/20.f)*paso127(87*opcion(0x123C080,0x123C088)/127)*1000.f; return a>=1000.f?1000:(int)(a+.5f); }
static float nivelar(const Wav& w){                    // cuanto hay que cambiar un sonido propio para que quede como una voz del juego: se mide lo que suena, sin los silencios
    if(!w.s||!w.frames) return 0; u32 paso=w.rate/20; if(!paso) paso=1; float mx=0; int pico=1; for(int v=0;v<2;v++){ float suma=0; u32 c=0;
        for(u32 i=0;i==0||i+paso<=w.frames;i+=paso){ u32 m=w.frames-i<paso?w.frames-i:paso; float e=0; for(u32 k=0;k<m;k++){ int x=w.s[(i+k)*w.ch]; e+=(float)x*(float)x; if(x<0) x=-x; if(x>pico) pico=x; } e/=(float)m; if(!v){ if(e>mx) mx=e; } else if(e>=mx*.05f){ suma+=e; c++; } }
        if(v&&c&&suma>0){ float r=suma/(float)c; float q=r; __asm{ fld q } __asm{ fsqrt } __asm{ fstp q } float g=5190.f/q,t=31000.f/(float)pico; return g<t?g:t; } }      // 5190 de 32768: -16 dB. Al nivel exacto de las voces del juego (-23) no se escuchaban entre las explosiones
    return 1.f; }
static void playFx(const Char& c,int k){
    const Wav& w=c.fx[k]; if(!w.s) return;
    for(int i=0;i<8;i++) if(g_v[i].h&&(g_v[i].hdr.flags&1)){ waveOutUnprepareHeader(g_v[i].h,&g_v[i].hdr,sizeof(WHDR)); waveOutClose(g_v[i].h); freeB((u8*)g_v[i].buf); g_v[i].h=0; }
    Voice* v=0; for(int i=0;i<8&&!v;i++) if(!g_v[i].h) v=&g_v[i]; if(!v) return;
    u32 n=w.frames*w.ch; v->buf=(short*)VirtualAlloc(0,n*2,0x3000,4); if(!v->buf) return;
    int o=opcion(0x123C082,0x123C08A); float g=c.nivel[k]*(o?paso127(o):1.f); for(u32 i=0;i<n;i++) v->buf[i]=(short)(int)((float)w.s[i]*g);
    WFX f; memset(&f,0,sizeof(f)); f.tag=1; f.ch=(u16)w.ch; f.rate=w.rate; f.bits=16; f.align=(u16)(w.ch*2); f.avg=w.rate*f.align;
    int e=waveOutOpen(&v->h,0xFFFFFFFF,&f,0,0,0);
    if(e){ logx("effects: could not open the audio, error ",e); v->h=0; freeB((u8*)v->buf); return; }
    memset(&v->hdr,0,sizeof(WHDR)); v->hdr.data=(char*)v->buf; v->hdr.len=n*2;
    { u32 d=w.rate?w.frames/(w.rate/100+1)*10:0; g_fxHasta=GetTickCount()+(d<400?400:d>3000?3000:d); }
    waveOutPrepareHeader(v->h,&v->hdr,sizeof(WHDR)); waveOutWrite(v->h,&v->hdr,sizeof(WHDR));
}
static int mci(const char* s){ return mciSendStringA(s,0,0,0); }
static void musicStop(){ if(g_mon){ mci("stop merc_bgm"); mci("close merc_bgm"); g_mon=false; } }
static void musicVol(u32 v){ char b[64]; join(b,"setaudio merc_bgm volume to ",""); cat(b,v); mci(b); }
static int g_volM=0;
static void musicStart(int ch){
    musicStop(); char r[24],p[700],b[800]; join(r,"\\musica",g_ch[ch].music); charPath(p,ch,r);
    char t[760]; join(t,"open \"",p); join(b,t,"\" type mpegvideo alias merc_bgm");
    int e=mci(b); if(e){ logx("music: could not be opened, error ",e); return; }
    g_mon=true; g_volM=volMusica(g_ch[ch]); musicVol(g_volM); logx("music: volume ",g_volM); e=mci("play merc_bgm from 0"); logs(e?"music: did not start":"music: playing");
}
static bool playing();
static volatile u32 g_grabAt=0;                        // ultimo cuadro en que un enemigo lo tenia agarrado
static int granadas(){                                 // de mano, incendiarias y cegadoras que quedan en el maletin
    const u8* m=(const u8*)(0xC6D754+g_delta); const u8* it=*(const u8**)(m+0x14); int n=*(const int*)(m+0x1C); if(!it||n<=0||n>1000) return -1;
    int t=0; for(int i=0;i<n;i++,it+=14){ u16 id=*(const u16*)it; if((it[4]&1)&&it[5]==m[0x13]&&(id==1||id==2||id==14)) t+=*(const u16*)(it+2); }
    return t;
}
static u32 __stdcall worker(void*){
    u32 lastLoop=0,gone=0,fadeT=0,fadeLen=0; int hp=0,dead=0; u32 deadT=0,gota=0,ultimo=0; int nade=-1;
    for(;;){
        Sleep(8); char msg[32]; while(PeekMessageA(msg,0,0,0,1)) DispatchMessageA(msg);
        u32 t=GetTickCount(); bool on=playing(); const Char& c=g_ch[g_cur];
        long q=g_req; if(q){ g_req&=~q; if(on) for(int k=0;k<FX_N;k++) if(q&(1<<k)) playFx(c,k); }
        // vida: baja -> golpe; llega a cero -> muerte
        bool room=on&&*(u32*)(0xC537D4+g_delta)&&t-g_startAt>3000;
        // al salir de la partida el juego pasa a otro estado (3 = jugando) y borra la vida y la vida maxima: eso no es una muerte
        if(room){ u8* G=*(u8**)a_pG; if(G[0x20]!=3||*(short*)(G+0x4FB6)<=0) room=false; }
        int now=on?*(short*)(*(u8**)a_pG+0x4FB4):0;
        if(!room){ hp=now; dead=0; }
        else if(now<=0){ if(hp>0){ dead=1; deadT=t; } else if(dead==1&&t-deadT>=48){ dead=2; logs("event: death"); playFx(c,FX_DIE); } hp=now; }
        else { if(now<hp){                              // el fuego y otros danos seguidos sacan de a poquito en cada cuadro: suenan una sola vez, al empezar
                  g_hitAt=t; bool goteo=hp-now<=15,suena=!goteo||(t-gota>1500&&t-ultimo>1500); if(goteo) gota=t;
                  if(suena){ ultimo=t; logx(goteo?"event: burn, health ":"event: hit, health ",now); if((!c.fx[FX_GRAB].s||!g_grabAt||t-g_grabAt>400)&&!(g_susK==FX_HIT&&t-g_susT<500)) playFx(c,FX_HIT); } }   // si esta agarrado, no se encima
              else if(now>hp&&hp>0) g_curo=true; hp=now; dead=0; }
        g_hp=hp;
        // granada: baja la cantidad sin tener el maletin abierto
        int gn=room&&now>0&&!*(u32*)(0xC77484+g_delta)?granadas():-1;
        if(gn>=0&&nade>gn){ logx("event: grenade, left ",gn); playFx(c,FX_NADE); } nade=gn;
        // musica
        int m=g_mcmd; if(m){ g_mcmd=0; if(m==M_PLAY){ fadeLen=0; musicStart(g_mchar); } else if(m==M_FADE&&g_mon){ fadeT=t; fadeLen=g_mfade?g_mfade:1; } else if(m==M_STOP){ fadeLen=0; musicStop(); } }
        if(g_mon){
            if(!on){ if(!gone) gone=t; else if(t-gone>1000){ musicStop(); gone=0; } } else gone=0;
            if(fadeLen){ u32 d=t-fadeT; if(d>=fadeLen){ fadeLen=0; musicStop(); } else if(t-lastLoop>40){ lastLoop=t; musicVol(volMusica(g_ch[g_mchar])*(fadeLen-d)/fadeLen); } }
            else if(t-lastLoop>120){ lastLoop=t; int nv=volMusica(g_ch[g_mchar]); if(nv!=g_volM){ g_volM=nv; musicVol(nv); } char st[32]; st[0]=0; mciSendStringA("status merc_bgm mode",st,31,0); if(low((u8)st[0])=='s'&&low((u8)st[1])=='t') mci("play merc_bgm from 0"); }
        }
    }
}
// musica del juego: canal 0, temas 3D/3F-42 = los de cada personaje en Mercenarios
typedef u32(__cdecl* StrPlay)(int,u32,u32,u32,u32,u32);
typedef int(__cdecl* StrCmd)(u32,u32,u32,u32);
u32 a_strPlay,a_strCmd,a_sndCall;
extern "C" u32 __cdecl hk_strPlay(int ch,u32 id,u32 a,u32 b,u32 c,u32 d){
    if(ch==0){
        bool theme=id==0x3D||(id>=0x3F&&id<=0x42);
        if(theme&&playing()&&g_ch[g_cur].music[0]){ g_mchar=g_cur; g_mcmd=M_PLAY; return MY_STREAM; }
        if(g_mon||g_mcmd==M_PLAY) g_mcmd=M_STOP;
    }
    return ((StrPlay)a_strPlay)(ch,id,a,b,c,d);
}
extern "C" int __cdecl hk_strCmd(u32 h,u32 cmd,u32 time,u32 v){
    if(h!=MY_STREAM) return ((StrCmd)a_strCmd)(h,cmd,time,v);
    if(cmd==8) g_mcmd=M_STOP; else if(cmd==4&&!v){ g_mfade=time*1000/60; g_mcmd=M_FADE; }
    return 1;
}
// voces de la base (canal 1): se callan cuando el personaje tiene las suyas
// sonidos que son la voz (los que cambian los mods de personajes): 4 7-D 10 25-27 35-37 39 3D 43 45 48 4A 4C
static const u32 VOZ[3]={0x00013F90,0x22E000E0,0x00001528};
typedef u32(__cdecl* SndCall)(u32,u32,void*,u32,u32,void*);
// Un mismo quejido del juego se usa en muchos momentos (el 3D es el del agarre, el del rodillazo y el del rompecuello). Los que llegan sin que haya pasado
// nada de lo que el mod vigila se cambian por el sonido propio al que corresponden, asi nunca se escucha a la base. Los numeros quieren decir lo mismo en los cinco:
// 4, 7, 4A y 4C golpes; 35, 39 y 3D agarrado; 43 y 48 un esfuerzo; 10, 4D y 4E el grito de un ataque; 25 a 27 respira agitado, quieto con menos de un tercio de la vida
static int vozDe(const Char& c,u32 n){
    if(n==4||n==7||n==0x4A||(n==0x4C&&(estilo(g_cur)==0||estilo(g_cur)==3))) return FX_HIT;
    if(n==0x35||n==0x39||n==0x3D) return FX_GRAB;
    if(n==0x43||n==0x48) return c.fx[FX_FORCE].s?FX_FORCE:FX_KICK;
    if(n==0x10||n==0x4D||n==0x4E) return n!=0x4D&&c.fx[FX_FORCE].s?FX_FORCE:FX_KICK;
    return n>=0x25&&n<=0x27?FX_BREATH:-1; }
// El quejido del regenerador (avisos 0x38 a 0x3A) a veces se lanza de nuevo en cada cuadro y se apilan decenas. Mientras los pedidos vengan pegados suena
// uno solo. De los demas enemigos no se toca nada: se anota si alguno repite asi, y desde donde
struct Repite{ void* e; u32 no,t,h,n; bool dicho; }; static Repite g_rep[24];
static bool repetido(u32 no,u32 id,void* e,u32 ra,Repite*& r){
    bool q=id==0x36&&no>=0x38&&no<=0x3A; u32 c=q?0x38:no,t=GetTickCount(); r=0; Repite* v=&g_rep[0];
    for(int i=0;i<24;i++){ if(g_rep[i].e==e&&g_rep[i].no==c){ r=&g_rep[i]; break; } if(t-g_rep[i].t>t-v->t) v=&g_rep[i]; }
    if(!r){ r=v; r->e=e; r->no=c; r->h=0; r->n=0; r->dicho=false; r->t=t; return false; }
    bool pega=t-r->t<(q?250u:70u); r->t=t; if(!pega){ r->n=0; return false; }
    static u32 k=0; if(++r->n>=6&&!r->dicho&&k<12){ r->dicho=true; k++; logx("sound repeated without stopping, enemy type ",id); logx("  sound ",no); logx("  from ",ra-g_delta); logx("  state ",*(u32*)((u8*)e+0xFC)); }
    return q; }
extern "C" u32 __cdecl hk_sndCall(u32 blk,u32 no,void* pos,u32 id,u32 fl,void* mod){
    Repite* rep=0; if((blk&0xFFFF)==8&&mod&&(u8)id>=0x10&&(playing()||g_mapa)&&repetido(no&0xFFFF,(u8)id,mod,(u32)__builtin_return_address(0),rep)) return rep->h;
    if((blk&0xFFFF)==1&&playing()){
        const Char& c=g_ch[g_cur]; u32 n=no&0xFFFF; bool mute=n==0x4D&&estilo(g_cur)!=c.base&&!vozEstilo();   // el grito del golpe es del estilo y el banco es el del modelo
        if(c.fx[FX_DIE].s&&(n==0xC||n==0xD||n==0x40||(n==0x26&&*(short*)(*(u8**)a_pG+0x4FB4)<=0))) mute=true;
        if(c.fx[FX_HIT].s&&(n==4||n==7||n==8||n==9||n==0xA||n==0xB||n==0x12||n==0x16||n==0x4A||n==0x4B||n==0x4C)){
            int now=*(short*)(*(u8**)a_pG+0x4FB4); if(now<g_hp||GetTickCount()-g_hitAt<500) mute=true;
        }
        if(c.fx[FX_HIT].s&&n>=8&&n<=0xB) mute=true;                                                  // quejidos de golpe: a veces suenan antes de que baje la vida
        if(c.fx[g_kickFx].s&&(n==0x10||n==0x4D||n==0x35||n==0x3D||n==0x43||n==0x48)&&g_kickAt&&GetTickCount()-g_kickAt<1500) mute=true;  // esfuerzo de la patada
        if(c.fx[FX_NECK].s&&n==0x3D&&g_cuelloT&&GetTickCount()-g_cuelloT<1500) mute=true;
        if(c.fx[FX_GRAB].s&&(n==0x3D||n==0x39||n==0x35)&&g_grabAt&&GetTickCount()-g_grabAt<600) mute=true;    // forcejeo
        // un personaje no habla dos veces a la vez: mientras suena (o esta por sonar) una frase propia, no se escuchan las de la base ni las del modelo
        if(n<0x50&&(VOZ[n>>5]>>(n&31)&1)){
            long q=g_req; bool viene=false; for(int k=0;k<FX_N;k++) if((q>>k&1)&&c.fx[k].s) viene=true;
            u32 r=g_fxHasta-GetTickCount(); if(viene||(r&&r<=3000)) mute=true;
        }
        bool cambia=false; int k=mute?-1:vozDe(c,n);
        if(k>=0){ u32 t=GetTickCount(); int vida=*(short*)(*(u8**)a_pG+0x4FB4);
            if(vida<=0){ if(c.fx[FX_DIE].s) mute=true; }                                             // ya viene la de la muerte
            else if(c.fx[k].s){ mute=true; if(g_susK!=k||t-g_susT>1200){ cambia=true; g_susT=t; g_susK=k; g_req|=1<<k; } }
            else if(k==FX_BREATH&&c.fx[FX_HIT].s) mute=true; }                                       // con voz propia y sin respiracion propia, mejor nada que la de otro
        if(n<256&&g_seen[n]<3){ g_seen[n]++; logx(cambia?"replaced voice ":mute?"muted voice ":"voice ",n); }
        if(mute) return 0;
    }
    u32 h=((SndCall)a_sndCall)(blk,no,pos,id,fl,mod); if(rep) rep->h=h; return h;
}
extern "C" void __cdecl onHeadshot(){
    desCabeza();
    static u32 last=0; if(!playing()) return;
    u32 t=GetTickCount(); if(last&&t-last<8000) return; last=t; logs("event: headshot"); g_req|=1<<FX_HEAD;      // con varios seguidos la frase cansa: una cada 8 segundos
}
extern "C" void __cdecl onNeck(){ if(playing()){ g_cuelloT=GetTickCount(); logs("event: neck breaker"); g_req|=1<<FX_NECK; } }
u32 j_4572e8,j_grab;
// el juego pone al jugador a hacer una accion sobre un enemigo; las que van en FN son las patadas de cada personaje
typedef void(__cdecl* Accion)(void*,u32); u32 a_accion;
extern "C" void __cdecl hk_accion(void* en,u32 fn){
    u32 f=fn-g_delta;
    int k=f==0x449D80?(estilo(g_cur)==1&&(u32)__builtin_return_address(0)==0x4573BF+g_delta?FX_KICK2:FX_KICK):f==0x433E40?FX_KICK:f==0x434AD0?FX_PALM:f==0x434590?FX_KNEE:f==0x4343A0?FX_SUPLEX:-1;
    if(k>=0) desGolpe();
    if(k>=0&&playing()){ static const char* const N[]={"kick","suplex","knee strike","palm strike","second kick"}; u32 t=GetTickCount(); if(!g_kickAt||t-g_kickAt>400){ logs("event: melee move"); logs(N[k-FX_KICK]); if(k==FX_KICK2&&!g_ch[g_cur].fx[k].s) k=FX_KICK; g_kickFx=k; g_req|=1<<k; } g_kickAt=t; }
    ((Accion)a_accion)(en,fn);
}
// accion "rompecuello", solo la tienen los que usan de base a HUNK
extern "C" __declspec(naked) void st_neck(){ __asm {
    pushad
    call onNeck
    popad
    mov eax, dword ptr [ebp+8]
    push 0x1e
    jmp dword ptr [j_4572e8]
}}
// el juego pide apretar botones para soltarse: lo llama en cada cuadro mientras dura el agarre
extern "C" void __cdecl onGrab(){
    if(!playing()) return; u32 t=GetTickCount(); if(!g_grabAt||t-g_grabAt>1000){ logs("event: grab"); if(!(g_susK==FX_GRAB&&t-g_susT<1000)) g_req|=1<<FX_GRAB; } g_grabAt=t;
}
extern "C" __declspec(naked) void hk_grab(){ __asm {
    pushad
    call onGrab
    popad
    jmp dword ptr [j_grab]
}}
u32 j_452cb3,j_452cbb;
// punto donde la cabeza ya exploto; 0 y 1 = disparo, 2 y 3 = golpes cuerpo a cuerpo
extern "C" __declspec(naked) void st_headshot(){ __asm {
    cmp dword ptr [ebp+8], 1
    ja go
    pushad
    call onHeadshot
    popad
go: mov eax, dword ptr [ebp+8]
    dec eax
    je z
    jmp dword ptr [j_452cb3]
z:  jmp dword ptr [j_452cbb]
}}

// ---------- imagenes: nombre bajo la barra de vida ----------
static u32 cartelDe(u32 pl){ static const u8 C[6]={0x40,0x41,0x42,0x45,0x43,0x44}; return C[pl<6?pl:0]; }      // la pieza del medidor de vida con el nombre de cada uno: HUNK, Krauser y Wesker no van en orden
struct Pic{ void* tex; u8* orig; u32 size; int shown; };
static Pic g_pic[5]={ {0,0,0,-1},{0,0,0,-1},{0,0,0,-1},{0,0,0,-1},{0,0,0,-1} };
// cada imagen existe en tres versiones: ImagePackHD .lfs (la que usa el juego), ImagePack .lfs y .pack suelto
static const u16 LUGAR[5]={302,299,271,303,272};       // y su lugar en el paquete 07000000, que es el mismo en el HD Project aunque la imagen sea otra
static const struct{ u32 size,hash; } PV[5][3]={
    {{11088,0xE9C6452D},{6336,0xC8BEEA17},{8320,0xBF207456}},
    {{38124,0xB3547FE7},{9564,0xF8DF28B9},{9648,0xC3F12BEF}},
    {{83820,0xAFA852FA},{20988,0x915F3487},{21072,0x9C7EB651}},
    {{51180,0xFC4E2F8D},{12828,0x866ACA19},{12912,0x8FEE5FEE}},
    {{70764,0xAB4B0CDD},{17724,0x77547C45},{17808,0x513D7D5D}} };
static u32 fnv(const u8* p,u32 n){ u32 h=2166136261u; while(n--) h=(h^*p++)*16777619u; return h; }
typedef int(__stdcall* LoadSurf)(void*,const void*,const void*,const void*,u32,const void*,u32,u32,void*);
typedef u32(__stdcall* TexLevels)(void*); typedef int(__stdcall* TexSurf)(void*,u32,void**); typedef u32(__stdcall* Unk)(void*);
static bool paint(void* tex,const u8* data,u32 n){
    static LoadSurf f=0; if(!f){ void* m=GetModuleHandleA("d3dx9_43.dll"); if(m) f=(LoadSurf)GetProcAddress(m,"D3DXLoadSurfaceFromFileInMemory"); if(!f) return false; }
    void** vt=*(void***)tex; u32 lv=((TexLevels)vt[13])(tex); bool ok=lv>0;
    for(u32 i=0;i<lv;i++){ void* s=0; if(((TexSurf)vt[18])(tex,i,&s)||!s) return false; if(f(s,0,0,data,n,0,3,0,0)) ok=false; ((Unk)(*(void***)s)[2])(s); }
    return ok;
}
// los cinco originales llevan un nombre propio en Mercenarios: el del juego es chico y se ve borroso. Mismo tamano y lugar que los agregados
static bool nombreRuta(char* p,int b){                 // b: cuerpo de quien se juega
    if(playing()){ charPath(p,g_cur,"\\nombre.png"); return true; } if(!(*(u32*)(*(u8**)a_pG+0x54)&0x40000000)) return false; join(p,g_dir,"mercenario\\mapas\\_comun\\nombre_"); join(p+slen(p),BASES[b].key,".png"); return exists(p); }
extern "C" void __cdecl names(){                       // al armar la barra de vida, en cualquier modo de juego
    bool on=playing(),ca=carrera(); u8 pl=(*(u8**)a_pG)[0x4FC8];
    for(int b=0;b<5;b++){
        Pic& q=g_pic[b]; if(q.shown==-3&&(desafio()||aguante()||(ca&&BASES[b].pl!=pl))) continue; char p[700]; int want=on?g_ch[g_cur].base==b?g_cur:-1:BASES[b].pl==pl&&nombreRuta(p,b)?1000+b:-1;
        if(!q.tex){ static bool said=false; if(want>=0&&!said){ said=true; logs("name: game image not found"); } continue; }
        u8* img=0; u32 n=0;
        if(want>=0){ if(want<1000) charPath(p,want,"\\nombre.png"); img=readAll(p,&n); if(!img) want=-1; }
        if(want!=q.shown){ ((void(__cdecl*)())(0x403C0B+g_delta))(); bool ok=(img||q.orig)&&paint(q.tex,img?img:q.orig,img?n:q.size); ((void(__cdecl*)())(0x407068+g_delta))();   // candado de D3D del juego
            logs(ok?"name: image replaced":"name: could not replace the image"); q.shown=ok?want:-2; }
        freeB(img);
    }
}
static void sonido(int s);
#include "desafio.h"
#include "cupo.h"
#include "sonidos.h"
#include "aguante.h"
#include "relevo.h"
#include "avance.h"
template<class... A> static int vt(void* o,int k,A... a){ typedef int(__stdcall* F)(void*,A...); return ((F)(*(void***)o)[k])(o,a...); }
static void suelta(void* o){ if(o) vt(o,2); }
typedef int(__stdcall* MakeTex)(void*,const u8*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,void*,void*,void**); static void sonido(int s);
#include "marcas.h"
#include "ayuda.h"
#include "tamano.h"
#include "mira.h"
#include "agarre.h"
#include "texturas.h"
#include "foto.h"
static bool desGano(){ return desafio()&&g_d.fin; } static bool desTermino(){ return g_d.termino; } static int desVida(){ return DES[g_dDif].vida; } static void desReloj(){ if(desafio()) g_d.relojes++; } static bool pideJefe(){ return g_pideJefe&&desafio(); } static void salioJefe(){ g_pideJefe=false; }
static void desCabeza(){ if(!desafio()) return; u32 t=GetTickCount(); if(!g_d.cabT||t-g_d.cabT>60) g_d.cabezas++; g_d.cabT=t; } static void desGolpe(){ if(!desafio()) return; u32 t=GetTickCount(); if(!g_d.golpeT||t-g_d.golpeT>700) g_d.golpes++; g_d.golpeT=t; }
#include "fondo.h"
// ---------- imagenes propias del menu: icono.png, retrato.png (con nombre_menu.png encima) ----------
// Se crean como texturas del juego en casilleros libres del final de su tabla, atadas al mismo paquete que las originales:
// cuando el juego descarta las del menu, descarta tambien estas.
typedef int(__stdcall* TexLock)(void*,u32,void*,void*,u32); typedef int(__stdcall* TexUnlock)(void*,u32);
struct Propia{ u32 obj[8]; void* tex; u32 slot; bool no; };
static Propia g_img[MAXCH][3]; static u32 g_nada[4];
static void* pngTex(int c,const char* f,u32 w,u32 h){
    char p[700]; charPath(p,c,f); u32 n=0; u8* b=readAll(p,&n); if(!b) return 0;
    void* t=0; int r=(*(MakeTex*)(0x170CD18+g_delta))(*(void**)(0x10E92A8+g_delta),b,n,w,h,1,0,0x15,1,0xFFFFFFFF,0xFFFFFFFF,0,0,0,&t);
    freeB(b); if(r<0||!t){ logs("image: could not be read"); logs(f); return 0; } return t;
}
static void mezclar(void* a,void* b,u32 w,u32 h){        // pone b encima de a
    struct R{ int pitch; u8* p; } x={0,0},y={0,0}; void** va=*(void***)a; void** vb=*(void***)b;
    if(((TexLock)va[19])(a,0,&x,0,0)<0) return;
    if(((TexLock)vb[19])(b,0,&y,0,0x10)>=0){
        for(u32 j=0;j<h;j++){ u8* d=x.p+x.pitch*j; const u8* s=y.p+y.pitch*j;
            for(u32 i=0;i<w;i++,d+=4,s+=4){ u32 k=s[3]; if(!k) continue; u32 o=k*255+d[3]*(255-k);      // o = opacidad final x255
                for(int c=0;c<3;c++) d[c]=(u8)((s[c]*k*255+d[c]*d[3]*(255-k)+o/2)/o); d[3]=(u8)((o+127)/255); } }
        ((TexUnlock)vb[20])(b,0);
    }
    ((TexUnlock)va[20])(a,0);
}
static void* fotoTex(int c);
static u32* propia(int c,int k,const u32* base){         // k: 0 = foto grande, 1 = icono, 2 = maletin. base = objeto de textura original
    Propia& q=g_img[c][k]; void** tabla=(void**)(0x10BA4C0+g_delta); u8* info=(u8*)(0x10C4788+g_delta);
    if(q.no||base[1]!=0x64||base[0]>=3000) return 0;
    if(!q.tex||tabla[q.slot*3]!=q.tex){
        u32 z=2999; while(z>2500&&(tabla[z*3]||*(u32*)(info+z*0x30+4)||*(u32*)(info+z*0x30+0x28))) z--;
        if(z==2500){ logs("image: no free slot"); q.no=true; return 0; }
        ((void(__cdecl*)())(0x403C0B+g_delta))();
        void* t=k==2?fotoTex(c):0; if(!t) t=k?pngTex(c,k==1?"\\icono.png":"\\maletin.png",0xFFFFFFFE,0xFFFFFFFE):pngTex(c,"\\retrato.png",916,1440);
        if(t&&!k){ void* m=pngTex(c,"\\nombre_menu.png",916,1440); if(m){ mezclar(t,m,916,1440); ((Unk)(*(void***)m)[2])(m); } }
        ((void(__cdecl*)())(0x407068+g_delta))();
        if(!t){ q.no=true; return 0; }
        u8* e=info+z*0x30; memcpy(e,info+base[0]*0x30,0x30); *(void**)e=g_nada; *(u32*)(e+4)=16; *(u32*)(e+0x24)=z;
        tabla[z*3+1]=g_nada; tabla[z*3+2]=0; tabla[z*3]=t; q.tex=t; q.slot=z;
        logx(k==1?"image: icon in ":k?"image: case in ":"image: portrait in ",z);
    }
    memcpy(q.obj,base,32); q.obj[0]=q.slot; return q.obj;
}
// fotos (0x40+mapa), nombres (0x80+mapa) y cartel de paginas (0xF0..0xF2) de la pantalla de mapas
enum { NIMG=MAXMAPAS*2+3+44 }; static Propia g_imgM[NIMG*2];      // en español y en ingles
 enum { OPCION=0xC0, FOTOS=0x8D, TEXTOS=0x9E };   // grupos de imagenes del menu: las 4 fotos y "Mejor puntuacion"
static u32* propiaMapa(int img,const u32* base){
    int j=img>=0xF0?MAXMAPAS*2+img-0xF0:img>=OPCION?MAXMAPAS*2+3+img-OPCION:img>=0x80?MAXMAPAS+img-0x80:img-0x40; Propia& q=g_imgM[j+(ingles()?NIMG:0)]; void** tabla=(void**)(0x10BA4C0+g_delta); u8* info=(u8*)(0x10C4788+g_delta);
    if(q.no||base[1]!=0x64||base[0]>=3000) return 0;
    if(!q.tex||tabla[q.slot*3]!=q.tex){
        u32 z=2999; while(z>2500&&(tabla[z*3]||*(u32*)(info+z*0x30+4)||*(u32*)(info+z*0x30+0x28))) z--; if(z==2500){ logs("image: no free slot"); q.no=true; return 0; }
        char p[700]; join(p,g_dir,"mercenario\\mapas\\"); u32 k=slen(p);
        if(img>=0xF0){ join(p+k,"_comun\\mas",".png"); u32 e=slen(p); p[e-4]=(char)('0'+img-0xF0); join(p+e-3,".png",""); }
        else if(img>=OPCION+41){ join(p+k,"_comun\\marca_0",".png"); p[slen(p)-5]=(char)('0'+img-OPCION-41); } else if(img>=OPCION+37){ join(p+k,"_comun\\titulo_0",".png"); p[slen(p)-5]=(char)('0'+img-OPCION-37); } else if(img>=OPCION+32){ join(p+k,"_comun\\cmp_0",".png"); p[slen(p)-5]=(char)('0'+img-OPCION-32); } else if(img>=OPCION+28){ join(p+k,"_comun\\mer_0",".png"); p[slen(p)-5]=(char)('0'+img-OPCION-28); } else if(img>=OPCION+23){ join(p+k,"_comun\\mor_0",".png"); p[slen(p)-5]=(char)('0'+img-OPCION-23); } else if(img>=OPCION+19){ join(p+k,"_comun\\car_0",".png"); p[slen(p)-5]=(char)('0'+img-OPCION-19); } else if(img>=OPCION+14){ join(p+k,"_comun\\des_0",".png"); p[slen(p)-5]=(char)('0'+img-OPCION-14); } else if(img>OPCION+8){ join(p+k,"_comun\\dif_0",".png"); p[slen(p)-5]=(char)('0'+img-OPCION-9); } else if(img>=OPCION){ join(p+k,"_comun\\menu_0",".png"); p[slen(p)-5]=(char)('0'+img-OPCION); }
        else { join(p+k,g_mapas[img&0x3F].dir,img>=0x80?"\\nombre.png":"\\foto.png"); }
        enIngles(p); u32 n=0; u8* b=readAll(p,&n); void* t=0;
        if(b){ ((void(__cdecl*)())(0x403C0B+g_delta))(); int r=(*(MakeTex*)(0x170CD18+g_delta))(*(void**)(0x10E92A8+g_delta),b,n,0xFFFFFFFE,0xFFFFFFFE,1,0,0x15,1,0xFFFFFFFF,0xFFFFFFFF,0,0,0,&t); if(r<0) t=0; ((void(__cdecl*)())(0x407068+g_delta))(); freeB(b); }
        if(!t){ logs("maps: image missing"); logs(p+slen(g_dir)); q.no=true; return 0; }
        u8* e=info+z*0x30; memcpy(e,info+base[0]*0x30,0x30); *(void**)e=g_nada; *(u32*)(e+4)=16; *(u32*)(e+0x24)=z; tabla[z*3+1]=g_nada; tabla[z*3+2]=0; tabla[z*3]=t; q.tex=t; q.slot=z;
    }
    memcpy(q.obj,base,32); q.obj[0]=q.slot; return q.obj;
}
typedef int(__thiscall* TexObj)(void*,u32,u32,u32**);
extern "C" u8 g_inv;
static bool desTermino();
extern "C" int __fastcall hk_texObj(void* m,void*,u32 id,u32 img,u32** out){ Mide _m;
    id&=0xFF; img&=0xFF;
    if(id==0xFD&&img==0&&((g_modo==1&&g_termino)||(g_modo==2&&desTermino())||(g_modo==3&&aguTermino()))){ int r=((TexObj)a_texObj)(m,id,0,out); if(r){ u32* o=propiaMapa(OPCION+((g_modo==3?aguGano():g_modo==2?desGano():g_fin)?6:7),*out); if(o) *out=o; } return r; }      // el cartel de mision terminada
    if((img>=OPCION+37&&img<OPCION+44)||(g_inv&&((img>=OPCION&&img<OPCION+6)||img==OPCION+8))||(g_inv&&g_sub&&img>=OPCION+9&&img<OPCION+37)){ int r=((TexObj)a_texObj)(m,id,0,out); if(r){ u32* o=propiaMapa((int)img,*out); if(o) *out=o; } return r; }
    if((id==FOTOS&&img>=0x40&&img<0x40u+g_nMapas)||(id==TEXTOS&&((img>=0x80&&img<0x80u+g_nMapas)||(img>=0xF0&&img<=0xF2)))){ int r=((TexObj)a_texObj)(m,id,0,out); if(r){ u32* o=propiaMapa((int)img,*out); if(o) *out=o; } return r; }
    int c=(int)img-PROPIA; bool mine=c>=0&&c<g_nCh&&id>=14&&id<=16&&*(u16*)((u8*)m+id*0x54+4)<=6;
    if(mine) img=BASES[g_ch[c].base].pic;
    int r=((TexObj)a_texObj)(m,id,img,out);
    if(r&&mine){ u32* o=propia(c,id-14,*out); if(o) *out=o; }
    return r;
}
// ---------- pantalla de resultados: resultado.png (1280x720) de fondo e icono.png ----------
// El juego crea cada textura leyendo de los paquetes que tiene en memoria (tabla de 64: direccion, numero). La pantalla usa el 2f00000X o el
// 3000000X (X = idioma). Adentro hay cinco iconos seguidos (Leon, Ada, Krauser, HUNK, Wesker) y cinco fondos (Wesker, Leon, Krauser, HUNK, Ada).
static bool esDDS(const u8* t){ return *(const u32*)t==0x20534444; }
static void medidas(const u8* t,u32* w,u32* h){ if(esDDS(t)){ *w=*(const u32*)(t+16); *h=*(const u32*)(t+12); return; } *w=*(const u16*)(t+12); *h=*(const u16*)(t+14); }
static const u8* imagenDe(const u8* p,u32 k){ u32 v=*(const u32*)(p+8+4*k); return (v>=(u32)p?(const u8*)v:p+v)+16; }   // al cargar, el juego pasa las posiciones a direcciones
static bool enPaquete(const u8* d,u32 mas,u32 val,u32 k){      // es la imagen k de un paquete cargado cuyo numero, con esa mascara, da val?
    const u8* e=(const u8*)(0x10BA0B0+g_delta); for(int i=0;i<64;i++,e+=12){ u32 id=*(const u32*)(e+4); const u8* p=*(const u8* const*)e; if((id&mas)!=val||!p||d<p||*(const u32*)p!=id) continue; u32 n=*(const u32*)(p+4); if(k<n&&n<2000&&imagenDe(p,k)==d) return true; } return false; }
static const struct{ u32 size,hash; } PHD[5]={{131116,0x385BB7F4},{152364,0x88D6561C},{335148,0x65050371},{204588,0x52B3F532},{282924,0x5F732EEE}};      // las del HD Project 1.1
static int nombreCual(const u8* d,u32 n){              // de cual de los cinco es esta imagen; -1 si no es un nombre
    if(n<4000||n>0x100000) return -1; for(int b=0;b<5;b++) if(enPaquete(d,0xFFFFFFFF,0x07000000,LUGAR[b])) return b;
    for(int b=0;b<5;b++){ for(int v=0;v<3;v++) if(PV[b][v].size==n&&fnv(d,n)==PV[b][v].hash) return b; if(PHD[b].size==n&&fnv(d,n)==PHD[b].hash) return b; } return -1; }
static int resultadoCual(const u8* d){                   // 0..4 icono, 10..14 fondo del personaje original; -1 si no es
    const u8* e=(const u8*)(0x10BA0B0+g_delta);
    for(int i=0;i<64;i++,e+=12){ u32 id=*(const u32*)(e+4); const u8* p=*(const u8* const*)e; if(((id>>24)!=0x2F&&(id>>24)!=0x30)||!p||d<p) continue;
        u32 n=*(const u32*)(p+4); if(*(const u32*)p!=id||n>200) continue;
        for(u32 k=0;k<n;k++) if(imagenDe(p,k)==d){
            u32 w,h,a,b; medidas(d,&w,&h); bool ic=w*176==h*144&&w>=144,fo=w*720==h*1280&&w>=1280; if(!ic&&!fo) return -1; int q=0;
            for(u32 j=0;j<k;j++){ medidas(imagenDe(p,j),&a,&b); if(a==w&&b==h) q++; }
            static const u8 F[5]={4,0,2,3,1}; return q>4?-1:ic?q:10+F[q]; } }
    return -1;
}
static void* resultadoTex(const u8* d,u32 n){ Mide _m;
    if(!g_custom||n<100000||(!esDDS(d)&&d[2]!=2&&d[2]!=10)) return 0; int q=resultadoCual(d); int b=BASES[g_ch[g_cur].base].pic; if(q!=b&&q!=10+b) return 0;
    if(q==b){ void* t=pngTex(g_cur,"\\icono.png",0xFFFFFFFE,0xFFFFFFFE); if(t) logs("results: custom icon"); return t; }
    void* t=pngTex(g_cur,"\\resultado.png",1280,720); if(!t){ logs("results: resultado.png is missing"); return 0; }
    void* m=ingles()?pngTex(g_cur,"\\..\\_comun\\en\\resultado_textos.png",1280,720):0; if(!m) m=pngTex(g_cur,"\\..\\_comun\\resultado_textos.png",1280,720); if(m){ mezclar(t,m,1280,720); ((Unk)(*(void***)m)[2])(m); }
    logs("results: custom background"); return t;
}
extern "C" int __stdcall hk_makeTex(void* dev,const u8* d,u32 n,u32 w,u32 h,u32 mip,u32 us,u32 fmt,u32 pool,u32 fl,u32 mf,u32 key,void* info,void* pal,void** out){
    u8* fo=0;                                           // fondo del menu de personajes: 6 casilleros en vez de 5
    if(g_nCh&&d&&n>44&&fondoEs(d,n)){
        fo=(u8*)VirtualAlloc(0,n,0x3000,4); if(fo){ memcpy(fo,d,n); fondo6(d,fo); d=fo; logs("menu: 6-slot background"); } else logs("menu: not enough memory for the background");
    }
    else if(u32 z=g_nCh&&d?fondoTam(d,n):0) if(enPaquete(d,0xFE000000,0x32000000,34)||(n>4224&&fnv(d,4096)==0xF890911Cu)){      // el del HD Project
        fo=(u8*)VirtualAlloc(0,z,0x3000,4); u8* t=(u8*)VirtualAlloc(0,z,0x3000,4); if(fo&&t){ deDXT1(d,t); memcpy(fo,t,z); fondo6(t,fo); d=fo; n=z; logs("menu: 6-slot background, from the HD Project"); } else{ freeB(fo); fo=0; logs("menu: not enough memory for the background"); } freeB(t); }
    long long t0=reloj(); int r=(*(MakeTex*)(0x170CD18+g_delta))(dev,d,n,w,h,mip,us,fmt,pool,fl,mf,key,info,pal,out); if(g_hz){ g_texN++; g_texUs+=(u32)((float)(reloj()-t0)*1000000.f/(float)g_hz); }
    if(fo&&r>=0){ freeB(fo); return r; }
    if(r>=0&&d&&out&&*out){ void* t=resultadoTex(d,n); if(t){ ((Unk)(*(void***)*out)[2])(*out); *out=t; freeB(fo); return r; } }
    int b=r>=0&&d&&out&&*out?nombreCual(d,n):-1; if(b>=0){
        if(g_nCh){ void* g=0; if((*(MakeTex*)(0x170CD18+g_delta))(dev,d,n,512,128,4,us,21,pool,0xFFFFFFFF,0xFFFFFFFF,0,0,0,&g)>=0&&g){ ((Unk)(*(void***)*out)[2])(*out); *out=g; } }   // con mas detalle, para que se lean los nombres largos
        Pic& q=g_pic[b]; void* old=q.tex; q.tex=*out; ((Unk)(*(void***)q.tex)[1])(q.tex);   // la retengo para que el puntero siga valido
        if(old) ((Unk)(*(void***)old)[2])(old);
        freeB(q.orig); q.orig=(u8*)VirtualAlloc(0,n,0x3000,4); q.size=n; if(q.orig) memcpy(q.orig,d,n);
        q.shown=-1; logx("name: texture found ",b); if(playing()) names();
    }
    freeB(fo); return r;
}
// el cartel que se va a mostrar: crece para la izquierda, desde el mismo borde derecho y el mismo piso que los originales
extern "C" u8* __fastcall hk_cartel(void* self,void*,u32 a,u32 b){ Mide _m;
    u8* u=((UnitPtrH)a_unitPtr)(self,a,b); if(!u) return u;
    // la barra se arma antes de que el juego cargue la imagen original, asi que la medida sale del archivo. Los carteles nuevos miden 128 de alto
    char p[700]; if(!nombreRuta(p,filaBase())) return u; u32 n=0; u8* m=readAll(p,&n); if(!m) return u; u32 an=n>33&&m[0]==0x89?m[18]<<8|m[19]:0,al=an?m[22]<<8|m[23]:0; freeB(m); if(al!=128||an<128) return u;
    float h=26.f,w=h*(float)(int)an/128.f; if(w>72.f){ h*=72.f/w; w=72.f; } *(float*)(u+0xDC)=w; *(float*)(u+0xE0)=h; *(float*)(u+0x94)=44.5f-w*.5f; *(float*)(u+0x98)=-55.f+h*.5f; return u;
}
extern "C" __declspec(naked) void hk_hud(){ __asm {
    pushad
    call names
    popad
    jmp dword ptr [a_unitPtr]
}}

// ---------- pantalla de mapas: paginas de a cuatro ----------
// La primera pagina es la original. Al bajar desde la fila de abajo (o subir desde la de arriba, o con clic en el cartel) cambia de pagina; en las
// otras, a los cuatro cuadros del juego se les cambia la foto y el record.
enum { MNOMBRE=0x15, MMAS=0x19 }; static u8 g_menuM[0x5000]; static bool g_menuMok=false,g_sobreMas=false;
extern "C" void __fastcall hk_mapasCrea(void* self,void*,const u8* s,u32 mark,u32 cls,u32 ot,u32 no,u32 attr){
    leerMapas(); g_pag=0; g_sobreMas=false; g_menuMok=false; const u8* usar=s; const u32 N=112,SZ=16704,X=5; u32 tbl=8+N*0x8C;
    if(g_nMapas&&*(const u32*)s==0x30302E32&&s[5]==N){
        memcpy(g_menuM,s,8); memcpy(g_menuM+8+X*0x8C,s+8,SZ-8);     // las piezas propias van primero: el juego dibuja la lista de atras para adelante
        bool ok=true; u8* ref=0;
        for(u32 i=0;i<N;i++){ u8* e=g_menuM+8+(X+i)*0x8C; for(int k=0x74;k<=0x88;k+=4){ u32* p=(u32*)(e+k); if(*p){ if(*p<tbl||*p>=SZ) ok=false; *p+=X*0x8C; } } if(e[4]==0x11&&e[11]==FOTOS) ref=e; if(e[4]>=MNOMBRE&&e[4]<=MMAS) ok=false; if(e[5]>0x70) ok=false; }
        static const float P[5][4]={{-128,34.5f,180,16},{129,34.5f,180,16},{-143,-141.5f,180,16},{145,-141.5f,180,16},{0.5f,-94,32,110}};
        for(u32 i=0;ok&&ref&&i<X;i++){ u8* e=g_menuM+8+i*0x8C; memcpy(e,ref,0x8C); e[4]=(u8)(MNOMBRE+i); e[5]=(u8)(0x71+i); e[8]=0; e[11]=TEXTOS; e[12]=0; float* q=(float*)(e+0x14); q[0]=P[i][0]; q[1]=P[i][1]; q=(float*)(e+0x50); q[0]=P[i][2]; q[1]=P[i][3]; }
        if(ok&&ref){ g_menuM[5]=(u8)(N+X); usar=g_menuM; g_menuMok=true; } else logs("maps: unexpected screen");
    }
    ((IdSet)a_idSet)(self,(void*)usar,mark,cls,ot,no,attr);
}
static void ver(u8* u,bool si){ if(si) *u|=8; else *u&=0xF7; }
// En los otros modos, el cartel "Mejor puntuacion" de cada mapa dice que se esta contando: marca_0 armas, marca_1 retos, marca_2 segundos
static void cartelMarca(){ if(g_modo<1||g_modo>3) return; for(int i=0;i<4;i++){ u8* q=unit(0x88+16*i); q[0x78]=TEXTOS; q[0x7A]=(u8)(OPCION+40+g_modo); q[0x8B]|=2; *(float*)(q+0x94)=-5.f; *(float*)(q+0x98)=18.f; *(float*)(q+0xDC)=158.f; *(float*)(q+0xE0)=19.75f; } }
extern "C" u32 __fastcall hk_mapasPaso(u8* m){
    typedef u32(__thiscall* Paso)(u8*); Paso f=(Paso)(0x6D6880+g_delta);
    if(g_pr.pil){ int k=-1; for(int i=0;i<g_nMapas;i++) if(ieq(g_mapas[i].dir,g_pr.mapa)) k=i; if(k<0){ g_pr.pil=false; logs("try map: it is not in the game"); }
        else{ m[0x6E]=0; u32 r=f(m)&0xFF; if(r){ g_pick=k; g_pr.pil=false; g_pr.ya=true; logs("try map: entering"); } return r; } }
    if(!g_menuMok){ g_pick=-1; g_pag=0; g_selector=true; u32 r0=f(m); g_selector=false; cartelMarca(); return r0; }
    signed char& cur=*(signed char*)(m+0x6E); int antes=cur,np=paginas(); if(np<2) g_pag=0; u32* bot=(u32*)(0xC5F690+g_delta); u32 b0=bot[0],rep=*(u32*)(0xC5F6A0+g_delta); int cambia=0;
    if(g_sobreMas&&(b0&0x80001000)){ bot[0]=b0&~0x80001000u; cambia=1; }     // clic en el cartel
    for(int i=0;i<4;i++) *unit(0x80+16*i)|=8;      // con un puntaje en cero el juego apaga la pieza de la que cuelgan el cartel y los numeros, y no la vuelve a prender: al cambiar de pagina se perdian
    g_selector=true; u32 r=f(m)&0xFF; g_selector=false; bot[0]=b0; cartelMarca();
    auto hay=[&](int c){ return g_pag==0||(g_pag-1)*4+c<g_nMapas; };
    if(!hay(cur)) cur=(signed char)(hay(antes)?antes:0);
    if(!r&&!cambia&&!(b0&0xC0001000)&&cur==antes){ if((rep&0x2000000)&&(antes>=2||!hay(antes+2))) cambia=1; else if((rep&0x1000000)&&antes<2) cambia=-1; }
    if(np<2) cambia=0;
    if(cambia){
        r=0; g_pag=(g_pag+cambia+np)%np; int c=cambia>0?(antes&1):(antes&1)+2; cur=(signed char)(hay(c)?c:hay(c&1)?c&1:0);
        ((void(__cdecl*)(int,int,int,int,int,int))(0x40ADD0+g_delta))(0,0x3E,0,0,0,0);
    }
    for(int i=0;i<4;i++){
        int k=(g_pag-1)*4+i; bool ag=g_pag>0,ex=hay(i); u8* q=unit(0x11+i); ver(q,ex); q[0x8B]|=2; q[0x7A]=(u8)(ag&&ex?0x40+k:i);
        ver(unit(0x21+i),cur!=i); u8* nb=unit(MNOMBRE+i); ver(nb,ag&&ex); nb[0x8B]|=2; if(ag&&ex) nb[0x7A]=(u8)(0x80+k); if(ag) ver(unit(1+i),false);
    }
    u8* fl=unit(MMAS); ver(fl,np>1); fl[0x8B]|=2; fl[0x7A]=(u8)(g_pag==0?0xF0:g_pag==np-1?0xF1:0xF2);
    g_sobreMas=false;
    if(np>1&&*(u32*)(0xC05F44+g_delta)==1){                   // raton
        __declspec(align(16)) float p[4]={0,0,0,0}; void* o=((void*(__cdecl*)())(0x406726+g_delta))(); ((void(__thiscall*)(void*,float*))(0x401D16+g_delta))(o,p);
g_sobreMas=p[0]>-32&&p[0]<33&&p[1]>-160&&p[1]<-28;
    }
    if(r){ g_pr.ya=false; g_pick=-1; if(g_pag>0){ g_pick=(g_pag-1)*4+cur; cur=0; logs("selected map:"); logs(g_mapas[g_pick].dir); } }
    return r;
}
// ---------- menu principal: Mercenarios en el lugar de Partida nueva, y Partida nueva en Extras ----------
// Los carteles salen de title.dat ya cargado: bloque 5 (principal) marcas 1 y 2, bloques 20 y 21 (extras, con 4 o 5 opciones) marcas 5 y 6. Se
// cambian de lugar la imagen y la medida; cada opcion hace lo de la otra
extern "C" u8 g_inv; u8 g_inv=0; static u8 g_carN[9],g_carM[9]; static bool g_carOk=false;    // imagen y medida de cada cartel
static u8* cartel(u8* base,u32 donde,u32 marca){
    u32 o=*(u32*)(base+donde); u8* s=base+o; if(*(u32*)s!=0x30302E32||s[5]>60) return 0;
    for(u32 i=0;i<s[5];i++){ u8* e=s+8+i*0x8C; if(e[4]==marca) return e; } return 0; }
static void cartelPone(u8* e,const u8* c){ e[11]=c[0]; memcpy(e+0x50,c+1,8); }
extern "C" void __cdecl titulo(u8* o){                 // antes de armar cada menu
    u8* b=*(u8**)(o+0x20); g_inv=0; g_modo=0; g_sub=0; compPone(false); if(!b||*(u32*)b!=25) return; leerAjustes();
    u8* e[6]={cartel(b,0x24,1),cartel(b,0x24,2),cartel(b,0x60,5),cartel(b,0x60,6),cartel(b,0x64,5),cartel(b,0x64,6)}; for(int i=0;i<6;i++) if(!e[i]) return;
    bool n1=g_carOk&&e[0][11]==g_carN[0]&&e[2][11]==g_carM[0],m1=g_carOk&&e[0][11]==g_carM[0]&&e[2][11]==g_carN[0];
    if(!n1&&!m1){ if(e[0][11]!=e[1][11]||e[2][11]!=e[3][11]||e[2][11]!=e[4][11]||e[2][11]!=e[5][11]) return; g_carN[0]=e[0][11]; memcpy(g_carN+1,e[0]+0x50,8); g_carM[0]=e[2][11]; memcpy(g_carM+1,e[2]+0x50,8); g_carOk=true; logs("main menu: signs found"); }
    bool si=(g_aj.merc||g_pr.pil)&&(*(u32*)(*(u8**)a_pSys+4)&0x80000000);      // sin la historia terminada no hay Extras
    for(int i=0;i<2;i++) cartelPone(e[i],si?g_carM:g_carN); for(int i=2;i<6;i++) cartelPone(e[i],si?g_carN:g_carM);
    g_inv=si; }
// Cada pantalla de antes de jugar es una funcion y el juego llama en cada cuadro a la que toca. Para probar un mapa se pasan solas: aca se elige la
// opcion que corresponde y se aprieta el boton de aceptar, igual que lo haria una persona. Con el boton de volver se corta
// la pantalla de "comenzar el juego": el fondo, cinco figuras y el titulo son imagenes sueltas. Se cambia solo la del titulo (la 127), con la del modo:
// titulo_0 la carrera, titulo_1 el desafio, titulo_2 debes morir y titulo_3 la competencia. Lo demas queda como lo trae el juego instalado
static void presentacion(const u8* o){
    if(o[0]!=6) return; int m=comp()?3:g_modo>=1&&g_modo<=3?g_modo-1:-1; u8 q=m<0?0:(u8)(OPCION+37+m); int n=*(int*)(0xC55F08+g_delta); u8* u=*(u8**)(0xC55F58+g_delta); if(!u) return;
    for(int i=0;i<n&&i<1024;i++,u+=0x144) if(u[0]!=0xFF&&u[2]==0x2B&&u[0x78]==127&&(m>=0||u[0x7A]>=OPCION+37)){ u[0x7A]=q; u[0x8B]|=2; static int ya=-1; if(ya!=m){ ya=m; if(m>=0) logx("menu: title for mode ",m); } }
}
extern "C" void __cdecl pantalla(u8* o){
    typedef void(__cdecl* Fn)(u8*); Fn f=((Fn*)(0xC11F64+g_delta))[(signed char)o[0]]; if(!g_pr.pil){ if(comp()&&o[0]==6&&(signed char)o[0x6D]>4) o[0x6D]=0; f(o); presentacion(o); return; }
    static u32 antes=0xFFFF,cuadros=0,t0=0; u32 e=o[0],s=o[1],q=e<<8|s; if(!t0) t0=GetTickCount(); if(q!=antes){ antes=q; cuadros=0; logx("try map: screen ",q); } else cuadros++;
    u32* bot=(u32*)(0xC5F690+g_delta); u32* raton=(u32*)(0xC05F44+g_delta); bool va=false;
    u32* apr=(u32*)(0xC5F688+g_delta); u32 a0=apr[0]; bot[0]=bot[1]=apr[0]=0; *raton=0;      // mientras pasa solo, lo que se toque no llega a los menus: escape lo cortaba por la mitad
    if(GetTickCount()-t0>120000){ g_pr.pil=false; logs("try map: stopped"); f(o); return; }
    if(e==1){ u8* l=*(u8**)(0xC56E00+g_delta); if(l) l[0x18]=1; *(u8*)(0xC601D6+g_delta)=1; }      // sin logos, derecho a "aprete un boton": ahi es donde se carga la partida
    else if(e==5&&s==0x11&&o[8]==1) *(u8*)(0xC601D9+g_delta)=1;                         // "aprete un boton"
    else if(e==5&&s==1&&cuadros>8){ if(g_inv){ *(u32*)(o+0x2C)=0; va=true; } else{ g_pr.pil=false; logs("try map: The Mercenaries is not unlocked"); } }
    else if(e==6&&s==4&&cuadros>8){ o[0x6C]=0; va=true; }
    else if(e==6&&s==8&&cuadros>8){ int c=0; for(int i=0;i<g_nCh;i++) if(ieq(g_ch[i].dir,g_pr.pj)) c=5+i; o[0x6D]=(u8)c; va=true; }
    else if(e==6&&s==0xC&&cuadros>8) va=true;
    if(va) bot[0]=0x80000000; f(o); bot[0]=0; apr[0]=a0;
}
// El principal queda con seis renglones propios: menu_0.png a menu_5.png. El juego arma siete, cada uno con su cartel comun y el iluminado
enum { RENGLONES=7 };
// La carrera abre ahi mismo sus dos tipos (car_3 el titulo, car_0 a car_2) y despues la dificultad: cinco de esos renglones pasan a ser dif_4 (el titulo) y dif_0 a dif_3 (las tres y volver)
static float g_ren0=0,g_renN=0;
static void compPone(bool si){                          // la lista de personajes da la vuelta en el ultimo: son dos numeros del codigo del juego
    if(si==g_comp) return; g_comp=si; if(si) g_custom=0; g_scroll=0; u8 b=(u8)(total()-1); write(0x6DB0EF+g_delta,&b,1); write(0x6DB0F6+g_delta,&b,1); }
static void renglones(u8* o,u32 cur){
    auto u=[](u32 marca,u32 g){ return ((UnitPtr)a_unitPtr)((void*)(0xC55F08+g_delta),marca,g); };
    u8* e[RENGLONES][2]={{u(1,0x29),u(2,0x29)},{u(3,0x29),u(4,0x29)},{u(0xB,0x29),u(0xC,0x29)},{u(5,0x29),u(6,0x29)},{u(7,0x29),u(8,0x29)},{u(0xB,0x99),u(0xC,0x99)},{*(u8**)(0xC6A194+g_delta),*(u8**)(0xC6A198+g_delta)}};
    static const float L[2][RENGLONES]={{0,1,2,3,4,5,6},{1.2f,2.2f,3.2f,4.6f,0,5,5}}; static const u8 M[7][RENGLONES]={{0,1,2,3,8,4,5},{9,10,11,12,13,5,5},{14,15,16,17,18,5,5},{19,20,21,21,22,5,5},{23,24,25,26,27,5,5},{28,29,30,30,31,5,5},{32,33,34,35,36,5,5}}; int ab=g_sub?1:0;
    for(int i=0;i<RENGLONES;i++) if(!e[i][0]||!e[i][1]) return;
    int n=g_sub==3||g_sub==5?3:g_sub?4:RENGLONES;
    for(int i=0;i<RENGLONES;i++) for(int k=0;k<2;k++){ u8* q=e[i][k]; q[0x7A]=(u8)(OPCION+M[g_sub][i]); q[0x8B]|=2; *(float*)(q+0x94)=-34.f; *(float*)(q+0x98)=ab?g_ren0+(g_renN-g_ren0)*L[1][i]/5.f:g_ren0+(g_renN-g_ren0)*(L[0][i]-.5f)/5.5f;      /* siete renglones: arranca medio renglon mas arriba */ *(float*)(q+0xDC)=300.f; *(float*)(q+0xE0)=16.f;
        float* uv=(float*)(q+0x11C); uv[0]=0; uv[1]=1; uv[2]=0; uv[3]=1; if(g_sub&&(i>=5||(i>=n&&i!=4))) q[0]&=0xF7; else q[0]|=8; }
    *(u32*)(o+0x28)=n; if(cur>=(u32)n) cur=0; *(u32*)(o+0x2C)=cur;
    for(int i=0;i<RENGLONES;i++){ u8* q=*(u8**)(o+0x3C+4*i); if(i==(int)cur) *q|=8; else *q&=0xF7; }
}
static bool g_deOpciones=false;                        // al volver de Opciones el cursor queda en ese renglon
extern "C" void __cdecl tituloListo(u8* o){
    bool op=g_deOpciones; g_deOpciones=false;
    diceIdioma(); if(!g_inv||*(u32*)(o+0x28)<7) return; auto u=[](u32 marca,u32 g){ return ((UnitPtr)a_unitPtr)((void*)(0xC55F08+g_delta),marca,g); };
    u8* e[7][2]={{u(1,0x29),u(2,0x29)},{u(3,0x29),u(4,0x29)},{u(0xB,0x29),u(0xC,0x29)},{u(5,0x29),u(6,0x29)},{u(7,0x29),u(8,0x29)},{u(0xB,0x99),u(0xC,0x99)},{*(u8**)(0xC6A194+g_delta),*(u8**)(0xC6A198+g_delta)}};
    for(int i=0;i<7;i++) if(!e[i][0]||!e[i][1]) return; g_ren0=*(float*)(e[1][0]+0x98); g_renN=*(float*)(e[6][0]+0x98);
    renglones(o,op?5:*(u32*)(o+0x2C));
    u(0xFE,0x29)[0]&=0xF7; u(0xFD,0x29)[0]&=0xF7; u(0xFE,0x99)[0]&=0xF7;       // los avisos de novedad
}
static void menuA(u8* o,int que,u32 cur){ g_sub=que; renglones(o,cur); }
static void menuAtras(u8* o){ if(g_sub==1) menuA(o,3,g_azarosa?1:0); else if(g_sub==6) menuA(o,5,1); else if(g_sub==5) menuA(o,0,0); else menuA(o,0,g_sub==3?1:g_sub==4?3:2); }      // de las dificultades de la carrera se vuelve a sus dos tipos
static void sonido(int s){ ((void(__cdecl*)(int,int,int,int,int,int))(0x40ADD0+g_delta))(0,s,0,0,0,0); }
extern "C" u32 __cdecl hk_tituloPaso(u8* o){
    u32 b=*(u32*)(0xC5F690+g_delta); if(g_mk.si){ if(g_inv&&GetTickCountReal()-g_mk.vivo<3000){ marcasPaso(b); return 0; } g_mk.si=false; } if(g_inv&&g_sub&&(b&0x40000000)&&!(b&0x80001000)){ menuAtras(o); sonido(5); return 0; }       // el boton de volver
    u32 r=((u32(__cdecl*)(u8*))(0x6D97B0+g_delta))(o); if(!g_inv||!r) return r; u32 k=*(u32*)(o+0x2C);
    if(g_sub){
        if(g_sub==3&&k<2){ g_azarosa=k==1; logs(k?"menu: Random Race":"menu: Classic Race"); menuA(o,1,(u32)g_dif); sonido(4); return 0; }
        if(g_sub==5&&k==0){ g_modo=0; compPone(false); logs("menu: The Mercenaries"); return 4; } if(g_sub==5&&k==1){ menuA(o,6,(u32)g_cDif); sonido(4); return 0; }
        if(k>2||g_sub==3||g_sub==5){ menuAtras(o); sonido(5); return 0; }
        if(g_sub==6){ g_cDif=(int)k; g_modo=0; compPone(true); logx("menu: Competition, difficulty ",k); return 4; }
        if(g_sub==4){ g_eDif=(int)k; g_modo=3; logx("menu: You Must Die, difficulty ",k); return 4; }
        if(g_sub==2){ g_dDif=(int)k; g_modo=2; logx("menu: Challenge Mode, difficulty ",k); return 4; }
        g_dif=(int)k; g_modo=1; logx("menu: Weapon Race, difficulty ",k); return 4; }
    if(k==4){ marcasAbre(); sonido(g_mk.si?4:5); return 0; }
    if(k==5){ g_deOpciones=true; logs("menu: Options"); return 3; }      // las del juego: la tercera de ahi es la de la resolucion
    if(k==6) return 9; if(k==0){ menuA(o,5,0); sonido(4); return 0; }
    if(k==1) menuA(o,3,g_azarosa?1:0); if(k==2) menuA(o,2,(u32)g_dDif); if(k==3) menuA(o,4,(u32)g_eDif); if(k>=1&&k<=3){ sonido(4); return 0; }
    sonido(5); return 0;                               // todavia no hacen nada
}
u32 j_6d8c86,j_6d9e96,a_6d8c80,a_6d9e90,a_6d9ad0,j_6dffa9,j_6e0819,j_6e0831,j_6e0846,a_quita;
extern "C" __declspec(naked) void armarPrincipal(){ __asm {
    push ebp
    mov ebp, esp
    sub esp, 0x44
    jmp dword ptr [j_6d8c86]
}}
extern "C" __declspec(naked) void st_principal(){ __asm {
    pushad
    push esi
    call titulo
    add esp, 4
    popad
    push dword ptr [esp+4]
    call armarPrincipal
    add esp, 4
    pushad
    push esi
    call tituloListo
    add esp, 4
    popad
    ret
}}
extern "C" __declspec(naked) void st_extras(){ __asm {
    pushad
    push esi
    call titulo
    add esp, 4
    popad
    push ebp
    mov ebp, esp
    sub esp, 0x40
    jmp dword ptr [j_6d9e96]
}}
extern "C" __declspec(naked) void st_primero(){ __asm {   // al abrir el juego, el cursor arranca en la primera opcion
    push dword ptr [esp+4]
    call dword ptr [a_6d8c80]
    add esp, 4
    cmp byte ptr [g_inv], 0
    je fin
    mov dword ptr [esi+0x2C], 0
fin: ret
}}
extern "C" __declspec(naked) void st_vuelve(){ __asm {    // al salir de Mercenarios el juego arma el principal y encima Extras: se queda en el principal
    cmp byte ptr [g_inv], 0
    je extras
    cmp dword ptr [esi+0x38], 2
    jne extras
    mov byte ptr [esi+1], 1
    mov byte ptr [esi+2], 0
    mov byte ptr [esi+3], 0
    mov dword ptr [esi+0x38], 0
    mov dword ptr [esi+0x2C], 0
    mov dword ptr [ebp+8], 0
    ret
extras: jmp dword ptr [a_6d9e90]
}}
extern "C" __declspec(naked) void st_nueva(){ __asm {     // eligio la primera opcion del principal (ebx vale 0)
    cmp byte ptr [g_inv], 0
    jne merc
    push 1
    call dword ptr [a_6d9ad0]
    jmp dword ptr [j_6dffa9]
merc: push 0x13
    call dword ptr [a_quita]
    push 8
    call dword ptr [a_quita]
    push 0x11
    call dword ptr [a_quita]
    add esp, 12
    mov eax, dword ptr [a_pG]
    mov eax, dword ptr [eax]
    mov byte ptr [eax+0x847C], 5
    mov byte ptr [eax+0x847E], 0
    or dword ptr [eax+0x18], 0x10000000
    mov dword ptr [esi+0x38], 2
    jmp dword ptr [j_6e0819]
}}
extern "C" __declspec(naked) void st_extraElige(){ __asm { // eax: 4 Assignment Ada, 5 Mercenarios
    cmp eax, 5
    jne ada
    cmp byte ptr [g_inv], 0
    je merc
    push 1
    call dword ptr [a_6d9ad0]
    jmp dword ptr [j_6dffa9]
merc: jmp dword ptr [j_6e0819]
ada: cmp eax, 4
    jne otro
    jmp dword ptr [j_6e0831]
otro: jmp dword ptr [j_6e0846]
}}
// ---------- parches ----------
struct Patch{ u32 va; u8 len; u8 orig[8]; u8 kind; void* to; }; // kind 0=call 1=jmp 2=byte 3=mov ecx,to
static bool write(u32 a,const void* s,u32 n){
    u32 old; if(!VirtualProtect((void*)a,n,0x40,&old)) return false;
    memcpy((void*)a,s,n); VirtualProtect((void*)a,n,old,&old);
    FlushInstructionCache(GetCurrentProcess(),(void*)a,n); return true;
}
static void ponFoto();
// ---------- lugar para dibujar ----------
// El juego reserva poco lugar para los vertices de cada cuadro. Con un modelo pesado (Lara tiene 43 mil triangulos) y muchos enemigos se llena: lo que no entra
// no se dibuja o el juego se cierra. re4_tweaks lo agranda (RaiseVertexAlloc, de nipkow, de donde salen estos lugares y medidas), pero no todos lo tienen. Se
// hace recien cuando el juego va a crear la pantalla: re4_tweaks busca los valores originales al arrancar, y si ya los cambio no se toca nada
u32 a_pantallaIni; static void agrandar(u32 a,u32 era,u32 va,int& n){ if(*(u32*)(a+g_delta)==era&&write(a+g_delta,&va,4)) n++; }
extern "C" void __cdecl hazLugar(){
    static bool ya=false; if(ya) return; ya=true; int n=0; static const u32 V[][2]={{0x938B88,6000000},{0x938BB2,6000000},{0x938BDC,2000000},{0x938C06,4000000},{0x938C31,400000},{0x94A9A1,6000000},{0x94ABBF,6000000},{0x94ABEC,2000000},{0x94AC19,4000000},{0x94AC43,400000}};
    for(auto& v:V) agrandar(v[0],v[1],2*v[1],n); agrandar(0x63CC4F,0x8000,0x340000,n); logx("drawing memory: places enlarged (0: already done by re4_tweaks) ",(u32)n); }
extern "C" __declspec(naked) void hk_pantallaIni(){ __asm {
    pushad
    call hazLugar
    popad
    jmp dword ptr [a_pantallaIni]
}}
static void install(){
    static Patch P[]={
        {0x6DADD9,5,{0xE8,0x93,0x96,0xD2,0xFF},0,(void*)hk_idSet},
        {0x6DAF99,5,{0xE8,0x77,0xE6,0xD2,0xFF},0,(void*)hk_unitPtrMouse},
        {0x6DB01C,6,{0x8A,0x55,0xDC,0x88,0x56,0x6D},1,(void*)st_hover},
        {0x6DB2C6,5,{0xE8,0x4A,0xE3,0xD2,0xFF},0,(void*)hk_unitPtrDraw},
        {0x6DB129,7,{0x8A,0x46,0x6D,0x3A,0xC1,0x74,0x1D},1,(void*)st_select},
        {0x6DB332,5,{0x8A,0x46,0x6D,0x6A,0x05},1,(void*)st_lock},
        {0x6DB02D,3,{0x83,0xF8,0x05},2,(void*)0x0602},   // raton: 6 casilleros visibles
        {0x6DB0EE,5,{0xB8,0x04,0x00,0x00,0x00},2,0},     // izquierda desde el primero -> ultimo
        {0x6DB0F5,2,{0x3C,0x04},2,0},                    // derecha desde el ultimo -> primero
        {0x70D3B1,5,{0xE8,0x36,0x9B,0xCF,0xFF},0,(void*)hk_arsenal},
        {0x710ED2,5,{0xE8,0xC5,0x9B,0xCF,0xFF},0,(void*)hk_saveRec},
        {0x6D6C05,5,{0xE8,0x60,0xFD,0xD2,0xFF},0,(void*)hk_loadRec},
        {0x710E78,5,{0xE8,0xED,0x5A,0xCF,0xFF},0,(void*)hk_loadRec},
        {0x452CAD,6,{0x8B,0x45,0x08,0x48,0x74,0x08},1,(void*)st_headshot},
        {0x6ADCF8,6,{0x0F,0x87,0xB4,0x00,0x00,0x00},1,(void*)st_wepLoad},
        {0x8FF98F,6,{0x8B,0x4D,0x08,0x83,0xF9,0x63},1,(void*)st_manoHunk},
        {0x900B0B,7,{0x80,0xB9,0xC9,0x4F,0x00,0x00,0x03},1,(void*)st_derAda},
        {0x900C6A,6,{0x8B,0x87,0xE4,0x07,0x00,0x00},1,(void*)st_izqAda},
        {0x753D12,6,{0x8B,0x41,0x50,0x8B,0x50,0x44},1,(void*)st_derLeon},
        {0x753E28,6,{0x8B,0x87,0xE4,0x07,0x00,0x00},1,(void*)st_izqLeon},
        {0x8FF8FA,6,{0x8B,0x41,0x50,0x8B,0x50,0x44},1,(void*)st_derHunk},
        {0x8FF9CC,6,{0x8B,0x86,0xE4,0x07,0x00,0x00},1,(void*)st_izqHunk},
        {0x8FD46A,6,{0x8B,0x41,0x50,0x8B,0x50,0x44},1,(void*)st_derKrauser},
        {0x406CA8,5,{0xE9},1,(void*)hk_poseLeon},
        {0x405AAB,5,{0xE9},1,(void*)hk_modelo},
        {0x40CA9A,5,{0xE9},1,(void*)hk_ponModelo},
        {0x403D5A,5,{0xE9},1,(void*)hk_ssName},
        // modelos del maletin: los que no son Leon cargan omk_pzzl.dat, que solo trae los objetos de los originales (abrirlo con otra arma cerraba
        // el juego). ss_pzzl.dat, el de Leon, trae esos mismos y todos los demas
        {0x767F75,7,{0x80,0xB9,0xC8,0x4F,0x00,0x00,0x01},2,(void*)0x7F06},
        {0x768570,7,{0x80,0xB8,0xC8,0x4F,0x00,0x00,0x01},2,(void*)0x7F06},
        {0x78AEE2,2,{0x77,0x07},2,(void*)0x0001},
        {0x408B93,5,{0xE9},1,(void*)hk_pose<0>},         // Ada, HUNK, Krauser y Wesker
        {0x4065C3,5,{0xE9},1,(void*)hk_pose<1>},
        {0x401A46,5,{0xE9},1,(void*)hk_pose<2>},
        {0x401AA0,5,{0xE9},1,(void*)hk_pose<3>},
        {0x78609D,5,{0xE8,0x4E,0xC3,0xFF,0xFF},0,(void*)hk_armaPose<1>},
        {0x785993,5,{0xE8,0xC8,0xB1,0xFF,0xFF},0,(void*)hk_armaPose<0>},
        {0x786AA1,5,{0xE8,0x3A,0xCC,0xFF,0xFF},0,(void*)hk_armaPose<2>},       // Leon, Krauser y Wesker
        {0x785D8A,5,{0xE8,0xB1,0xBF,0xFF,0xFF},0,(void*)hk_armaPose<3>},
        {0x7863DB,5,{0xE8,0x50,0xC6,0xFF,0xFF},0,(void*)hk_armaPose<4>},
        {0x923508,7,{0x80,0xB8,0xC8,0x4F,0x00,0x00,0x02},1,(void*)st_finTiro},
        {0x403FDF,5,{0xE9},1,(void*)hk_drop5},
        {0x40465B,5,{0xE9},1,(void*)hk_drop2},
        {0x409C5F,5,{0xE9},1,(void*)hk_dropE},
        {0x4572E3,5,{0x8B,0x45,0x08,0x6A,0x1E},1,(void*)st_neck},
        {0x401582,5,{0xE9},1,(void*)hk_accion},
        {0x401A19,5,{0xE9},1,(void*)hk_grab},
        {0x5A4189,5,{0xE8,0x87,0x54,0xE6,0xFF},0,(void*)hk_hud},
        {0x5A41E1,5,{0xE8,0x2F,0x54,0xE6,0xFF},0,(void*)hk_cartel},
        {0x9EDA2C,6,{0xFF,0x25},1,(void*)hk_makeTex},
        {0x64A463,5,{0xE8,0x7C,0xF0,0xDB,0xFF},0,(void*)hk_texObj},
        {0x404651,5,{0xE9},1,(void*)hk_mueve},{0x4048A4,5,{0xE9},1,(void*)hk_resuelve},{0x40AEF2,5,{0xE9},1,(void*)hk_tex1},{0x40D1CF,5,{0xE9},1,(void*)hk_tex2},
        {0x63C863,5,{0xE8,0x9F,0x5E,0xDC,0xFF},0,(void*)hk_cupo},{0x63C8EE,5,{0xE8,0x14,0x5E,0xDC,0xFF},0,(void*)hk_cupo},
        {0x40743C,5,{0xE9},1,(void*)hk_pideH},{0x4072FC,5,{0xE9},1,(void*)hk_pideP},{0x40DDA0,5,{0xE9},1,(void*)hk_sueltaH},{0x403305,5,{0xE9},1,(void*)hk_sueltaP},
        {0x662AD0,5,{0xE8,0xAC,0x54,0xDA,0xFF},0,(void*)hk_avanza},
        {0x40DE72,5,{0xE9},1,(void*)hk_pantallaIni},
        {0x40865C,5,{0xE9},1,(void*)hk_abreMira},
        {0x40ABBE,5,{0xE9},1,(void*)hk_camara},
        {0x40A6B4,5,{0xE9},1,(void*)hk_teclas},
        {0x40C199,5,{0xE9},1,(void*)hk_dibMod},
        {0x401C08,5,{0xE9},1,(void*)hk_efectos},
        {0x40CCCA,5,{0xE9},1,(void*)hk_fuentes},
        {0x40ADD0,5,{0xE9},1,(void*)hk_sndCall},
        {0x40B5C3,5,{0xE9},1,(void*)hk_strPlay},
        {0x40DF62,5,{0xE9},1,(void*)hk_strCmd},
        {0x6D730D,5,{0xE8,0x98,0x10,0xD3,0xFF},0,(void*)hk_mapaElegido},
        {0x6E0EB5,7,{0x8B,0x0C,0x85},3,(void*)pantalla},
        {0x6D8C80,6,{0x55,0x8B,0xEC,0x83,0xEC,0x44},1,(void*)st_principal},
        {0x6D9E90,6,{0x55,0x8B,0xEC,0x83,0xEC,0x40},1,(void*)st_extras},
        {0x402D7E,5,{0xE9},1,(void*)hk_ponArma},
        {0x407635,5,{0xE9},1,(void*)hk_cuchillo},
        {0x4071DF,5,{0xE9},1,(void*)hk_dano},
        {0x40812F,5,{0xE9},1,(void*)hk_dibuja},
        {0x70FFA2,5,{0xE8,0xAE,0x1F,0xCF,0xFF},0,(void*)hk_mens},
        {0x710022,5,{0xE8,0x2E,0x1F,0xCF,0xFF},0,(void*)hk_mens2},
        {0x40D12A,5,{0xE9},1,(void*)hk_crea},
        {0x4031B1,5,{0xE9},1,(void*)hk_crea2},
        {0x40AB9B,5,{0xE9},1,(void*)hk_paso2},
        {0x401523,5,{0xE9},1,(void*)hk_paso3},
        {0x40CF59,5,{0xE9},1,(void*)hk_paso4},
        {0x476815,6,{0x8B,0x86,0xD0,0x04,0x00,0x00},1,(void*)st_rodillas},
        {0x40150F,5,{0xE9},1,(void*)hk_reloj},
        {0x40F236,5,{0xE9},1,(void*)hk_iniH},
        {0x40531C,5,{0xE9},1,(void*)hk_iniW},
        {0x40129E,5,{0xE9},1,(void*)st_derCuH},
        {0x4025D1,5,{0xE9},1,(void*)st_derCuW},
        {0x405DBC,5,{0xE9},1,(void*)hk_matrices},
        {0x6AE2BB,5,{0xE8,0xD0,0xF2,0xFF,0xFF},0,(void*)st_enemigos},
        {0x43A23A,5,{0xE8,0x1C,0x81,0xFC,0xFF},0,(void*)st_muerte},
        {0x6BA4A0,6,{0x55,0x8B,0xEC,0x83,0xEC,0x24},1,(void*)st_item},
        {0x8FD4FF,6,{0x8B,0x4D,0x08,0x83,0xF9,0x63},1,(void*)st_manoWesker},
        {0x6DFF3B,5,{0xE8,0x70,0x98,0xFF,0xFF},0,(void*)hk_tituloPaso},
        {0x6DFF24,5,{0xE8,0x57,0x8D,0xFF,0xFF},0,(void*)st_primero},
        {0x6DE02E,5,{0xE8,0x5D,0xBE,0xFF,0xFF},0,(void*)st_vuelve},
        {0x6DFFA2,7,{0x6A,0x01,0xE8,0x27,0x9B,0xFF,0xFF},1,(void*)st_nueva},
        {0x6E0811,6,{0x83,0xE8,0x04,0x74,0x1B,0x48},1,(void*)st_extraElige},
        {0x711801,5,{0xE8,0x6A,0x9B,0xCF,0xFF},0,(void*)hk_puntos},
        {0x6D685D,5,{0xE8,0x0F,0xDC,0xD2,0xFF},0,(void*)hk_mapasCrea},
        {0x6DB478,5,{0xE8,0x03,0xB4,0xFF,0xFF},0,(void*)hk_mapasPaso},
        {0x6AD381,5,{0xE8,0x94,0x45,0xD5,0xFF},0,(void*)hk_paqPide},
        {0x6AD399,5,{0xE8,0x54,0x59,0xD5,0xFF},0,(void*)hk_paqListo},
        {0x6AD3BF,5,{0xE8,0x2E,0x59,0xD5,0xFF},0,(void*)hk_paqListo},
        {0x4614D0,5,{0xA1},0,(void*)st_cuerpo},
        {0x4FF5C2,5,{0xE8,0x87,0x26,0xF0,0xFF},0,(void*)hk_u3Lugar},
        {0x4FF5D4,5,{0xE8,0xD2,0x50,0xF0,0xFF},0,(void*)hk_u3Giro},
        {0x4FF605,5,{0xE8,0x59,0xBB,0xF0,0xFF},0,(void*)hk_u3Muere},
        {0x5698C5,5,{0xE8,0xE6,0xF5,0xFF,0xFF},0,(void*)hk_armEspera},   // las armaduras no se turnan
        {0x569ABE,5,{0xE8,0xED,0xF3,0xFF,0xFF},0,(void*)hk_armEspera},
        {0x4011A4,5,{0xE9},1,(void*)hk_mapaIni},
        {0x40705E,5,{0xE9},1,(void*)hk_mapaPaso},
        {0x40317A,5,{0xE9},1,(void*)hk_playerLoad},
        {0x401055,5,{0xE9},1,(void*)hk_open},            // salto intermedio: el destino puede venir de otro mod
    };
    if(!g_nCh) logs("no added characters: maps and modes with the original ones");
    P[7].to=P[8].to=(void*)(u32)(((total()-1)<<8)|1);
    const int N=sizeof(P)/sizeof(P[0]);
    for(int i=0;i<N;i++){                              // todo o nada
        const u8* m=(const u8*)(P[i].va+g_delta); int n=P[i].orig[0]==0xE9||P[i].orig[0]==0xA1?1:P[i].orig[0]==0xFF?2:P[i].kind==3?3:P[i].len; bool ok=true;
        for(int k=0;k<n;k++) if(m[k]!=P[i].orig[k]) ok=false;
        if(!ok){ logx("ERROR: unexpected code (another version or another mod) at ",P[i].va); logs("No changes were applied. Ultimate Mercenaries needs game version 1.0.6."); return; }
    }
    a_pantallaIni=*(u32*)(0x40DE73+g_delta)+0x40DE77+g_delta;
    a_sndCall=*(u32*)(0x40ADD1+g_delta)+0x40ADD5+g_delta; a_strPlay=*(u32*)(0x40B5C4+g_delta)+0x40B5C8+g_delta; a_strCmd=*(u32*)(0x40DF63+g_delta)+0x40DF67+g_delta;
    a_mapaElegido=0x4083AA+g_delta; a_paqPide=0x40191A+g_delta; a_paqListo=0x402CF2+g_delta; a_mapaIni=*(u32*)(0x4011A5+g_delta)+0x4011A9+g_delta; a_mapaPaso=*(u32*)(0x40705F+g_delta)+0x407063+g_delta;
    a_ponArma=*(u32*)(0x402D7F+g_delta)+0x402D83+g_delta; { auto va=[](u32 t){ return *(u32*)(t+1+g_delta)+t+5+g_delta; }; a_cuchillo=va(0x407635); a_cupo=0x402707+g_delta; a_pideH=va(0x40743C); a_pideP=va(0x4072FC); a_sueltaH=va(0x40DDA0); a_sueltaP=va(0x403305); a_dano=va(0x4071DF); a_dibuja=va(0x40812F); a_crea=va(0x40D12A); a_crea2=va(0x4031B1); a_paso2=va(0x40AB9B); a_paso3=va(0x401523); a_paso4=va(0x40CF59); a_reloj=va(0x40150F); a_iniH=va(0x40F236); a_iniW=va(0x40531C); a_derH=va(0x40129E); a_derW=va(0x4025D1); } a_matrices=*(u32*)(0x405DBD+g_delta)+0x405DC1+g_delta; a_puntaje=0x40235B+g_delta; j_6ba4a6=0x6BA4A6+g_delta; j_92350f=0x92350F+g_delta; j_8fd505=0x8FD505+g_delta;
    a_abreMira=*(u32*)(0x40865D+g_delta)+0x408661+g_delta; a_camara=*(u32*)(0x40ABBF+g_delta)+0x40ABC3+g_delta; a_finCuadro=*(u32*)(0x40A6B5+g_delta)+0x40A6B9+g_delta; a_efectos=*(u32*)(0x401C09+g_delta)+0x401C0D+g_delta; a_fuentes=*(u32*)(0x40CCCB+g_delta)+0x40CCCF+g_delta; a_dibMod=*(u32*)(0x40C19A+g_delta)+0x40C19E+g_delta;
    a_tex1=*(u32*)(0x40AEF3+g_delta)+0x40AEF7+g_delta; a_tex2=*(u32*)(0x40D1D0+g_delta)+0x40D1D4+g_delta;
    a_mueve=*(u32*)(0x404652+g_delta)+0x404656+g_delta; a_resuelve=*(u32*)(0x4048A5+g_delta)+0x4048A9+g_delta;
    a_playerLoad=*(u32*)(0x40317B+g_delta)+0x40317F+g_delta;
    a_open=*(u32*)(0x401056+g_delta)+0x40105A+g_delta;
    j_6d8c86=0x6D8C86+g_delta; j_6d9e96=0x6D9E96+g_delta; a_6d8c80=0x6D8C80+g_delta; a_6d9e90=0x6D9E90+g_delta; a_6d9ad0=0x6D9AD0+g_delta; j_6dffa9=0x6DFFA9+g_delta; j_6e0819=0x6E0819+g_delta; j_6e0831=0x6E0831+g_delta; j_6e0846=0x6E0846+g_delta; a_quita=0x40D94A+g_delta;
    a_unitPtr=0x409615+g_delta; a_texObj=0x4094E4+g_delta; a_idSet=0x404471+g_delta; a_putInCase=0x405FF1+g_delta; a_arsenal=0x406EEC+g_delta;
    a_saveRec=0x40AA9C+g_delta; a_loadRec=0x40696A+g_delta; a_pG=0xC05F3C+g_delta; a_pSys=0xC05F40+g_delta;
    a_itemErase=0x40AA0B+g_delta; a_itemGet=0x403FBC+g_delta; a_itemFind=0x40E7AA+g_delta; a_itemArm=0x404E62+g_delta;
    a_maxAmmo=0x409EB2+g_delta; a_itemInfo=0x40B532+g_delta;
    static const u32 PO[4]={0x408B93,0x4065C3,0x401A46,0x401AA0}; for(int i=0;i<4;i++) a_pose[i]=*(u32*)(PO[i]+1+g_delta)+PO[i]+5+g_delta;
    a_ssLeon=0x780020+g_delta; a_ssName=*(u32*)(0x403D5B+g_delta)+0x403D5F+g_delta; a_drop5=*(u32*)(0x403FE0+g_delta)+0x403FE4+g_delta; a_drop2=*(u32*)(0x40465C+g_delta)+0x404660+g_delta; a_dropE=*(u32*)(0x409C60+g_delta)+0x409C64+g_delta;
    a_accion=*(u32*)(0x401583+g_delta)+0x401587+g_delta; a_modelo=*(u32*)(0x405AAC+g_delta)+0x405AB0+g_delta; a_ponModelo=*(u32*)(0x40CA9B+g_delta)+0x40CA9F+g_delta; j_753d18=0x753D18+g_delta; j_753e2e=0x753E2E+g_delta; j_8ff900=0x8FF900+g_delta; j_8ff9d2=0x8FF9D2+g_delta; j_8fd470=0x8FD470+g_delta; a_poseLeon=*(u32*)(0x406CA9+g_delta)+0x406CAD+g_delta; j_900b12=0x900B12+g_delta; j_900c70=0x900C70+g_delta;
    j_8ff995=0x8FF995+g_delta; j_6adcfe=0x6ADCFE+g_delta; j_6addb2=0x6ADDB2+g_delta;
    static_assert(sizeof(SITIOS)/sizeof(SITIOS[0])==19,"sitios"); for(u32 i=0;i<19;i++){ u32 v=SITIOS[i].va+g_delta; g_sitioOk[i]=*(u32*)(v+SITIOS[i].k)==0x4FC8; if(!g_sitioOk[i]) logx("style: another mod already changed this spot, skipped: ",SITIOS[i].va); }
    j_47681b=0x47681B+g_delta; j_6ad590=0x6AD590+g_delta; j_476878=0x476878+g_delta; j_47688a=0x47688A+g_delta;
    j_4572e8=0x4572E8+g_delta; j_grab=*(u32*)(0x401A1A+g_delta)+0x401A1E+g_delta;
    j_452cb3=0x452CB3+g_delta; j_452cbb=0x452CBB+g_delta; j_6db14d=0x6DB14D+g_delta; j_6db130=0x6DB130+g_delta; j_6db1b8=0x6DB1B8+g_delta;
    j_6db337=0x6DB337+g_delta; j_6db022=0x6DB022+g_delta;
    for(int i=0;i<N;i++){
        u32 a=P[i].va+g_delta; u8 b[8]; memset(b,0x90,8);
        if(P[i].kind==2){ u32 v=(u32)P[i].to; b[0]=(u8)(v>>8); write(a+(v&0xFF),b,1); }
        else if(P[i].kind==3){ b[0]=0xB9; *(u32*)(b+1)=(u32)P[i].to; write(a,b,P[i].len); }
        else { b[0]=P[i].kind?0xE9:0xE8; *(u32*)(b+1)=(u32)P[i].to-(a+5); write(a,b,P[i].len); }
    }
    agrandaSonidos(); ponFoto();
    AddVectoredExceptionHandler(1,(void*)caida);
    CreateThread(0,0,(void*)worker,0,0,0);
    cuidaApunta(); logx("OK: installed. Added characters: ",g_nCh);
}

// ---------- foto del maletin ----------
// Las del menu son la pantalla del maletin del propio juego. La primera vez que se juega con cada personaje el mod lo abre un instante, saca la misma
// toma y la guarda en Bin32\\mercenario\\fotos: el nombre lleva la firma de lo que hay adentro, asi que si cambia el arsenal se saca otra
enum { F_NADA, F_PEDIDA, F_ABIERTO, F_SACAR, F_CERRAR }; u8 g_foto=0; static u32 g_fotoT=0; u32 g_quieto=0; static bool g_fotoNo=false; u32 a_teclas,j_78ba12,j_78ba36,j_78bfd3,a_cursor,a_marcas,a_numeros;
static void fotoRuta(char* o,int c,bool todas){
    const Char& h=g_ch[c]; u32 f=0x811C9DC5; auto mas=[&](u32 v){ f=(f^v)*0x01000193; }; for(int i=0;i<h.n;i++){ const Item& t=h.it[i]; mas(t.id); mas(t.num); mas(t.lvl); mas(t.x); mas(t.y); mas(t.g); if(t.id==82) mas(3); } mas(2);      // 2: version de la toma; 3: con el arco, que antes salia tambien el del muneco
    char q[24]; q[0]=' '; for(int i=0;i<8;i++) q[1+i]="0123456789ABCDEF"[f>>(28-4*i)&15]; q[9]=0; join(o,g_dir,"mercenario\\fotos\\"); join(o+slen(o),h.dir,todas?" *":q); join(o+slen(o),".dds",""); }
static void* fotoTex(int c){                           // la que saco el juego, si ya esta
    char p[700]; fotoRuta(p,c,false); u32 n=0; u8* b=readAll(p,&n); if(!b) return 0; void* t=0;
    int r=(*(MakeTex*)(0x170CD18+g_delta))(*(void**)(0x10E92A8+g_delta),b,n,0xFFFFFFFE,0xFFFFFFFE,1,0,0x15,1,0xFFFFFFFF,0xFFFFFFFF,0,0,0,&t); freeB(b); if(r<0||!t) return 0; logs("image: case taken from the game"); return t; }
static float tramo(const short (*k)[2],int n,int y){ int i=0; while(i<n-2&&y>k[i+1][0]) i++; return k[i][1]+(float)(k[i+1][1]-k[i][1])*(y-k[i][0])/(k[i+1][0]-k[i][0]); }
// de la pantalla (w x h) a la foto del menu, 1280 x 768: el mismo encuadre, los mismos colores y el mismo borde que las originales
static void revelar(const u8* s,u32 w,u32 h,u32 paso,u8* o){
    static const float C[3][4]={{-.52878f,.48940f,1.03306f,-.00298f},{-.43675f,.47639f,.96164f,-.00651f},{-.47171f,.46925f,.98174f,.00769f}}; static u8 lut[3][256];
    for(int c=0;c<3;c++) for(int i=0;i<256;i++){ float x=i/255.f,v=((C[c][0]*x+C[c][1])*x+C[c][2])*x+C[c][3]; v=v*255+.5f; lut[c][i]=(u8)(v<0?0:v>255?255:v); }
    static const short IZ[][2]={{0,98},{61,102},{658,30},{712,44},{767,61}},DE[][2]={{0,1233},{60,1229},{645,1249},{767,1243}};
    float e=h/1080.f,ox=(w-h*16/9.f)/2; int m=e>1.35f?(int)(e*.77225f+.99f):1; if(m<1) m=1; if(m>4) m=4;
    for(int y=0;y<768;y++){ float l=tramo(IZ,5,y),r=tramo(DE,4,y),lu=y<=692?1:y>=738?0:(738-y)/46.f;
        for(int x=0;x<1280;x++,o+=4){ float a=x-l+1.f,b=r-x+1.f; if(b<a) a=b; if(a<=0){ *(u32*)o=0; continue; } if(a>1) a=1; float t[3]={0,0,0};
            for(int j=0;j<m;j++) for(int i=0;i<m;i++){ float u=((x+(i+.5f)/m-.5f)*.77225f+175.9f)*e+ox,v=((y+(j+.5f)/m-.5f)*.77225f+170.6f)*e; if(u<0) u=0; if(v<0) v=0; u32 p=(u32)u,q=(u32)v; if(p>w-2) p=w-2; if(q>h-2) q=h-2; float fx=u-p,fy=v-q; if(fx>1) fx=1; if(fy>1) fy=1; const u8* z=s+q*paso+p*4;
                for(int c=0;c<3;c++) t[c]+=(z[c]*(1-fx)+z[c+4]*fx)*(1-fy)+(z[c+paso]*(1-fx)+z[c+paso+4]*fx)*fy; }
            for(int c=0;c<3;c++) o[c]=(u8)(lut[c][(u8)(t[c]/(m*m)+.5f)]*lu); o[3]=(u8)(a*255); } } }
static bool g_corrida=false;
static bool encuadrada(const u8* o){                   // el borde claro del maletin tiene que estar a los dos lados: mide unos 205 en el original y de 142 a 163 en el HD Project
    u32 a=0,b=0,n=0; for(int y=300;y<340;y++) for(int i=0;i<7;i++){ a+=o[(y*1280+77+i)*4+1]; b+=o[(y*1280+1227+i)*4+1]; n++; } a/=n; b/=n; if(a>125&&b>125) return true; logx("photo: shifted ",a<<16|b); return false; }
static bool sacarFoto(void* dev){
    void *bb=0,*rt=0,*sm=0; u32 d[8]; memset(d,0,sizeof d); u32 lr[2]={0,0}; bool ok=false; int e;
    if((e=vt(dev,18,0,0,0,&bb))<0||!bb){ logx("photo: no screen ",(u32)e); return false; } vt(bb,12,d); u32 w=d[6],h=d[7]; int dif=(int)(w*9)-(int)(h*16);
    if(w<640||w>8192||h<360||h>8192||dif>(int)h/4||dif<-(int)h/4) logs("photo: the screen is not 16:9");
    else if((e=vt(dev,28,w,h,22,0,0,0,&rt,0))>=0&&(e=vt(dev,36,w,h,22,2,&sm,0))>=0&&(e=vt(dev,34,bb,0,rt,0,0))>=0&&(e=vt(dev,32,rt,sm))>=0&&(e=vt(sm,13,lr,0,0x10))>=0){
        u32 n=128+1280*768*4; u8* b=(u8*)VirtualAlloc(0,n,0x3000,4);
        if(b&&lr[1]){ u32* q=(u32*)b; q[0]=0x20534444; q[1]=124; q[2]=0x100F; q[3]=768; q[4]=1280; q[5]=1280*4; q[19]=32; q[20]=0x41; q[22]=32; q[23]=0xFF0000; q[24]=0xFF00; q[25]=0xFF; q[26]=0xFF000000; q[27]=0x1000;
            revelar((u8*)lr[1],w,h,lr[0],b+128); if(!encuadrada(b+128)) g_corrida=true; else{ g_corrida=false; char p[700]; join(p,g_dir,"mercenario\\fotos"); CreateDirectoryA(p,0);
            u8 fd[400]; fotoRuta(p,g_cur,true); void* f=FindFirstFileA(p,fd); if(f!=(void*)-1){ do{ char z[700]; join(z,g_dir,"mercenario\\fotos\\"); join(z+slen(z),(char*)fd+44,""); DeleteFileA(z); }while(FindNextFileA(f,fd)); FindClose(f); }      // la del arsenal anterior
            fotoRuta(p,g_cur,false); ok=writeAll(p,b,n); } }
        freeB(b); vt(sm,14);
    } else logx("photo: could not be copied ",(u32)e);
    suelta(sm); suelta(rt); suelta(bb); return ok; }
// ---------- como viene andando ----------
// Una linea por minuto y una por cada vez que pasa mas de un segundo y medio sin mostrar un cuadro: memoria del juego, memoria de video que le queda y
// cuanto de ese tiempo fue del mod. Sirve para saber si una trancada viene de aca o de afuera
static void estado(const char* que,u32 ms,u32 cuadros){
    char l[240]; join(l,que,""); cat(l,ms); join(l+slen(l)," ms",""); if(cuadros){ join(l+slen(l),", frames ",""); cat(l,cuadros); } join(l+slen(l),", used by the mod ",""); cat(l,g_modUs/1000); join(l+slen(l)," ms",""); g_modUs=0;
    typedef int(__stdcall* Pmi)(void*,void*,u32); typedef int(__stdcall* Gms)(void*); static Pmi pmi=0; static Gms gms=0; static bool ya=false; if(!ya){ ya=true; if(void* k=GetModuleHandleA("kernel32.dll")){ pmi=(Pmi)GetProcAddress(k,"K32GetProcessMemoryInfo"); gms=(Gms)GetProcAddress(k,"GlobalMemoryStatusEx"); } }
    u32 m[18]; memset(m,0,sizeof m); m[0]=40; if(pmi&&pmi(GetCurrentProcess(),m,40)){ join(l+slen(l),", game ",""); cat(l,m[8]>>20); join(l+slen(l)," MB",""); }
    u32 g[16]; memset(g,0,sizeof g); g[0]=64; if(gms&&gms(g)){ join(l+slen(l),", RAM used ",""); cat(l,g[1]); join(l+slen(l),"%, RAM free ",""); cat(l,g[5]<<12|g[4]>>20); join(l+slen(l)," MB, free for the game ",""); cat(l,g[13]<<12|g[12]>>20); join(l+slen(l)," MB",""); }
    if(void* dev=*(void**)(0x10E92A8+g_delta)){ join(l+slen(l),", free video memory ",""); cat(l,(u32)vt(dev,4)>>20); join(l+slen(l)," MB",""); } logs(l); }
static void vigilaCuadros(){
    static u32 antes=0,desde=0,n=0,largos=0; static bool ini=false; if(!ini){ ini=true; if(void* k=GetModuleHandleA("kernel32.dll")){ g_qpc=(Qpc)GetProcAddress(k,"QueryPerformanceCounter"); Qpc f=(Qpc)GetProcAddress(k,"QueryPerformanceFrequency"); if(f) f(&g_hz); } desde=antes=GetTickCountReal(); return; }
    u32 t=GetTickCountReal(),d=t-antes; antes=t; n++; static u32 modA=0; u32 mo=g_modUs>=modA?g_modUs-modA:g_modUs;
    static bool jug=false; bool ju=(*(u32*)(*(u8**)a_pG+0x54)&0x40000000)!=0; if(ju&&!jug){ g_tiron=0; g_tironT=t; } jug=ju;
    if(d>=70&&g_tiron<40&&ju){ g_tiron++; char l[330]; join(l,"hitch: ",""); cat(l,d); join(l+slen(l)," ms, second ",""); cat(l,(t-g_tironT)/1000); join(l+slen(l),", mod ",""); cat(l,mo/1000); join(l+slen(l)," ms, textures ",""); cat(l,g_texN); join(l+slen(l)," in ",""); cat(l,g_texUs/1000); join(l+slen(l)," ms, files ",""); cat(l,g_abre); if(g_abre){ join(l+slen(l),", last ",""); join(l+slen(l),g_ultimo,""); } logs(l); }
    g_texN=g_texUs=g_abre=0; modA=g_modUs; if(d>1500&&largos<200){ largos++; estado("WARNING: no frame shown for ",d,0); desde=t; n=0; } else if(t-desde>=60000){ estado("running: ",t-desde,n); desde=t; n=0; } }
extern "C" void __cdecl fotoMaletin(){                 // justo antes de mostrar cada cuadro
    vigilaCuadros(); Mide _m; marcasDibuja();
    if(!g_foto) return; u32 t=GetTickCount(),ab=*(u32*)(0xC77484+g_delta);
    if(!playing()||g_ch[g_cur].n==0){ g_foto=0; return; }
    if(g_foto==F_PEDIDA){ if(ab){ g_foto=F_ABIERTO; g_fotoT=t; g_quieto=0; } else if(t-g_fotoT>5000){ g_foto=0; logs("photo: not the right moment"); } return; }
    if(!ab||t-g_fotoT>8000){ if(ab) logs("photo: took too long"); g_foto=0; return; }
    if(g_foto<F_CERRAR&&t-g_fotoT>5000){ logs("photo: did not work, closing"); g_fotoNo=true; g_foto=F_CERRAR; return; }
    if(g_foto==F_SACAR){ void* dev=*(void**)(0x10E92A8+g_delta); g_corrida=false; bool ok=dev&&sacarFoto(dev); static u32 cual=0; static int van=0; if(cual!=g_fotoT){ cual=g_fotoT; van=0; } if(g_corrida&&++van<4 /* cada intento frena un poco el juego */){ g_quieto=t-600; g_foto=F_ABIERTO; return; } logs(ok?"photo: case ready":"ERROR: case photo"); if(ok){ g_img[g_cur][2].tex=0; g_img[g_cur][2].no=false; } else g_fotoNo=true; g_foto=F_CERRAR; } }
static void pedirFoto(){                               // al empezar la partida, con todo sin usar
    if(!g_fotoVa||g_fotoNo||g_foto||!playing()||g_modo||g_pr.ya||g_pr.pil) return; char p[700]; fotoRuta(p,g_cur,false); if(exists(p)) return; g_fotoT=GetTickCount(); g_foto=F_PEDIDA; logs("photo: opening the case"); }
extern "C" __declspec(naked) void st_foto(){ __asm {
    pushad
    call fotoMaletin
    popad
    mov eax, dword ptr [g_delta]
    mov eax, dword ptr [eax+10E92A8h]
    ret
}}
extern "C" __declspec(naked) void st_tecla(){ __asm {  // la tecla del maletin, con las mismas condiciones de siempre
    pushad
    call abreParaOrdenar
    popad
    mov eax, dword ptr [a_teclas]
    mov eax, dword ptr [eax]
    cmp byte ptr [g_foto], 1
    jne ya
    or eax, 100000h
ya: ret
}}
extern "C" u32 __cdecl esperaFoto(){                   // 0 = el juego sigue normal, 1 = esperar sin mirar teclas ni mouse, 2 = cerrar
    if(g_foto==F_CERRAR) return 2; if(g_foto<F_ABIERTO) return 0;
    for(u32 d=0xC781E4;d<=0xC781E8;d+=4) if(u8* o=*(u8**)(d+g_delta)) *(u32*)(o+4)&=~2u;      // el arma que tiene en la mano el muneco: el arco se mete en la toma. Al cerrar, el muneco se arma de nuevo
    u32 t=GetTickCount(); if(!g_quieto) g_quieto=t?t:1;
    if(g_foto==F_ABIERTO&&t-g_quieto>=900) g_foto=F_SACAR; return 1; }      // entra deslizandose y los numeros aparecen al final: tarda 0,7 segundos
extern "C" __declspec(naked) void st_quieto(){ __asm { // el maletin abierto, esperando que elijan algo
    mov dword ptr [edi+14h], 0
    pushad
    call esperaFoto
    cmp eax, 1
    popad
    jb sigue
    je espera
    jmp dword ptr [j_78ba36]
espera: jmp dword ptr [j_78bfd3]
sigue: jmp dword ptr [j_78ba12]
}}
extern "C" void __cdecl hk_marcas(void* x,u32 v){ ((void(__cdecl*)(void*,u32))a_marcas)(x,g_foto>=F_ABIERTO?0:v); }     // la E y el fondo de lo equipado
extern "C" void __cdecl hk_cursor(void* x,u32 v){
    typedef void(__cdecl* F)(void*,u32); if(g_foto<F_ABIERTO||!(v&0xFF)){ ((F)a_cursor)(x,v); return; }
    ((F)a_cursor)(x,0); ((F)a_marcas)(x,0); ((void(__cdecl*)(void*))a_numeros)(x); }
static void ponFoto(){                                 // van todos o ninguno, sin frenar al resto del mod
    u8 *a=(u8*)(0x95151F+g_delta),*b=(u8*)(0x76828B+g_delta),*c=(u8*)(0x78BA0B+g_delta),*k=(u8*)(0x405547+g_delta),*m=(u8*)(0x40C05E+g_delta); static const u8 Q[7]={0xC7,0x47,0x14,0,0,0,0}; bool ok=a[0]==0xA1&&*(u32*)(a+1)==0x10E92A8+g_delta&&b[0]==0xA1&&*(u32*)(b+1)==0xC5F690+g_delta&&k[0]==0xE9&&m[0]==0xE9; for(int i=0;i<7;i++) if(c[i]!=Q[i]) ok=false;
    if(!ok){ logs("photo: the case screen is modified in this game, skipped"); return; }
    a_teclas=0xC5F690+g_delta; j_78ba12=0x78BA12+g_delta; j_78ba36=0x78BA36+g_delta; j_78bfd3=0x78BFD3+g_delta; a_numeros=0x7873A0+g_delta; a_cursor=*(u32*)(k+1)+(u32)k+5; a_marcas=*(u32*)(m+1)+(u32)m+5;
    auto va=[](u8* d,u8 op,void* f,u32 n){ u8 z[8]; memset(z,0x90,8); z[0]=op; *(u32*)(z+1)=(u32)f-((u32)d+5); return write((u32)d,z,n); };
    va(a,0xE8,(void*)st_foto,5); va(b,0xE8,(void*)st_tecla,5); va(c,0xE9,(void*)st_quieto,7); va(k,0xE9,(void*)hk_cursor,5); va(m,0xE9,(void*)hk_marcas,5); g_fotoVa=true;
    char p[700]; join(p,g_dir,"mercenario\\fotos\\*.bmp"); u8 fd[400]; void* f=FindFirstFileA(p,fd); if(f!=(void*)-1){ do{ char y[700]; join(y,g_dir,"mercenario\\fotos\\"); join(y+slen(y),(char*)fd+44,""); DeleteFileA(y); }while(FindNextFileA(f,fd)); FindClose(f); } }      // las de la prueba 0.38, que pesaban mucho

// ---------- reenvio de X3DAudio ----------
static void* g_real=0; void *p_calc=0,*p_init=0;
extern "C" void __cdecl resolve(){
    if(g_real) return;
    char p[320]; u32 n=GetSystemDirectoryA(p,280); if(n&&n<280) join(p+n,"\\X3DAudio1_7.dll","");
    g_real=LoadLibraryA(p);
    if(!g_real){ logs("ERROR: X3DAudio1_7.dll is missing in Windows"); return; }
    p_calc=GetProcAddress(g_real,"X3DAudioCalculate"); p_init=GetProcAddress(g_real,"X3DAudioInitialize");
}
extern "C" __declspec(naked) void X3DAudioCalculate(){ __asm { 
    cmp dword ptr [p_calc], 0
    jne ok
    pushad
    call resolve
    popad
ok: jmp dword ptr [p_calc] }}
extern "C" __declspec(naked) void X3DAudioInitialize(){ __asm {
    cmp dword ptr [p_init], 0
    jne ok
    pushad
    call resolve
    popad
ok: jmp dword ptr [p_init] }}

// El mod va solo si el juego se abrio con el launcher, que deja mercenario\\pase.txt con la hora al pulsar Jugar. Se borra al leerlo y vale media hora: Steam
// puede tardar en abrir. Sin eso el juego queda como el original, salvo que en el launcher se haya elegido usarlo tambien desde Steam
static bool pase(){
    char p[340]; join(p,g_dir,"mercenario\\pase.txt"); u32 n=0,hora=0; u8* b=readAll(p,&n); if(!b) return false; b[n]=0; DeleteFileA(p); const char* s=(const char*)b; while(*s&&(*s<'0'||*s>'9')) s++; if(*s) num(s,&hora); freeB(b);
    u32 f[2]={0,0}; GetSystemTimeAsFileTime(f); u32 t=(f[1]<<9)|(f[0]>>23); return t-hora<2146; }
extern "C" int __stdcall DllMain(void* h,u32 reason,void*){
    if(reason!=1) return 1;
    DisableThreadLibraryCalls(h);
    u32 n=GetModuleFileNameA(h,g_dir,250); while(n&&g_dir[n-1]!='\\') n--; g_dir[n]=0;
    leerAjustes(); if(!pase()&&!g_aj.steam) return 1;      // dormido: ni registro, para no pisar el de la ultima partida con el mod
    { char a[340],b[340],c[340]; join(a,g_dir,"mercenario.log"); join(b,g_dir,"mercenario_anterior.log"); join(c,g_dir,"mercenario_anterior2.log"); u32 n=0; if(u8* x=readAll(b,&n)){ writeAll(c,x,n); freeB(x); } if(u8* x=readAll(a,&n)){ writeAll(b,x,n); freeB(x); } }      // si se tranca y se vuelve a abrir, lo que paso queda guardado
    logs("RE4 Ultimate Mercenaries v1.0");
    g_delta=(u32)GetModuleHandleA(0)-0x400000;
    leerAjustes(); leerPrueba(); loadChars(); leerAjustes(); leerRec(); install();
    return 1;
}
