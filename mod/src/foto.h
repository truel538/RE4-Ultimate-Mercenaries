extern u8 g_foto;
// ---------- modo foto: F9 en plena partida, la tecla elegida en el launcher, o mantener apretado el stick derecho del control ----------
// Se frena todo con las mismas marcas que usa el juego al abrir el maletin (G+0x170) y ademas las tareas del cuarto, asi no corre el tiempo ni sale nadie.
// La camara se mueve escribiendo el lugar (G+0x118), hacia donde mira (G+0x124) y el zoom (G+0x134) justo antes de que el juego arme con eso las matrices.
// Al salir se deja la camara y las marcas como estaban. El reloj del mod tambien se frena: ver tiempo()
struct Libre{ bool si,ayuda,corrio; u8 vel; float ini[6]; u8 oculto; u32 frena,dibujo,ayudaT,visto; float cam[0x3E]; float p[3],yaw,pit,fov,v[3],vy,vp,vz; long long antes; };
static Libre g_li; enum { L_YO=1,L_ENE=2,L_COSAS=4,L_EFEC=8,L_CAJAS=16,L_MAPA=32 };
static bool libreSi(){ return g_li.si; }
static float senof(float a){ float r; __asm { fld a
    fsin
    fstp r } return r; }
static float cosenof(float a){ float r; __asm { fld a
    fcos
    fstp r } return r; }
static float raizf(float a){ float r; __asm { fld a
    fsqrt
    fstp r } return r; }
static float atanf2(float y,float x){ float r; __asm { fld y
    fld x
    fpatan
    fstp r } return r; }
static float entre(float x,float lo,float hi){ return x<lo?lo:x>hi?hi:x; }
typedef short(__stdcall* TecF)(int); typedef u32(__stdcall* PadF)(u32,void*); static TecF g_tecF=0; static PadF g_padF=0;
static bool alFrente(){
    typedef void*(__stdcall* Ven)(); typedef u32(__stdcall* Pro)(void*,u32*); typedef u32(__stdcall* Yo)(); static Ven ven=0; static Pro pro=0; static Yo quien=0; static bool ya=false;
    if(!ya){ ya=true; if(void* m=GetModuleHandleA("user32.dll")){ g_tecF=(TecF)GetProcAddress(m,"GetAsyncKeyState"); ven=(Ven)GetProcAddress(m,"GetForegroundWindow"); pro=(Pro)GetProcAddress(m,"GetWindowThreadProcessId"); } if(void* m=GetModuleHandleA("kernel32.dll")) quien=(Yo)GetProcAddress(m,"GetCurrentProcessId");
        static const char* const X[]={"xinput1_3.dll","xinput9_1_0.dll","xinput1_4.dll"}; for(auto x:X) if(!g_padF) if(void* m=GetModuleHandleA(x)) g_padF=(PadF)GetProcAddress(m,"XInputGetState"); }
    if(!g_tecF||!ven||!pro||!quien) return false; u32 p=0; pro(ven(),&p); return p==quien(); }
static bool tecla(int k){ return g_tecF&&(g_tecF(k)&0x8000); }
// de quien es una cosa que se dibuja: el arma, el escudo o el sombrero cuelgan de un hueso de su dueno. Devuelve el dueno, o 0 si esta suelta
static u8* colgadoDe(u8* p){
    u8* b=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta),t=*(u32*)(0xBFCB10+g_delta); if(!b||!t) return 0;
    for(int v=0;p&&v<48;v++){
        if(p>=b&&p<b+n*t) return b+(u32)(p-b)/t*t;
        for(u8* e=*(u8**)(0xBFCB18+g_delta);e;e=*(u8**)(e+8)){ int k=0; for(u8* q=*(u8**)(e+0xF4);q&&k<400;q=*(u8**)(q+0xF4),k++) if(q==p) return e; }
        p=*(u8**)(p+0x6C); }
    return 0; }
