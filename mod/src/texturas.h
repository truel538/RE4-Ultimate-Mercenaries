// ---------- texturas que el juego instalado no tiene ----------
// Los paquetes de imagenes del HD Project traen mas imagenes que los del juego original (el 07000000 tiene 509 contra 361). Un modelo hecho con archivos del HD
// puede pedir una de las que sobran, y el juego original no mira el tope: lee fuera de la lista y se cierra. Aca se corrige el pedido antes de que lo busque.
// Las granadas y la cara y el ojo de Leon estan en el original en otro lugar; para lo demas va la primera imagen del paquete
static const u32* imagenes(u32 paq){ const u32* t=(const u32*)(0x10BA0B0+g_delta); for(int i=0;i<64;i++) if(t[3*i+1]==paq) return (const u32*)t[3*i]; return 0; }
// En el juego original las granadas estan en el paquete de Leon (01000008), y el de un personaje del creador trae ahi cuadraditos blancos. Las de verdad las deja el
// launcher en _preparado\\granadas.bin, sacadas del juego instalado, y aca se ponen en su lugar cada vez que se carga un paquete asi. Con el HD Project no existe ese
// archivo y no se toca nada
static void granadasOriginal(){
    static u8* g=0; static bool ya=false; if(!ya){ ya=true; char p[340]; join(p,g_dir,"mercenario\\_preparado\\granadas.bin"); u32 n=0; g=readAll(p,&n); if(g){ u32* c=(u32*)g; bool ok=n>=64&&c[0]==0x31415247&&c[2]<=5&&c[3]<=n; for(u32 i=0;ok&&i<c[2];i++){ u32 k=c[4+2*i],o=c[5+2*i]; if(k>21||(o&15)||o<64||o+16>n||*(u32*)(g+o)>n-o-16) ok=false; } if(!ok) g=0; } if(g) logs("grenades: pictures of the original game"); }
    if(!g) return; const u32* com=imagenes(0x07000000); if(!com||com[0]!=0x07000000||com[1]>=400) return; u32* q=(u32*)imagenes(0x01000008); if(!q||q[0]!=0x01000008||q[1]<30||q[1]>=2000) return;
    u32* c=(u32*)g; for(u32 i=0;i<c[2];i++){ u32& v=q[2+c[4+2*i]]; u32* mia=(u32*)(g+c[5+2*i]); if(v<=0x10000||v==(u32)mia||v<(u32)q||*(u32*)v>1000) continue; mia[1]=0xFFFFFFFF; v=(u32)mia; static int l=0; if(l<10){ l++; logx("grenades: picture placed ",c[4+2*i]); } } }
static void corrige(u32* e){                           // e: paquete e imagen; el byte alto de la imagen en FF es que ya esta resuelta
    if(!e||e[1]>>24==0xFF) return; granadasOriginal(); const u32* p=imagenes(e[0]); if(!p||p[0]!=e[0]||!p[1]||e[1]<p[1]) return;
    static const u16 C[][2]={{362,18},{364,19},{375,20},{421,13},{435,13}}; u32 a=e[0],b=e[1]; const u32* q=a==0x07000000?imagenes(0x01000008):0; e[1]=0;
    if(q&&q[0]==0x01000008) for(auto& c:C) if(c[0]==b&&c[1]<q[1]){ e[0]=0x01000008; e[1]=c[1]; }
    static int v=0; if(v<8){ v++; logx("texture not in this game, pack ",a); logx("  image ",b); logx("  using ",e[0]); logx("  image ",e[1]); } }
u32 a_tex1,a_tex2;
extern "C" void __cdecl hk_corrige(u32* e){ corrige(e); }
extern "C" __declspec(naked) void hk_tex1(){ __asm { push dword ptr [esp+8]
    call hk_corrige
    add esp,4
    jmp dword ptr [a_tex1] } }
extern "C" __declspec(naked) void hk_tex2(){ __asm { push dword ptr [esp+8]
    call hk_corrige
    add esp,4
    jmp dword ptr [a_tex2] } }
