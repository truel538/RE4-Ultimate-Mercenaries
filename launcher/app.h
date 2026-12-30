#define VERSION "1.0"   // la misma que en launcher.rc
// pantallas del launcher
struct Item{ char dir[64]; char nom[80]; bool si; int tam,tamG,armas,base; const u32* foto; u32 marca; };
#include "tecla.h"
struct Aj{ int modo; u32 color; int vel; bool onda; int sat; bool sumados,mapas; int medallon,aLaVez; bool steam,merc; int tam[5]; int tecla; };      // tam: tiempo, racha, armas, retos, vida
static const Aj ORIG={0,0xFFFFFF,40,true,100,true,true,15,0,false,true,{100,100,100,100,100},0x78};
static struct App{ Aj a; Item map[60],per[100],suyo[4]; int nm,np; int hoja; bool sucio; char juego[520],aviso[220]; int avisoT,ver; u32 avisoMs; bool abierto,ocupado,hayJuego,abriendo; float des,alto; } A;
// lo que hace cada sistema
static u32 pl_ms(); static void pl_guardar(); static void pl_jugar(); static void pl_creador(const char*); static void pl_tamano(Item*); static void pl_buscarJuego(); static void pl_carpeta(); static void pl_registro(); static void pl_quitar(); static void pl_cerrar(); static void pl_minimizar(); static void pl_idioma();
static int g_idi=0;                                       // 0 el del juego, 1 español, 2 ingles
static void avisar(const char* s,int t){ copia(A.aviso,s,220); A.avisoT=t; A.avisoMs=pl_ms(); }
static u32* g_fon=0; static int g_fw=0,g_fh=0;
static void fondo(){
    if(g_fw!=C.W||g_fh!=C.H){ g_fw=C.W; g_fh=C.H;
        for(int j=0;j<C.H;j++) for(int i=0;i<C.W;i++){
            float u=(float)i/C.W,v=(float)j/C.H,fx=u*(FONDO_W-2),fy=cl((v*C.H/C.W)*(FONDO_W-2)*.98f,0,FONDO_H-2); int x=(int)fx,y=(int)fy; float a=fx-x,b=fy-y; const u8* p=Fondo+y*FONDO_W+x; float l=((p[0]*(1-a)+p[1]*a)*(1-b)+(p[FONDO_W]*(1-a)+p[FONDO_W+1]*a)*b)/255;
            float d=raiz((u-.5f)*(u-.5f)*1.5f+(v-.36f)*(v-.36f)*.9f),k=cl(1.12f-d*1.35f,0,1); l=l*l*.75f+l*.25f; float r=12+k*(26+150*l),g=5+k*(3+22*l),z=7+k*(5+28*l); float o=v>.21f?1-.42f*cl((v-.21f)*6,0,1):1; int n=(int)((((u32)(i*73856093)^(u32)(j*19349663))*2654435761u)>>30); g_fon[j*C.W+i]=0xFF000000|rgb((int)(r*o)+n,(int)(g*o)+n/2,(int)(z*o)+n/2); } }
    memcpy(C.p,g_fon,(u64)C.W*C.H*4); }
static void cifras(const char* s,float xd,float y,float t,u32 ms,bool sumados){      // como en el juego: blanco por el color, con borde negro
    int n=(int)largo(s); u32 k=(u32)((u64)(ms%100000)*A.a.vel/100*1536/1000); float x=xd;
    for(int q=0;q<n;q++){ char b[2]={s[n-1-q],0}; bool col=A.a.modo&&(!sumados||A.a.sumados); u32 c=!col?0xFFFFFF:A.a.modo==1?A.a.color:arcoiris(k+(A.a.onda?q*150:0),A.a.sat); float w=ancho(CIF,t,b,1.18f); x-=w; const u16* g=signo(L_[CIF],(u8)b[0]); if(!g) continue; float r=t*.075f;
        for(int i=0;i<12;i++){ static const float D[12][2]={{1,0},{.87f,.5f},{.5f,.87f},{0,1},{-.5f,.87f},{-.87f,.5f},{-1,0},{-.87f,-.5f},{-.5f,-.87f},{0,-1},{.5f,-.87f},{.87f,-.5f}}; glifo(L_[CIF],g,x+D[i][0]*r,y+D[i][1]*r,t,1.18f,0,1); } glifo(L_[CIF],g,x,y,t,1.18f,c,1); x-=t*.05f; } }