static u8* duenoDe(u8* o){ u8* h=*(u8**)(o+0xF4); return colgadoDe(h?*(u8**)(h+0x6C):*(u8**)(o+0x6C)); }
// en la lista de enemigos el juego pone tambien los barriles, las cajas, las antorchas, las puertas y demas: se distinguen por su clase
static u32 deQuien(const u8* e){
    if(e==*(u8**)(0xC537D4+g_delta)) return L_YO;
    switch(*(const u32*)e-g_delta){
        case 0xB14F24: case 0xB14FE4: return L_CAJAS;                                      // caja, barril
        case 0xB150A4: return L_COSAS;                                                     // objeto
        case 0xB14E94: case 0xB14EC4: case 0xB14F54: case 0xB14F84: case 0xB14FB4: case 0xB15014: case 0xB15044: case 0xB15074:      // mueble, puerta, estante, ventana, antorcha, arbol, roca, palanca
        case 0xB150D4: case 0xB15104: case 0xB15134: case 0xB15194: case 0xB10ED0: return L_MAPA; }      // golpeable, tablas, trampa, barra, marca
    return L_ENE; }                                                                        // los enemigos, sus armas y sus escudos
u32 a_dibMod; extern "C" void __cdecl hk_dibMod(u8* o){
    if(g_li.si&&(g_li.oculto&(7|L_CAJAS))&&o[0x12E]!=2){          // 2 son las piezas del mapa
        u8* c=*(u8**)(0xC066D4+g_delta); bool suelta=false; for(int k=0;c&&k<600&&!suelta;c=*(u8**)(c+8),k++) suelta=c==o;
        u8* d=suelta?duenoDe(o):o; if(g_li.oculto&(!d?L_COSAS:deQuien(d))) return; }
    ((void(__cdecl*)(u8*))a_dibMod)(o); }
// los ojos que brillan, los relojes, la sangre y el humo no son cosas sino efectos sueltos. Cada uno sabe de que personaje cuelga, o tiene el numero de
// brillo que le toco al objeto del piso (item+0x81). Lo que se esconde se apaga solo mientras el juego arma el cuadro y enseguida se deja como estaba
static u32 deEfecto(const u8* o){ u32 c=deQuien(o); return c==L_MAPA?L_EFEC:c; }      // el fuego de una antorcha es un efecto del mapa
// El destello de antorchas y faroles (ESP_FLARE, 0x609740) se crea de nuevo en cada paso, ya en coordenadas de pantalla: +0x30 = 0xF8 y +0xFB = 8. Con todo
// quieto queda clavado en la pantalla, y se dibuja aunque la antorcha este detras de una pared: en modo foto se esconde siempre
static bool destello(const u8* q,int donde){ return donde==0x24&&(q[0xFB]==8||*(const u32*)q==0xB15D54+g_delta); }      // el de las antorchas es una clase aparte (0x5F3C10 calcula el lugar, 0x5F3F50 lo dibuja); los otros tres (0x5F1330, 0x5FBE80 y 0x609740) se reconocen por +0xFB
static u32 clase(u8* e,int donde,int grupo,const u32* it){
    u8* o=*(u8**)(e+donde); if(o&&(*(u32*)(o+4)&0x201)==1&&*(u32*)(o+0xF8)==*(u32*)(e+donde+4)){
        u8* b=*(u8**)(0xBFCB08+g_delta); u32 n=*(u32*)(0xBFCB0C+g_delta)**(u32*)(0xBFCB10+g_delta); if(o>=b&&o<b+n) return deEfecto(o);
        u8* c=*(u8**)(0xC066D4+g_delta); for(int k=0;c&&k<600;c=*(u8**)(c+8),k++) if(c==o){ u8* d=duenoDe(o); return !d?L_COSAS:deEfecto(d); } return L_EFEC; }
    if(donde==0x24){ u8* p=*(u8**)(e+0x2C); if(p&&p!=*(u8**)(0xC53664+g_delta)) if(u8* d=colgadoDe(p)) return deEfecto(d); }      // sin dueno, pero colgado de un hueso
    u8 g=e[grupo]; return g&&(it[g>>5]>>(g&31)&1)?L_COSAS:L_EFEC; }
static void apagando(u8* e,u32 n,u32 paso,int si,int donde,int grupo,void(__cdecl* f)()){
    if(!g_li.si||!e||n>8000){ f(); return; }
    u32 it[8]={0}; if(u8* m=*(u8**)(0xC63E98+g_delta)){ u32 p=*(u32*)(m+0x8C); for(int k=0;k<1024&&p&&p!=0xFFFFFFFF;k++){ u8* q=(u8*)(p&~1u); if(q[0x35]==3&&q[0x81]) it[q[0x81]>>5]|=1u<<(q[0x81]&31); p=*(u32*)q; } }
    static u8 marca[1000]; memset(marca,0,sizeof marca); u8 oc=g_li.oculto;
    for(u32 i=0;i<n;i++){ u8* q=e+i*paso; if(!(q[si]&1)) continue; if(destello(q,donde)){ q[si]&=~1; marca[i>>3]|=1<<(i&7); continue; } u32 c=clase(q,donde,grupo,it); if((oc&c)||((oc&L_EFEC)&&c!=L_COSAS)){ q[si]&=~1; marca[i>>3]|=1<<(i&7); } }
    f(); for(u32 i=0;i<n;i++) if(marca[i>>3]>>(i&7)&1) e[i*paso+si]|=1; }
