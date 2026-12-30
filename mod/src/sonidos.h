// ---------- lugar para las listas de sonidos ----------
// Las listas de la sala, de las pisadas y de cada tipo de enemigo van una atras de otra en 64 KB fijos. Con varios tipos de los grandes no entraban: la
// ultima caia sobre la musica que se va cargando y el juego se cerraba al pedir uno de esos sonidos. Aca van a memoria propia, con lugar de sobra
static u8* g_banco=0; enum { BANCO=0x40000 };
static void agrandaSonidos(){
    static const struct{ u32 va; u8 k,op[2]; } S[]={{0x96AE90,2,{0x8B,0x15}},{0x96C405,2,{0x8B,0x0D}},{0x96C5A1,2,{0x8B,0x0D}},{0x96C5D4,2,{0x8B,0x0D}},{0x96FEE2,2,{0x8B,0x0D}},{0x96AE96,2,{0x81,0xC2}},{0x96C5DA,2,{0x81,0xC1}}};      // las cinco primeras leen donde empieza; las otras, el largo
    for(u32 i=0;i<7;i++){ const u8* a=(const u8*)(S[i].va+g_delta); if(a[0]!=S[i].op[0]||a[1]!=S[i].op[1]||*(const u32*)(a+2)!=(i<5?0x1220284+g_delta:0x10000)){ logx("sounds: another mod already changed this spot, skipped: ",S[i].va); return; } }
    g_banco=(u8*)VirtualAlloc(0,BANCO,0x3000,4); if(!g_banco){ logs("ERROR: no memory for more sounds"); return; }
    for(u32 i=0;i<7;i++){ u32 v=i<5?(u32)&g_banco:(u32)BANCO; write(S[i].va+g_delta+2,(u8*)&v,4); } logs("sounds: room enlarged"); }
static void anotaSonidos(){ const u8* s=*(const u8**)(0x12201FC+g_delta); if(!g_banco||!s) return; u32 a=*(const u32*)(s+0x910)-(u32)g_banco,b=*(const u32*)(s+0x70)-(u32)g_banco; logx("sounds: room used ",a); if(b!=BANCO) logx("  from the other end ",BANCO-b); }