static int g_ids[16];
static float hojaPuntaje(float y,u32 ms){
    float x=20; seccion(x,y+8,"VISTA PREVIA"); y+=24; caja(x+12,y,836,96,8,0x000000,.55f); caja(x+12,y,836,96,8,0xFFFFFF,.14f,1); 
    cifras("174410",x+400,y+64,40,ms,false); cifras("+2000",x+690,y+61,27,ms,true); texto(REG,12.5f,x+28,y+22,"Contador",TENUE); texto(REG,12.5f,x+520,y+22,"Puntos que se suman",TENUE); y+=130;
    seccion(x,y+8,"CONTADOR DE PUNTOS"); y+=26; static const char* const O[]={"Original","Un color","Arcoíris"}; ayuda(x,y,850,40,"Color del contador","Original: blanco, como viene el juego. Un color: el que elijas. Arcoíris: va cambiando solo.","original: blanco");
    fila(x+12,y+23,"Color del contador",0); opciones(&A.a.modo,x+500,y,348,O,3); y+=58;
    if(A.a.modo==1){
        ayuda(x,y,850,210,"Tu color","Arrastra en el cuadro para la fuerza y el brillo, y en la barra para el tono. También puedes escribir el código.","original: #FFFFFF");
        selector(&A.a.color,x+13,y,200); float px=x+300; fila(px,y+14,"Código del color",0); campoHex(&A.a.color,px,y+26,130,ms); caja(px+142,y+26,60,36,6,A.a.color); caja(px+142,y+26,60,36,6,0xFFFFFF,.3f,1);
        fila(px,y+92,"Colores rápidos",0); static const u32 R[12]={0xFFFFFF,0xFFD23C,0xFF8C1A,0xFF3030,0xFF4FA3,0xB050FF,0x4F6BFF,0x2FA8FF,0x20E0D0,0x35E05A,0xB8F000,0xC8A070};
        for(int i=0;i<12;i++){ float cx=px+16+i*42,cy=y+122; bool so=zona(R+i,cx-15,cy-15,30,30); if(clic(R+i,cx-15,cy-15,30,30)){ A.a.color=R[i]; g_cambio=true; } punto(cx,cy,so?14:12.5f,R[i]); if(A.a.color==R[i]) punto(cx,cy,17,0xFFFFFF,.9f,1.6f); }
        texto(REG,13,px,y+168,"Los colores muy oscuros se leen poco: el borde de las cifras es negro.",GRIS); y+=226;
    } else if(A.a.modo==2){
        ayuda(x,y-8,850,44,"Velocidad","Qué tan rápido cambian los colores. 5 es muy lento, 300 es muy rápido.","original: 40"); fila(x+12,y+14,"Velocidad",0); deslizador(&A.a.vel,5,300,x+430,y+10,250,0); y+=48;
        ayuda(x,y-8,850,44,"Intensidad","Con 100 los colores son puros. Más bajo, más pastel.","original: 100"); fila(x+12,y+14,"Intensidad",0); deslizador(&A.a.sat,20,100,x+430,y+10,250,"%"); y+=48;
        ayuda(x,y-6,850,50,"Un color distinto en cada cifra","Activado, el arcoíris corre a lo largo del número. Desactivado, todo el número cambia junto.","original: sí"); fila(x+12,y+10,"Un color distinto en cada cifra","El arcoíris corre a lo largo del número"); llave(&A.a.onda,x+804,y+2); y+=58; }
    if(A.a.modo){ ayuda(x,y-6,850,50,"También los puntos que se suman","Pinta igual los puntos que aparecen al costado cada vez que matas a alguien.","original: sí"); fila(x+12,y+10,"También los puntos que se suman","Los que aparecen al costado con cada baja"); llave(&A.a.sumados,x+804,y+2); y+=58; }
    else { texto(REG,13.5f,x+12,y+6,"Elige “Un color” o “Arcoíris” para personalizarlo.",GRIS); y+=30; }
    return y; }