u32 a_efectos,a_fuentes;
extern "C" void __cdecl hk_efectos(){ u8* m=*(u8**)(0xC53660+g_delta); apagando(m?*(u8**)(m+0xC5E0):0,m?*(u32*)(m+0xC5E8):0,0x168,0x14,0x24,6,(void(__cdecl*)())a_efectos); }
extern "C" void __cdecl hk_fuentes(){ apagando(*(u8**)(0xC54A50+g_delta),*(u32*)(0xC54A54+g_delta),0xD0,0x10,0x1C,2,(void(__cdecl*)())a_fuentes); }
// ---------- cartel con las teclas ----------
// el stick derecho para arriba: mira para arriba (1) o para abajo (0, como viene). La cruceta abajo lo da vuelta y queda guardado
static bool ejeY(bool cambia=false){ static int v=-1; char p[340]; join(p,g_dir,"mercenario_foto.txt"); if(v<0){ v=0; u32 n=0; u8* b=readAll(p,&n); if(b&&n&&b[0]=='1') v=1; if(b) freeB(b); } if(cambia){ v=!v; char c=(char)('0'+v); writeAll(p,&c,1); } return v==1; }
static void dibujarLibre(){
    memset(g_tga,0,sizeof g_tga); g_tga[2]=2; g_tga[12]=PW&255; g_tga[13]=PW>>8; g_tga[14]=PH&255; g_tga[15]=PH>>8; g_tga[16]=32; g_tga[17]=0x28; if(!letras()) return; caja(0,0,PW,PH,0x000000,150);
    const char* s=X("MODO FOTO","PHOTO MODE"); escribe(1,8,3,s,cola(s),0xFFB046); bool c=conControl(); enum { B=0xFFFFFF,G_=0xB8B8B8 };
    filaDer(1,3,c?X("{-} invertir cámara  {B} volver","{-} invert camera  {B} back"):X("[w] zoom    [*] volver","[w] zoom    [*] back"),B);
    filaJusta(1,8,34,c?X("{l} mover  {r} mirar  {1}{2} altura  {L}{R} zoom","{l} move  {r} look  {1}{2} height  {L}{R} zoom"):X("[W][A][S][D] mover  [Q][E] altura  [m] mirar","[W][A][S][D] move  [Q][E] height  [m] look"),B);
    // lo que se puede ocultar: en verde lo que se ve, en gris lo oculto
    static const char* const ES[]={"Tú","Enemigos","Objetos","Efectos","Cajas"}; static const char* const EN[]={"You","Enemies","Objects","Effects","Crates"}; static const char* const DC[]={"{X} ","{Y} ","{A} ","{(} ","{)} "}; static const char* const DT[]={"[1] ","[2] ","[3] ","[4] ","[5] "}; int x=8,ab=c?3:4;
    for(int i=0;i<5;i++){ if(i==ab) x=8; char t[60]; join(t,c?DC[i]:DT[i],ingles()?EN[i]:ES[i]); x+=fila(1,x,i<ab?65:96,t,g_li.oculto>>i&1?0x808080:VERDE)+(c?12:6); }
    if(c){ filaDer(1,65,X("{v}{r} cartel","{v}{r} panel"),G_); filaDer(1,96,g_li.vel==1?X("{v}{l} velocidad: rápida","{v}{l} speed: fast"):g_li.vel==2?X("{v}{l} velocidad: lenta","{v}{l} speed: slow"):X("{v}{l} velocidad: normal","{v}{l} speed: normal"),G_); }
    else{ fila(1,x+2,96,X("[^] rápido  [~] lento","[^] fast  [~] slow"),G_); filaDer(1,96,X("[H] cartel","[H] panel"),G_); } }
