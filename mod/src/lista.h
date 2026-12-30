// ---------- la lista de objetos ----------
// El juego guarda los objetos (piezas del escenario, armas, cajas, pedazos) y los enemigos en una lista enganchada, los nuevos adelante. Al crear uno usa
// el primer lugar marcado como libre. Si ese lugar habia quedado marcado asi sin salir de la lista, lo limpia igual y la lista se corta ahi: todo lo mas
// viejo, o sea el escenario entero y el arma de la mano, deja de dibujarse hasta el final de la partida. Paso con una explosion y mucha gente encima.
// En cada cuadro se recuerda el orden; si falta alguno que sigue vivo, se vuelve a enganchar atras del ultimo
struct Orden{ u8* base; u32 n; u16 q[1024]; };
static Orden g_ordO,g_ordE; static u32 g_cortes=0;
static bool vivoU(const u8* o){ return (*(const u32*)(o+4)&0x601)==1; }
static void curaLista(u32 donde,Orden& a,const char* que){
    u32* m=(u32*)(donde+g_delta); u8* base=(u8*)m[1]; u32 n=m[2],paso=m[3]; if(!base||!paso||n<2||n>1024||(m[4]&0xFF)) return;
    static u8 esta[1024]; u8* fin=0; memset(esta,0,n);
    for(u8* o=(u8*)m[5];o;o=*(u8**)(o+8)){ u32 d=(u32)(o-base); if(o<base||d%paso||d/paso>=n||esta[d/paso]){ a.n=0; return; } esta[d/paso]=1; fin=o; }      // apunta afuera o da vueltas: no se toca
    if(a.base==base&&a.n&&fin){
        u32 vuelven=0; u8* corte=fin;
        for(u32 i=0;i<a.n;i++){ u32 k=a.q[i]; if(k>=n||esta[k]||!vivoU(base+k*paso)) continue;
            u8* o=base+k*paso; *(u8**)(o+8)=0; *(u8**)(fin+8)=o; fin=o; esta[k]=1; vuelven++; }
        if(vuelven&&g_cortes++<12){ logx(que,vuelven); logx("  cut at type ",corte[0x100]); logx("  code ",*(u32*)corte-g_delta); logx("  flags ",*(u32*)(corte+4)); }
    }
    a.base=base; a.n=0; for(u8* o=(u8*)m[5];o&&a.n<n;o=*(u8**)(o+8)) a.q[a.n++]=(u16)((u32)(o-base)/paso);
}
static void curaListas(){
     curaLista(0xC066C0,g_ordO,"list: objects put back "); curaLista(0xBFCB04,g_ordE,"list: enemies put back "); }