static void icoMapa(float x,float y,u32 c,float a);
// un mapa por renglon: foto, nombre y cuantos enemigos a la vez. Los del juego no se editan ni se apagan
static float filaMapa(float y,Item& t,bool suyo,bool act){
    float X=32,h=66; bool on=suyo||(t.si&&act); caja(X,y,836,h,8,0x160B0D,.78f); caja(X,y,836,h,8,0xFFFFFF,.1f,1); caja(X+8,y+6,96,54,5,0x3A2C2E,.8f); if(t.foto) pegaFoto(t.foto,X+8,y+6,96,54,5,on?1:.4f); else icoMapa(X+47,y+23,TENUE,1);
    corto(MED,16.5f,X+118,y+29,192,t.nom,on?0xF4ECEC:TENUE); texto(REG,13,X+118,y+49,suyo?"Mapa del juego":"Mapa agregado",GRIS);
    texto(REG,13,X+308,y+30,"Enemigos",GRIS); texto(REG,13,X+308,y+46,"a la vez",GRIS); deslizador(&t.tam,0,20,X+384,y+33,112,0,suyo?"Los del juego":"Los del mapa");
    ayuda(X+314,y,330,h,"Enemigos a la vez",suyo?"Cuántos pueden venir juntos como máximo. Si eliges un número, no se acaban. En 0 queda como el juego original.":"Cuántos pueden venir juntos como máximo. En 0 usa el número que tiene el mapa en el creador.",suyo?"original: los del juego":"original: los del mapa");
    if(!suyo){ if(boton(&t.dir,X+662,y+15,96,36,"Editar",0,!A.abriendo)){ char m[80]="mapa:"; pega(m,t.dir,80); pl_creador(m); } llave(&t.si,X+778,y+21,act); ayuda(X+770,y+12,60,42,t.si?"En el menú":"Apagado","Desactívalo si no lo quieres ver en el menú. No se borra.","original: sí"); }
    return y+h+8; }
static float hojaMapas(float y){
    float x=20; if(boton(&g_ids[5],x+12,y-4,170,42,"Crear mapa",1,!A.abriendo)) pl_creador("mapa:*"); if(boton(&g_ids[6],x+194,y-4,170,42,"Abrir el creador",0,!A.abriendo)) pl_creador("mapa:"); ayuda(x+12,y-4,170,42,"Crear mapa","Eliges una zona de la historia y pones relojes, cofres, objetos y enemigos sobre el plano.",0); ayuda(x+194,y-4,170,42,"Abrir el creador","La lista completa: cambiar el orden del menú, duplicar, eliminar, y exportar o importar mapas.",0); y+=62;
    seccion(x,y+8,"MAPAS DEL JUEGO"); texto(REG,13,x+848,y+8,"Los enemigos cambian mientras juegas. Con muchos, puede ir más lento",GRIS,2); y+=24; for(int i=0;i<4;i++) y=filaMapa(y,A.suyo[i],true,true); y+=14;
    seccion(x,y+8,"MAPAS AGREGADOS"); y+=30; ayuda(x,y-6,850,46,"Mapas agregados","Apagado, el menú queda solo con los cuatro originales. No se borra nada ni se pierden los récords.","original: sí"); fila(x+12,y+10,"Mapas agregados","Los cambios de esta lista se ven al abrir el juego de nuevo"); llave(&A.a.mapas,x+804,y+2); y+=58;
    ayuda(x,y-8,850,50,"Segundos por medallón azul","Tiempo que suma cada medallón que rompes en estos mapas. En 0 no suman nada.","original: 15"); fila(x+12,y+10,"Segundos por medallón azul",0); deslizador(&A.a.medallon,0,60,x+430,y+6,250,"seg"); y+=50;
    if(!A.nm){ texto(REG,14,x+12,y+20,"Todavía no hay mapas. Pulsa “Crear mapa” para hacer el primero.",GRIS); y+=40; } for(int i=0;i<A.nm;i++) y=filaMapa(y,A.map[i],false,A.a.mapas); return y+6; }
static void icoPersona(float x,float y,u32 c,float a);
static float hojaPersonajes(float y){
    static const char* const BA[]={"Leon","Ada","HUNK","Krauser","Wesker"};
    float x=20; if(boton(&g_ids[0],x+12,y-4,200,42,"Crear personaje",1,!A.abriendo)) pl_creador("*"); if(boton(&g_ids[4],x+224,y-4,170,42,"Abrir el creador",0,!A.abriendo)) pl_creador(""); ayuda(x+12,y-4,200,42,"Crear personaje","Abre el creador: nombre, modelo, retrato, armas, sonidos y música.",0); ayuda(x+224,y-4,170,42,"Abrir el creador","La lista completa: duplicar, eliminar, y exportar o importar personajes.",0);
    texto(REG,13,x+848,y+22,"Los cambios se ven al volver a abrir el juego.",GRIS,2); y+=58;
    if(!A.np){ texto(REG,15,x+12,y+20,"Todavía no hay personajes creados. Se puede jugar igual con los cinco originales.",GRIS); return y+60; }
    for(int i=0;i<A.np;i++){ Item& t=A.per[i]; float X=32,h=80; bool on=t.si&&t.armas; caja(X,y,836,h,8,0x160B0D,.78f); caja(X,y,836,h,8,0xFFFFFF,.1f,1); caja(X+8,y+6,56,68,5,0x3A2C2E,.8f);
        if(t.foto) pegaFoto(t.foto,X+8,y+6,56,68,5,on?1:.4f); else icoPersona(X+27,y+30,TENUE,1);
        corto(MED,17,X+78,y+(t.armas?35:33),214,t.nom,on?0xF4ECEC:TENUE); char b[60]; copia(b,g_en?BA[t.base]:"Estilo de ",60); pega(b,g_en?" style":BA[t.base],60); if(t.armas) texto(REG,13,X+78,y+56,b,GRIS); else texto(REG,13,X+78,y+54,"Le falta el maletín: no aparece",0xFFB070);
        if(boton(&t.dir,X+642,y+21,104,38,"Editar",0,!A.abriendo)) pl_creador(t.dir); ayuda(X+642,y+21,104,38,"Editar","Abre el creador en este personaje.",0);
        llave(&t.si,X+778,y+28); ayuda(X+770,y+18,60,44,t.si?"En el menú":"Apagado","Desactívalo si no lo quieres ver en el menú. No se borra.","original: sí");
        y+=h+8; }
    return y+6; }