static u8* piezaLibre(){ int b=panelBase(); if(b<0) return 0; void* m=(void*)(0xC55F08+g_delta); u8* u=((UnitPtrH)a_unitPtr)(m,cartelDe(BASES[b].pl),0x21); return u&&u[3]==cartelDe(BASES[b].pl)?u:0; }
static void cartelLibre(){
    int b=panelBase(); u8* u=piezaLibre(); if(!u) return; if(!g_li.ayuda){ *u&=~8; return; }
    u32 h=0xF0000000u|g_li.oculto|(u32)g_li.vel<<8|(conControl()?0x1000u:0u); if(h!=g_li.visto){ dibujarLibre(); ((void(__cdecl*)())(0x403C0B+g_delta))(); paint(g_pic[b].tex,g_tga,sizeof g_tga); ((void(__cdecl*)())(0x407068+g_delta))(); g_li.visto=h; g_pic[b].shown=-3; }
    // abajo a la izquierda. Se cuenta desde el medidor de vida, en 230,-110, que el juego esconde mientras esta todo quieto
    u8* r=u; for(int i=0;i<8&&*(u8**)(r+0x68);i++){ r=*(u8**)(r+0x68); *r|=8; }
    *u|=8; *(float*)(u+0x94)=-312.f-230.f; *(float*)(u+0x98)=-108.f+110.f; *(float*)(u+0xDC)=256.f; *(float*)(u+0xE0)=64.f; u[0xEC]=u[0xED]=u[0xEE]=u[0xEF]=0xFF; }
// ---------- entrar, salir y moverse ----------
static void marcasLibre(u8* G){ *(u32*)(G+0x170)=0xFFFFFFBF; u32 q=0x40000000u; *(u32*)(G+0x58)=(*(u32*)(G+0x58)&~q)|(g_li.oculto&L_YO?0x40000000u:0); }
static void salirLibre(){
    if(!g_li.si) return; u8* G=*(u8**)a_pG; g_li.si=false; g_li.ayuda=false; *(u32*)(G+0x170)=g_li.frena; *(u32*)(G+0x58)=g_li.dibujo; memcpy(G+0x74,g_li.cam,sizeof g_li.cam);
    if(u8* u=piezaLibre()) *u&=~8; int b=panelBase(); if(b>=0&&g_li.visto) g_pic[b].shown=-2; tiempoSigue(); logs("photo mode: off"); }
static bool sePuedeLibre(u8* G){
    return (*(u32*)(G+0x54)&0x40000000)&&G[0x20]==3&&*(u8**)(0xC537D4+g_delta)&&*(short*)(G+0x4FB4)>0&&!(*(u32*)(G+0x170)&0xF0000000u)&&!(*(u32*)(G+0x501C)&0x140040)&&!(*(u32*)(G+0x5020)&0x10000000)&&!*(u32*)(0xC77484+g_delta)&&*(float*)(0xC4D818+g_delta)>0&&!g_foto; }
static void entrarLibre(u8* G){
    Libre& l=g_li; memset(&l,0,sizeof l); l.frena=*(u32*)(G+0x170); l.dibujo=*(u32*)(G+0x58); memcpy(l.cam,G+0x74,sizeof l.cam); memcpy(l.p,G+0x118,12); const float* a=(float*)(G+0x124); float d[3]; for(int i=0;i<3;i++) d[i]=a[i]-l.p[i];
    l.yaw=atanf2(d[0],d[2]); l.pit=entre(atanf2(d[1],raizf(d[0]*d[0]+d[2]*d[2])),-1.5f,1.5f); l.fov=entre(*(float*)(G+0x134),5,100); memcpy(l.ini,l.p,12); l.ini[3]=l.yaw; l.ini[4]=l.pit; l.ini[5]=l.fov; l.ayuda=true; l.ayudaT=GetTickCountReal(); l.antes=reloj(); l.si=true; tiempoPara(); marcasLibre(G); logs("photo mode: on"); }
