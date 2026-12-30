// ---------- tamano de lo que se ve en pantalla ----------
// El juego dibuja cada pieza de la pantalla con su matriz. Aca se achica justo antes de dibujarla y despues se deja como estaba, asi nada se acumula y
// se puede cambiar en plena partida. Cada grupo se achica hacia su borde: el tiempo a la esquina de arriba a la izquierda, la racha a la de arriba a la
// derecha, la vida a la de abajo a la derecha y el progreso de la carrera al borde de arriba. La pantalla va de -320 a 320 y de -180 a 180
struct Achica{ float s,x,y; };                          // punto nuevo = punto * s + (x,y)
static Achica hacia(u32 pct,float ax,float ay){ float s=(float)(int)pct/100.f; Achica a={s,ax*(1-s),ay*(1-s)}; return a; }
static bool achica(u8* u,Achica& a){
    if(!(*(u32*)(*(u8**)a_pG+0x54)&0x40000000)) return false; const Ajustes& j=g_aj; if(j.tTiempo==100&&j.tRacha==100&&j.tArmas==100&&j.tRetos==100&&j.tVida==100) return false;
    auto es=[&](u32 m){ u8* b=*(u8**)(m+0x50+g_delta); return b&&u>=b&&u<b+*(int*)(m+g_delta)*0x144; };
    u8* r=u; for(int i=0;i<8&&*(u8**)(r+0x68);i++) r=*(u8**)(r+0x68);      // la pieza de la que cuelga: dice de que grupo es
    if(u[2]==0x22&&es(0xC6D7C4)){                       // tiempo, puntos y racha
        Achica iz=hacia(j.tTiempo,-320,180),de=hacia(j.tRacha,320,180); u8 q=r[1];
        if(q==0||q==0x25||q==0x0C||q==0x3C||q==0x20){ a=iz; return true; } if(q==0x14||q==0x18){ a=de; return true; }
        if(q!=0x2F) return false;                       // los puntos que se suman salen a la derecha y viajan hasta el contador: van pasando de un tamano al otro
        float w=(180.f-*(float*)(r+0x14))/486.f; w=w<0?0:w>1?1:w; a.s=de.s+(iz.s-de.s)*w; a.x=de.x+(iz.x-de.x)*w; a.y=de.y+(iz.y-de.y)*w; return true; }
    if(r[2]!=0x21||!es(0xC55F08)) return false;         // el dibujo de la bala (0x32) y la carga de la P.R.L. (0x34) son grupos aparte, colgados del medidor
    if(u[2]==0x21&&u[3]>=0x40&&u[3]<0x46&&u[3]!=cartelDe((*(u8**)a_pG)[0x4FC8])){      // la imagen del nombre de otro personaje: ahi van los retos o el progreso de la carrera
        if(carrera()){ a=hacia(j.tArmas,0,180); return true; }
        float t=(float)(int)j.tTiempo/100.f,s=(float)(int)j.tRetos/100.f; a.s=s; a.x=-320+37*t+283*s; a.y=180-82*t-98*s; return true; }      // el reto queda pegado abajo del contador
    a=hacia(j.tVida,320,-180); return true; }
static bool libreSi(); static u8* piezaLibre();
u32 a_dibuja; extern "C" void __cdecl hk_dibuja(u8* u){
    typedef void(__cdecl* F)(u8*); if(libreSi()){ if(u==piezaLibre()) ((F)a_dibuja)(u); return; } Achica a; if(!achica(u,a)){ ((F)a_dibuja)(u); return; }
    float* m=(float*)(u+8); float g[8]; memcpy(g,m,32); for(int i=0;i<8;i++) m[i]=g[i]*a.s; m[3]+=a.x; m[7]+=a.y;
    ((F)a_dibuja)(u); memcpy(m,g,32); }