// ---------- tamano de lo que se ve en pantalla ----------
// La muestra es la pantalla del juego en chico: 640 x 360, con cada cosa donde la pone el juego. Se reduce igual que en el mod (tamano.h)
#define PVW 876
#define PVH 492
static const u32* g_prev=0;                                 // la arma fotos.h con las imagenes del juego instalado. Mientras no este, va el dibujo del fondo
static void pegaPrevia(float x,float y,float w,float h){
    int X=(int)(x*C.S+.5f),Y=(int)(y*C.S+.5f),n=(int)(w*C.S+.5f),m=(int)(h*C.S+.5f); if(n<2||m<2) return; static u32* g=0; static int gn=0,gm=0; static const u32* gp=0; if(!g||gn!=n||gm!=m||gp!=g_prev){ if(g) pl_suelta(g); g=(u32*)pl_pide((u64)n*m*4); gn=n; gm=m; gp=g_prev; if(!g) return; const int W=gp?PVW:FONDO_W,H=gp?PVH:FONDO_W*9/16;
    for(int j=0;j<m;j++){ float v=cl((j+.5f)*H/m-.5f,0,H-1.001f); int b=(int)v; float t=v-b; for(int i=0;i<n;i++){ float u=cl((i+.5f)*W/n-.5f,0,W-1.001f); int a=(int)u; float s=u-a; int o[3]; for(int c=0;c<3;c++){ auto q=[&](int xx,int yy){ return gp?(float)(gp[yy*W+xx]>>(16-8*c)&255):Fondo[(yy+70)*FONDO_W+xx]*(c?.30f:.42f); }; o[c]=(int)((q(a,b)*(1-s)+q(a+1,b)*s)*(1-t)+(q(a,b+1)*(1-s)+q(a+1,b+1)*s)*t+.5f); } g[j*n+i]=0xFF000000|rgb(o[0],o[1],o[2]); } } }
    for(int j=0;j<m;j++){ int q=Y+j; if(q<C.y0||q>=C.y1) continue; for(int i=(int)mx(0,C.x0-X);i<n&&X+i<C.x1;i++) C.p[q*C.W+X+i]=g[j*n+i]; } }