static void moverLibre(u8* G,bool frente){
    Libre& l=g_li; long long n=reloj(); float dt=g_hz?(float)(n-l.antes)/(float)g_hz:0.016f; l.antes=n; dt=entre(dt,0,0.1f); float x=0,y=0,z=0,gx=0,gy=0,zo=0,rap=1,mx=0,my=0;
    if(frente){
        x=(float)(tecla('D')-tecla('A')); z=(float)(tecla('W')-tecla('S')); y=(float)(tecla('E')-tecla('Q')); gx=(float)(tecla(0x27)-tecla(0x25)); gy=(float)(tecla(0x26)-tecla(0x28)); zo=(float)(tecla('X')-tecla('Z')); if(tecla(0x10)) rap=3.5f; if(tecla(0x11)) rap=0.25f;
        u8** mg=*(u8***)(0x121EFEC+g_delta); u8* mo=mg?*mg:0; if(mo){ mx=(float)*(int*)(mo+0x64); my=(float)*(int*)(mo+0x68); float r=(float)*(int*)(mo+0x6C); if(r) l.fov=entre(l.fov-r*l.fov*0.0006f,5,100); if(mx>2000||mx<-2000||my>2000||my<-2000) mx=my=0; }
        static u32 falta=0; u32 st[8]={0},t=GetTickCountReal(); if(g_padF&&t-falta>2000){ if(g_padF(0,st)) falta=t; else{
            auto eje=[](u32 v,int s){ float f=(float)(short)(v>>s)/32767.f; float a=f<0?-f:f; return a<0.2f?0.f:(a-0.2f)/0.8f*f; }; auto gat=[](u32 v,int s){ u32 k=v>>s&255; return k<30?0.f:(float)(int)k/255.f; };
            x+=eje(st[2],0); z+=eje(st[2],16); gx+=eje(st[3],0); gy+=eje(st[3],16)*(ejeY()?1.f:-1.f); y+=gat(st[1],24)-gat(st[1],16); if(st[1]&0x100) zo-=1; if(st[1]&0x200) zo+=1; if(rap==1) rap=l.vel==1?3.5f:l.vel==2?0.25f:1.f; } } }
    float q=dt*12; if(q>1) q=1; l.v[0]+=(x-l.v[0])*q; l.v[1]+=(y-l.v[1])*q; l.v[2]+=(z-l.v[2])*q; l.vy+=(gx-l.vy)*q; l.vp+=(gy-l.vp)*q; l.vz+=(zo-l.vz)*q;      // arranca y frena suave
    float k=l.fov/50.f; if(k>1) k=1; l.yaw-=l.vy*dt*1.6f*k+mx*0.0022f*k; l.pit=entre(l.pit+l.vp*dt*1.2f*k-my*0.0022f*k,-1.5f,1.5f); l.fov=entre(l.fov-l.vz*dt*l.fov,5,100); while(l.yaw>3.14159265f) l.yaw-=6.2831853f; while(l.yaw<-3.14159265f) l.yaw+=6.2831853f;
    float sy=senof(l.yaw),cy=cosenof(l.yaw),sp=senof(l.pit),cp=cosenof(l.pit),v=3000.f*rap*dt; const float* yo=(float*)(*(u8**)(0xC537D4+g_delta)+0x94);
    l.p[0]+=v*(l.v[2]*sy*cp-l.v[0]*cy); l.p[1]+=v*(l.v[2]*sp+l.v[1]); l.p[2]+=v*(l.v[2]*cy*cp+l.v[0]*sy); for(int i=0;i<3;i++) l.p[i]=entre(l.p[i],yo[i]-80000.f,yo[i]+80000.f);
    const float a[6]={l.p[0],l.p[1],l.p[2],l.yaw*2000,l.pit*2000,l.fov*20}; for(int i=0;i<6;i++){ float d=a[i]-l.ini[i]*(i<3?1.f:i<5?2000.f:20.f); if(d>4||d<-4) l.corrio=true; } }
static void ponCamara(u8* G){ Libre& l=g_li; float cp=cosenof(l.pit); float* p=(float*)(G+0x118); float* a=(float*)(G+0x124); p[0]=l.p[0]; p[1]=l.p[1]; p[2]=l.p[2]; a[0]=l.p[0]+2000*senof(l.yaw)*cp; a[1]=l.p[1]+2000*senof(l.pit); a[2]=l.p[2]+2000*cosenof(l.yaw)*cp;
    *(float*)(G+0x130)=0; *(float*)(G+0x134)=l.fov; float* u=(float*)(G+0x138); u[0]=0; u[1]=1; u[2]=0;
    // el resto (la matriz de G+0x74 y las direcciones) lo saca el juego de esos tres. Con eso elige que partes del mapa dibujar: si no, seguia eligiendo las que se veian al frenar
    ((void(__cdecl*)(u8*))(0x4050C9+g_delta))(G+0x74); }
