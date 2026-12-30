// ---------- altura de la mira ----------
// Al abrir la mira el juego pone la camara en el medio de los dos ojos del personaje, que son los huesos 0x20 y 0x21, y la deja ahi hasta que se cierra.
// En el cuerpo de HUNK esos huesos son otra cosa (el 0x21 esta en el piso), asi que la mira quedaba a la altura de las rodillas: en la historia nunca
// lleva rifle. Con cualquier cuerpo pasa lo mismo si en ese cuadro los ojos no estan en su lugar. Si no quedan cerca de la cabeza se usa la cabeza, que es
// el hueso 4, y si tampoco sirve, la ultima altura buena
u32 a_abreMira;
extern "C" void __fastcall hk_abreMira(u8* cam,void*,const float* de,const float* a){
    u8* G=*(u8**)a_pG; bool ya=(*(u32*)(G+0x501C)&0x40)!=0; ((void(__thiscall*)(u8*,const float*,const float*))a_abreMira)(cam,de,a);
    u8* yo=*(u8**)(0xC537D4+g_delta); u8* o=*(u8**)(cam+0x710); if(ya||!yo||!o||(de&&a)||!(*(u32*)(G+0x54)&0x40000000)||!*(u8**)(yo+0xF4)) return;
    static float buena=0; static const u8* de_quien=0; static int de_cual=-2; int c=g_custom?g_cur:-1; if(de_quien!=yo||de_cual!=c){ de_quien=yo; de_cual=c; buena=0; }
    float inv[12],h[3]={0,0,0}; float* p=(float*)(o+0xFC); auto bien=[](float x,float lo,float hi){ return x>lo&&x<hi; };      // con un numero roto da falso
    bool m=((u32(__cdecl*)(const u8*,float*))(0x404D45+g_delta))(yo+0xC,inv)!=0;
    if(m){ const u8* cab=((const u8*(__thiscall*)(u8*,int))(0x402BEE+g_delta))(yo,4); float w[3]; memcpy(w,cab+0x70,12); ((void(__cdecl*)(const float*,const float*,float*))(0x404C5F+g_delta))(inv,w,h); }
    bool cabeza=m&&bien(h[1],900,2600)&&bien(h[0],-700,700)&&bien(h[2],-700,700);
    if(cabeza&&bien(p[0]-h[0],-160,160)&&bien(p[1]-h[1],-120,220)&&bien(p[2]-h[2],-190,190)){ buena=p[1]; return; }
    static int n=0; if(n++<20){ logx("aim: the eyes are out of place, height ",m&&bien(p[1],-30000,30000)?(u32)(int)p[1]:0x7FFFFFFF); logx("aim: head at ",cabeza?(u32)(int)h[1]:0); }
    if(cabeza){ p[0]=h[0]; p[1]=h[1]+76; p[2]=h[2]+85; } else { p[0]=0; p[1]=buena>0?buena:1700.f; p[2]=62; }
}