static float g_mx,g_my,g_mk;
static void enMuestra(const float* a,float X,float Y,float* x,float* y){ *x=g_mx+(X*a[0]+a[1]+320)*g_mk; *y=g_my+(180-(Y*a[0]+a[2]))*g_mk; }
static void hacia(int p,float ax,float ay,float* a){ a[0]=p/100.f; a[1]=ax*(1-a[0]); a[2]=ay*(1-a[0]); }
static void muestraTexto(const float* a,int f,float t,float X,float Y,const char* s,u32 c,int al=0){ float x,y; enMuestra(a,X,Y,&x,&y); t*=a[0]*g_mk; if(t<2) t=2; texto(f,t,x+.8f,y+.8f,s,0,al,.8f); texto(f,t,x,y,s,c,al); }
static void muestraCaja(const float* a,float X,float Y,float w,float h,u32 c,float al,float borde=0){ float x,y; enMuestra(a,X,Y,&x,&y); caja(x,y,w*a[0]*g_mk,h*a[0]*g_mk,1,c,al,borde); }
static void muestra(float x,float y,float w){
    const int* t=A.a.tam; g_mx=x; g_my=y; g_mk=w/640; float h=w*9/16; pegaPrevia(x,y,w,h);
    float a[3]; hacia(t[0],-320,180,a); muestraTexto(a,MED,36,-270,141,"03:48",0xFFFFFF); muestraTexto(a,CIF,25,-222,102,"174410",0xFFFFFF); muestraCaja(a,-320,133,250,1.5f,0xFFFFFF,.5f);
    hacia(t[1],320,180,a); muestraTexto(a,CIF,46,212,142,"12",0xFFFFFF,2); muestraTexto(a,MED,22,220,148,"RACHA",0xFFB046);
    hacia(t[2],0,180,a); muestraTexto(a,MED,15,0,160,"Escopeta  3 / 5",0xFFFFFF,1); muestraCaja(a,-88,156,176,6,0,.7f); muestraCaja(a,-88,156,74,6,0xFFB046,1); muestraTexto(a,MED,10,0,137,"Arma 11 de 25",0xFFB046,1);
    float st=t[0]/100.f; a[0]=t[3]/100.f; a[1]=-320+37*st+283*a[0]; a[2]=180-82*st-98*a[0]; muestraTexto(a,MED,11,-281,83,"RETO 4 / 20",0xFFB046); muestraTexto(a,MED,13,-281,68,"Mata 8 enemigos",0xFFFFFF); muestraCaja(a,-281,58,150,5,0,.7f); muestraCaja(a,-281,58,80,5,0xFFB046,1);
    hacia(t[4],320,-180,a); float cx,cy; enMuestra(a,235,-110,&cx,&cy); punto(cx,cy,40*a[0]*g_mk,0x101010,.75f); punto(cx,cy,36*a[0]*g_mk,0x6AD04A,1,5*a[0]*g_mk); muestraTexto(a,CIF,30,235,-120,"10",0xFFFFFF,1); muestraTexto(a,MED,15,235,-164,"Leon",0xFFFFFF,1);
    caja(x,y,w,h,4,0xFFFFFF,.25f,1); }
static float hojaPantalla(float y){
    float x=20; int* t=A.a.tam; seccion(x,y+8,"TAMAÑO EN PANTALLA"); y+=30; muestra(x+410,y+4,438); texto(REG,13,x+410,y+272,"Con el juego abierto lo ves cambiar mientras mueves la barra.",GRIS); texto(REG,13,x+410,y+292,"Vale para todos los modos de Los Mercenarios.",GRIS);
    static int todo=100; bool ig=true; for(int i=1;i<5;i++) if(t[i]!=t[0]) ig=false; if(ig&&!(g_act==&todo&&E.abajo)) todo=t[0];
    static const char* const N[6][2]={{"Todo junto","Mueve los cinco a la vez. Después puedes retocar cada uno por separado."},{"Tiempo y puntos","El reloj, el contador de puntos y los segundos que se suman. Se reduce hacia la esquina superior izquierda."},{"Racha","Las muertes seguidas y lo que aparece debajo. Se reduce hacia la esquina superior derecha."},{"Progreso de la Carrera","El arma, las muertes y la barra de la Carrera armamentística. Se reduce hacia el borde superior."},{"Retos y Debes morir","El cartel del Modo Desafío y el de Debes morir. Queda siempre debajo del contador de puntos."},{"Vida, balas y nombre","El medidor de vida, las balas y el nombre del personaje. Se reduce hacia la esquina inferior derecha."}};
    for(int i=0;i<6;i++){ ayuda(x,y,400,62,N[i][0],N[i][1],"original: 100 %"); texto(i?REG:MED,15,x+12,y+14,N[i][0],0xF4ECEC); bool m=deslizador(i?t+i-1:&todo,25,100,x+20,y+38,230,"%"); if(m&&!i) for(int k=0;k<5;k++) t[k]=todo; y+=i?66:72; if(!i) caja(x+12,y-6,376,1,0,0xFFFFFF,.12f); }
    static u32 ult=0; if(E.abajo&&g_cambio&&pl_ms()-ult>150){ ult=pl_ms(); pl_guardar(); g_cambio=false; A.sucio=true; } return y; }