u32 a_camara; extern "C" void __cdecl hk_camara(){      // cada vez que el juego arma la camara
    if(!g_li.si){ ((void(__cdecl*)())a_camara)(); return; }
    u8* G=*(u8**)a_pG; marcasLibre(G); ponCamara(G); u8& c=*(u8*)(0xC6CA78+g_delta); u8 v=c; c&=~1; ((void(__cdecl*)())a_camara)(); c=(u8)((c&~1)|(v&1)); }      // la camara de la partida no se entera del mouse
#include "lista.h"
// entrar con el control: el stick derecho apretado un rato, sin inclinarlo. El juego no usa ese boton. Junto con el izquierdo es cambiar de reto
static bool palancaFoto(){
    static u32 desde=0,falta=0; static bool ya=false; u32 st[8]={0},t=GetTickCountReal(); if(!g_padF||t-falta<=2000) return false; if(g_padF(0,st)){ falta=t; desde=0; ya=false; return false; }
    int x=(short)st[3],y=(short)(st[3]>>16); bool a=(st[1]&0xC0)==0x80&&x>-16000&&x<16000&&y>-16000&&y<16000; if(!(st[1]&0x80)) ya=false; if(!a){ desde=0; return false; } if(ya) return false; if(!desde){ desde=t|1; return false; } if(t-desde<600) return false; ya=true; desde=0; return true; }
u32 a_finCuadro; extern "C" void __cdecl hk_teclas(){      // al final de cada cuadro, despues de la barra de vida y justo antes de mirar si se pidio la pausa
    Mide _m; u8* G=*(u8**)a_pG; if(!g_li.si&&(*(u32*)(G+0x54)&0x40000000)&&G[0x20]==3) curaListas(); bool f=alFrente(); static u32 antes=0; u32 ahora=0; const int T[]={(int)g_aj.tFoto,'1','2','3','4','H',0x1B,0x61,0x62,0x63,0x64,'5',0x65}; if(f) for(int i=0;i<13;i++) if(tecla(T[i])) ahora|=1u<<i;
    if(f&&g_li.si&&g_padF){ u32 st[8]={0}; static u32 falta=0,t=0; t=GetTickCountReal(); if(t-falta>2000){ if(g_padF(0,st)) falta=t; else{ if(st[1]&0x2000) ahora|=64; if(st[1]&0x4000) ahora|=2; if(st[1]&0x8000) ahora|=4; if(st[1]&0x1000) ahora|=8; if(st[1]&0x80) ahora|=32; if(st[1]&4) ahora|=16; if(st[1]&8) ahora|=0x800; if(st[1]&0x40) ahora|=0x2000; if(st[1]&2) ahora|=0x4000; } } }
    bool palanca=f&&!g_li.si&&(*(u32*)(G+0x54)&0x40000000)&&G[0x20]==3&&palancaFoto(); if(palanca) ahora|=1;
    u32 pul=ahora&~antes; antes=palanca?ahora|32:ahora;
    if(!g_li.si){ if((pul&1)&&(*(u32*)(G+0x54)&0x40000000)&&G[0x20]==3){ if(sePuedeLibre(G)){ entrarLibre(G); sonido(4); cartelLibre(); return; } sonido(5); } ((void(__cdecl*)())a_finCuadro)(); return; }
    *(u32*)(0xC5F690+g_delta)&=~0x2000u;               // Escape vuelve al juego, no abre la pausa
    if((pul&(1|64))||G[0x20]!=3||!(*(u32*)(G+0x54)&0x40000000)){ salirLibre(); return; }
    u32 t=GetTickCountReal(); for(int i=0;i<5;i++) if(pul&(i==4?0x1800u:2u<<i|0x80u<<i)){ g_li.oculto^=1<<i; if(!g_li.ayuda) g_li.visto=0; g_li.ayuda=true; g_li.ayudaT=t; }
    if(pul&0x2000){ g_li.vel=(u8)((g_li.vel+1)%3); if(!g_li.ayuda) g_li.visto=0; g_li.ayuda=true; g_li.ayudaT=t; }
    if(pul&0x4000){ ejeY(true); if(!g_li.ayuda) g_li.visto=0; g_li.ayuda=true; g_li.ayudaT=t; }
    if(pul&32){ g_li.ayuda=!g_li.ayuda; g_li.ayudaT=t; } if(g_li.ayuda&&t-g_li.ayudaT>6000) g_li.ayuda=false;
    moverLibre(G,f); marcasLibre(G); cartelLibre(); }