static float hojaJuego(float y){
    float x=20; seccion(x,y+8,"IDIOMA"); y+=26; static const char* const ID[]={"Automático","Español","English"}; ayuda(x,y,850,40,"Idioma","Cambia el launcher y los creadores. Automático usa el idioma del juego en Steam. En la partida se usa el idioma del juego.","original: automático");
    fila(x+12,y+23,"Idioma del launcher y los creadores",0); int era=g_idi; opciones(&g_idi,x+500,y,348,ID,3); if(era!=g_idi) pl_idioma(); y+=62; seccion(x,y+8,"RESIDENT EVIL 4"); y+=28; ayuda(x,y,850,60,"Carpeta del juego","Donde está instalado Resident Evil 4 (2005) de Steam. Tiene que tener dentro la carpeta Bin32.",0);
    texto(REG,15,x+12,y+14,"Carpeta del juego",0xF4ECEC); if(A.hayJuego) texto(REG,13,x+20+ancho(REG,15,"Carpeta del juego"),y+14,A.ver==106?"versión 1.0.6":A.ver==110?"versión 1.1.0: hace falta la 1.0.6":"versión sin reconocer: hace falta la 1.0.6",A.ver==106?GRIS:0xFFD08A); corto(REG,13,x+12,y+34,600,A.hayJuego?A.juego:"No se encontró. Búscalo con el botón.",A.hayJuego?GRIS:0xFF9A9A); if(boton(&g_ids[1],x+640,y,100,38,"Abrir",0,A.hayJuego)) pl_carpeta(); if(boton(&g_ids[2],x+748,y,100,38,"Cambiar")) pl_buscarJuego(); y+=74;
    seccion(x,y+8,"MOD"); y+=30; ayuda(x,y-6,850,50,"Usar el mod también desde Steam","Apagado, el mod solo se usa al pulsar Jugar en este launcher, y desde Steam se abre el juego original. Encendido, se usa siempre.","original: no"); fila(x+12,y+10,"Usar el mod también desde Steam","Apagado, desde Steam se abre el juego original"); llave(&A.a.steam,x+804,y+2); y+=58;
    ayuda(x,y-6,850,50,"Menú con los modos nuevos","El menú del juego muestra Los Mercenarios, los modos nuevos y Salir. Para la historia, abre el juego desde Steam o desactívalo.","original: sí"); fila(x+12,y+10,"Menú con los modos nuevos","Para jugar la historia, abre el juego desde Steam"); llave(&A.a.merc,x+804,y+2); y+=56;
    ayuda(x,y-6,850,50,"Modo foto","Detiene la partida para mover la cámara y sacar fotos. Con un control, se entra manteniendo apretado el stick derecho.","original: F9"); fila(x+12,y+10,"Modo foto","Esta tecla entra y sale durante la partida. Pulsa el botón para cambiarla");
    { static int id; bool pide=g_foco==&id; if(boton(&id,x+688,y,160,38,pide?"Pulsa una tecla…":teclaNombre(A.a.tecla,g_en),pide)){ g_foco=pide?0:&id; g_capta=&id; } else if(pide&&E.vk){ g_foco=0; if(E.vk==0x1B); else if(teclaVale(E.vk)){ A.aviso[0]=0; if(A.a.tecla!=E.vk){ A.a.tecla=E.vk; g_cambio=true; } } else{ g_foco=&id; avisar(E.vk==0x7B?"F12 es la tecla de Steam para las capturas. Elige otra.":"Esa tecla ya se usa en el modo foto o no se puede elegir. Prueba con otra.",1); } } } y+=58;
    ayuda(x,y,850,44,"Registro","Lo que fue anotando Ultimate Mercenaries la última vez que se jugó. Está en inglés.",0); fila(x+12,y+17,"Registro de la última partida","Sirve para encontrar qué falló"); if(boton(&g_ids[3],x+748,y,100,38,"Ver",0,A.hayJuego)) pl_registro(); y+=58;
    ayuda(x,y,850,44,"Quitar el mod","Saca Ultimate Mercenaries de la carpeta del juego, que queda como el original. Los personajes, los mapas y los récords se guardan.",0); fila(x+12,y+17,"Quitar el mod","Para desinstalarlo"); if(boton(&g_ids[6],x+748,y,100,38,"Quitar",0,A.hayJuego&&!A.ocupado)) pl_quitar(); return y+50; }
static void icoPersona(float x,float y,u32 c,float a){ punto(x+9,y+5,4.2f,c,a); caja(x+1.5f,y+11,15,8,5,c,a); }
static void icoMapa(float x,float y,u32 c,float a){ caja(x,y+2,18,15,2.5f,c,a,1.6f); caja(x+5.4f,y+3,1.5f,13,0,c,a); caja(x+11.4f,y+3,1.5f,13,0,c,a); }
#include "icono.h"
static void pegaIcono(float x,float y,float w){            // promedia los puntos que caen en cada pixel
    int X=(int)(x*C.S+.5f),Y=(int)(y*C.S+.5f),n=(int)(w*C.S+.5f); if(n<1) return; float k=(float)ICN/n;
    for(int j=0;j<n;j++) for(int i=0;i<n;i++){ if(Y+j<C.y0||Y+j>=C.y1||X+i<C.x0||X+i>=C.x1) continue; float s[4]={0,0,0,0},m=0; float ax=i*k,bx=ax+k,ay=j*k,by=ay+k;
        for(int v=(int)ay;v<by&&v<ICN;v++) for(int u=(int)ax;u<bx&&u<ICN;u++){ float q=((u+1<bx?u+1:bx)-(u>ax?u:ax))*((v+1<by?v+1:by)-(v>ay?v:ay)); u32 c=ICONO[v*ICN+u]; float a=(c>>24)*q; m+=q; s[3]+=a; s[0]+=(c>>16&255)*a; s[1]+=(c>>8&255)*a; s[2]+=(c&255)*a; }
        if(m<=0||s[3]<=0) continue; float a=s[3]/m/255; u32 &d=C.p[(Y+j)*C.W+X+i],o=0; for(int c=0;c<3;c++){ float f=(float)(d>>(16-8*c)&255),v=s[c]/s[3]; o|=(u32)(f+(v-f)*a+.5f)<<(16-8*c); } d=0xFF000000|o; } }
static void cuadroUI(){                                    // un cuadro completo: dibuja y atiende
    const float W=900,H=800; u32 ms=pl_ms(); g_tit=g_des=g_ini=0; g_mano=false; g_cambio=false; sinRecorte(); g_sy0=0; g_sy1=1e9; fondo();
    // barra de la ventana
    caja(0,0,W,30,0,0x000000,.35f); pegaIcono(11,6,19); texto(REG,12.5f,36,19.5f,"RE4 Ultimate Mercenaries",0xD8CCCC); texto(REG,12.5f,36+ancho(REG,12.5f,"RE4 Ultimate Mercenaries")+9,19.5f,g_en?"version " VERSION:"versión " VERSION,TENUE);
    static int idc,idm; bool sc=zona(&idc,W-46,0,46,30),sm_=zona(&idm,W-92,0,46,30); if(sc) caja(W-46,0,46,30,0,ROJO); if(sm_) caja(W-92,0,46,30,0,0xFFFFFF,.1f); texto(SIG,12,W-23,19.5f,"✕",BLANCO,1); caja(W-75,14.5f,12,1.3f,0,BLANCO); if(clic(&idm,W-92,0,46,30)) pl_minimizar();
    if(clic(&idc,W-46,0,46,30)) pl_cerrar();
    texto(TIT,40,20,84,"Ultimate Mercenaries",0xFFFFFF); 
    static int ido; static u32 rs=0; if(boton(&ido,W-162,51,142,40,"Restablecer",0,true,0x21BA)){ if(!rs||ms-rs>9000){ rs=ms; avisar("Pulsa Restablecer de nuevo para volver a los ajustes de fábrica. No borra personajes, mapas ni récords.",1); }
        else{ rs=0; bool m=A.a.steam,q=A.a.merc; A.a=ORIG; A.a.steam=m; A.a.merc=q; for(int i=0;i<A.nm;i++){ A.map[i].si=true; A.map[i].tam=0; } for(int i=0;i<4;i++) A.suyo[i].tam=0; for(int i=0;i<A.np;i++) A.per[i].si=true; g_cambio=true; avisar("Todo quedó como viene de fábrica.",0); } }
    ayuda(W-162,51,142,40,"Restablecer ajustes","Colores, tamaños, enemigos y tecla del modo foto vuelven a los de fábrica, y se activan todos los mapas y personajes. No borra nada.",0);
    // pestañas
    static const char* const TB[]={"Puntaje","Pantalla","Mapas","Personajes","Juego"}; float tw=(W-24)/5;
    static const int OR_[]={3,2,0,1,4}; for(int p=0;p<5;p++){ int i=OR_[p]; float x=12+p*tw; bool so=zona(TB+i,x,108,tw,54); if(clic(TB+i,x,108,tw,54)&&A.hoja!=i){ A.hoja=i; A.des=0; g_foco=0; } bool s=A.hoja==i; if(s){ for(int k=0;k<9;k++) caja(x,108+k*6,tw,6,0,ROJO,.10f+.05f*k); caja(x,159,tw,3,0,ROJO2); } else if(so) caja(x,108,tw,54,0,0xFFFFFF,.05f);
        u32 c=s?BLANCO:0xCFC3C3; float w=ancho(MED,16.5f,TB[i])+28,ix=x+(tw-w)/2; if(i==0) texto(SIG,18,ix,142,"★",c); if(i==1){ caja(ix,128,19,13,2,c,1,1.6f); caja(ix+5.5f,143,8,1.6f,0,c); } if(i==2) icoMapa(ix,127,c,1); if(i==3) icoPersona(ix,126,c,1); if(i==4) texto(SIG,19,ix,142,"⚙",c); texto(MED,16.5f,ix+28,141,TB[i],c); }
    caja(0,162,W,1,0,0xFFFFFF,.16f);
    // contenido con desplazamiento
    const float y0=163,y1=640; float vis=y1-y0,maxd=mx(0,A.alto-vis); if(E.y>y0&&E.y<y1&&E.rueda) A.des-=E.rueda*50.f; static int idb; float bh=maxd>0?vis*vis/A.alto:0; static float ag; if(maxd>0){ float by=y0+4+(vis-8-bh)*(A.des/maxd); if(zona(&idb,W-14,by,12,bh)&&E.apreto) ag=E.y-by; if(g_act==&idb&&E.abajo) A.des=(E.y-ag-y0-4)/(vis-8-bh)*maxd; } A.des=cl(A.des,0,maxd);
    recorte(0,y0,W,vis); g_sy0=y0; g_sy1=y1; float yi=y0+26-A.des,y=yi; y=A.hoja==0?hojaPuntaje(y,ms):A.hoja==1?hojaPantalla(y):A.hoja==2?hojaMapas(y):A.hoja==3?hojaPersonajes(y):hojaJuego(y); A.alto=y-yi+30; 
    if(maxd>0) caja(W-10,y0+4+(vis-8-bh)*(A.des/maxd),6,bh,3,0xFFFFFF,g_act==&idb?.6f:.35f); sinRecorte(); g_sy0=0; g_sy1=1e9;
    // ayuda
    caja(0,y1,W,86,0,0x000000,.55f); caja(0,y1,W,1,0,0xFFFFFF,.16f); bool av=A.aviso[0]&&ms-A.avisoMs<9000; if(g_tit&&!(av&&ms-A.avisoMs<3500)){ texto(MED,15,20,y1+29,g_tit,BLANCO); texto(REG,13.5f,20,y1+53,g_des,0xDCD0D0); if(g_ini) texto(MONO,13.5f,W-20,y1+28,g_ini,TENUE,2); } else if(av) texto(REG,14.5f,20,y1+34,A.aviso,A.avisoT==2?0xFF8A8A:A.avisoT==1?0xFFD08A:0xDCD0D0); else if(A.hayJuego&&A.ver!=106){ texto(MED,14.5f,20,y1+31,A.ver==110?"El juego instalado es la versión 1.1.0":"No se reconoce la versión del juego",0xFFD08A); texto(REG,13.5f,20,y1+54,A.ver==110?"Ultimate Mercenaries funciona con la 1.0.6. Con esta, el juego abre como el original, sin personajes ni modos nuevos.":"Ultimate Mercenaries funciona con la 1.0.6. Con otra, el juego abre como el original, sin personajes ni modos nuevos.",0xDCD0D0); }
    else texto(REG,13.5f,20,y1+34,"Pasa el mouse por una opción para ver qué hace.",TENUE);
    // barra de abajo
    float b=y1+86; caja(0,b,W,H-b,0,0x000000,.72f); caja(0,b,W,1,0,0xFFFFFF,.14f); const char* es=A.ocupado?"Copiando archivos…":A.abierto?"Juego abierto":"Juego cerrado"; float ew=ancho(REG,14,es)+46; caja(20,b+18,ew,38,19,0x0C0607,.9f); caja(20,b+18,ew,38,19,0xFFFFFF,.2f,1); punto(38,b+37,4.5f,A.ocupado?0xFFC24A:A.abierto?0x4AD66A:0x8A7E80); texto(REG,14,50,b+42,es,0xE6DCDC);
    texto(REG,13,20+ew+18,b+42,"Los cambios se guardan solos",TENUE); static int idj; if(g_cambio) A.sucio=true;
    if(boton(&idj,W-222,b+16,202,42,A.abierto?"Ya está abierto":"Jugar",1,!A.abierto&&!A.ocupado,A.abierto?0:0x25B6)) pl_jugar();
    if(A.sucio&&!E.abajo) pl_guardar();
    if(E.solto) g_act=0; if(E.apreto&&!g_act) g_foco=0; caja(0,0,W,H,0,0xFFFFFF,.12f,1); }
