// ---------- las manos y el arma ----------
// El juego tiene dos clases de movimientos: unos traen el lugar de cada mano (levantar y bajar el arma, caminar) y otros solo los angulos de hombro, codo y
// muneca, hechos para el cuerpo de Leon (sostener la punteria, disparar, recargar). Un modelo del creador tiene los brazos del mismo largo pero otro ancho de
// hombros y otra espalda: con los segundos las manos quedan corridas entre si, y al pasar de una clase a la otra el arma pega un salto de hasta 14 cm.
// Despues de armar la pose se calcula donde quedaria cada mano en el cuerpo de Leon y se dobla ese brazo hasta ahi, asi las dos clases coinciden y la
// izquierda cae en el arma. Ese lugar es para hombros a la altura de los de Leon: en un cuerpo mas bajo (Kratos, 10 cm) el arma quedaba a la altura de la cara.
// Mientras apunta, las dos manos bajan o suben juntas lo que bajan o suben los hombros, en las dos clases de movimientos por igual. La mano no gira: la punteria queda igual. Los cuerpos con las medidas de Leon salen igual que siempre
static const float HOMBRO_L[2][3]={{45,105,-21},{127,43,0}},ESPALDA_L[3]={0,210,-13};   // de la espalda a la clavicula y de ahi al hombro, brazo izquierdo de Leon. El derecho es el espejo
static const u32* imagenes(u32 paq); static bool esOriginal(){ const u32* p=imagenes(0x07000000); return p&&p[0]==0x07000000&&p[1]<400; }      // el HD Project trae 509 imagenes ahi
struct Agarre{ u8* m; bool puesto; u32 t; float k; float antes[8][12],mio[8][12]; };
static Agarre g_agarre[2]; static int brazoN(int i){ return i<4?7+i:9+i; }      // 7 a 10 el derecho, 13 a 16 el izquierdo
static u8* huesoN(u8* m,int i){ return ((u8*(__thiscall*)(u8*,int))(0x402BEE+g_delta))(m,i); }
static float* hMun(u8* h){ return (float*)(h+0xC); } static float* hLoc(u8* h){ return (float*)(h+0x3C); }
static float raizA(float a){ float r; __asm { fld a
 fsqrt
 fstp r } return r; }
static bool mismos(const void* a,const void* b,u32 n){ const u32 *x=(const u32*)a,*y=(const u32*)b; for(u32 i=0;i<n/4;i++) if(x[i]!=y[i]) return false; return true; }
static float largo3(const float* v){ return raizA(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]); }
static void porM(const float* a,const float* b,float* o){ float r[12]; for(int i=0;i<3;i++) for(int j=0;j<4;j++) r[4*i+j]=a[4*i]*b[j]+a[4*i+1]*b[4+j]+a[4*i+2]*b[8+j]+(j==3?a[4*i+3]:0); memcpy(o,r,48); }
static void suma3(float* p,const float* m,float x,float y,float z){ for(int i=0;i<3;i++) p[i]+=m[4*i]*x+m[4*i+1]*y+m[4*i+2]*z; }
// giro de "s" y "c" (seno y coseno) alrededor de "e" que pasa por "p"
static void giroEn(const float* e,float s,float c,const float* p,float* o){
    float x=e[0],y=e[1],z=e[2],t=1-c; float r[9]={c+x*x*t,x*y*t-z*s,x*z*t+y*s, y*x*t+z*s,c+y*y*t,y*z*t-x*s, z*x*t-y*s,z*y*t+x*s,c+z*z*t};
    for(int i=0;i<3;i++){ o[4*i]=r[3*i]; o[4*i+1]=r[3*i+1]; o[4*i+2]=r[3*i+2]; o[4*i+3]=p[i]-(r[3*i]*p[0]+r[3*i+1]*p[1]+r[3*i+2]*p[2]); } }
static void cruz3(const float* a,const float* b,float* o){ o[0]=a[1]*b[2]-a[2]*b[1]; o[1]=a[2]*b[0]-a[0]*b[2]; o[2]=a[0]*b[1]-a[1]*b[0]; }
static float punto3(const float* a,const float* b){ return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }
static void posDe(u8* h,float* p){ const float* m=hMun(h); p[0]=m[3]; p[1]=m[7]; p[2]=m[11]; }
static Agarre* agarreDe(u8* m){ if(!m||!playing()) return 0; if(m==*(u8**)(0xC537D4+g_delta)) return &g_agarre[0]; if(m==*(u8**)(0xC781EC+g_delta)) return &g_agarre[1]; return 0; }
// antes de armar la pose: si el juego no volvio a calcular el brazo, sigue puesto el corregido. Se devuelve el suyo, asi no se corrige dos veces
static void agarreAntes(u8* m){
    Agarre* a=agarreDe(m); if(!a||!a->puesto) return; bool igual=a->m==m&&*(u8**)(m+0xF4); a->puesto=false; if(!igual) return;
    u8* h[8]; for(int i=0;i<8;i++){ h[i]=huesoN(m,brazoN(i)); if(!h[i]) return; } for(int i=0;i<8;i++) if(mismos(hLoc(h[i]),a->mio[i],48)) memcpy(hLoc(h[i]),a->antes[i],48); }
static bool resuelto(u8* h){ u32 f=*(u32*)(h+0x1C0); return (f&4)&&!(f&0x80); }
// lleva la mano "o+3" (o: hombro) hasta T doblando ese brazo. Devuelve cuanto la movio
static float dobla(u8* m,u8** h,int o,const float* T){
    float W[3],S[3],E[3]; posDe(h[o+3],W); posDe(h[o],S); posDe(h[o+1],E); float c[3]; for(int k=0;k<3;k++) c[k]=T[k]-W[k];
    float falta=largo3(c); if(!(falta>.5f&&falta<400)) return 0;
    float se[3],ew[3],st[3],e[3]; for(int k=0;k<3;k++){ se[k]=E[k]-S[k]; ew[k]=W[k]-E[k]; st[k]=T[k]-S[k]; } float A=largo3(se),B=largo3(ew),C=largo3(st); if(!(A>50&&B>50&&C>1)) return 0;
    float mx=(A+B)*.999f,mn=(A>B?A-B:B-A)+5; float cc=C>mx?mx:C<mn?mn:C;
    // el codo: se abre o se cierra en el plano que ya tiene
    cruz3(se,ew,e); float l=largo3(e); if(!(l>A*B*.002f)) return 0; float s0=l/(A*B),c0=punto3(se,ew)/(A*B),c1=(cc*cc-A*A-B*B)/(2*A*B); if(c1>1) c1=1; if(c1<-1) c1=-1; float s1=raizA(1-c1*c1); for(int k=0;k<3;k++) e[k]/=l;
    float RB[12],RA[12],RAB[12]; giroEn(e,s1*c0-c1*s0,c1*c0+s1*s0,E,RB); float w2[3]; for(int k=0;k<3;k++) w2[k]=RB[4*k]*W[0]+RB[4*k+1]*W[1]+RB[4*k+2]*W[2]+RB[4*k+3]-S[k];
    // el hombro: el giro mas corto que lleva la muneca a su lugar
    float n2=largo3(w2); cruz3(w2,st,e); l=largo3(e); if(l>n2*C*1e-5f){ for(int k=0;k<3;k++) e[k]/=l; giroEn(e,l/(n2*C),punto3(w2,st)/(n2*C),S,RA); } else { static const float U[12]={1,0,0,0,0,1,0,0,0,0,1,0}; memcpy(RA,U,48); }
    porM(RA,RB,RAB); float M2[3]; { float x[3]; for(int k=0;k<3;k++) x[k]=RAB[4*k]*W[0]+RAB[4*k+1]*W[1]+RAB[4*k+2]*W[2]+RAB[4*k+3]; for(int k=0;k<3;k++) M2[k]=x[k]-W[k]; }
    // los huesos que cuelgan de cada parte (dedos, ayudas de la ropa) van con ella. La mano no gira: solo cambia de lugar
    int n=0; for(u8* q=*(u8**)(m+0xF4);q&&n<400;q=*(u8**)(q+0xF4),n++){ int de=0; u8* p=q; for(int k=0;k<12&&p&&p!=m;k++,p=*(u8**)(p+0x6C)){ if(p==h[o+3]) de=3; else if(p==h[o+1]||p==h[o+2]) de=2; else if(p==h[o]) de=1; else continue; break; }
        if(!de) continue; float* M=hMun(q); if(de==3) for(int k=0;k<3;k++) M[4*k+3]+=M2[k]; else porM(de==1?RA:RAB,M,M); for(int k=0;k<3;k++) ((float*)(q+0x70))[k]=M[4*k+3]; }
    return falta; }
extern "C" __declspec(noinline) void agarrar(u8* m){
    Agarre* a=agarreDe(m); if(!a||!*(u8**)(m+0xF4)) return;
    u8* h[17]; for(int i=0;i<17;i++){ h[i]=huesoN(m,i); if(!h[i]) return; }
    static const u8 PA[17]={0,0,1,2,3,2,5,5,7,8,9,2,11,11,13,14,15}; for(int i=5;i<17;i++) if(i!=6&&i!=12&&*(u8**)(h[i]+0x6C)!=h[PA[i]]) return; if(*(u8**)(h[2]+0x6C)!=h[1]) return;
    bool lib=!(*(u32*)(m+0x21C)&0x1000000),rd=lib&&resuelto(h[7]),ri=lib&&resuelto(h[13]);      // el juego ya puso esa mano en su lugar
    // solo cuerpos con los brazos del largo de Leon: los del creador. Los demas del juego (Ada) tienen sus propios movimientos
    static const float LA[3]={264,154,114}; float t[17][3]; for(int i=1;i<17;i++){ const float* l=hLoc(h[i]); t[i][0]=l[3]; t[i][1]=l[7]; t[i][2]=l[11]; }
    for(int i=0;i<3;i++) for(int b=8;b<15;b+=6){ float d=largo3(t[b+i])-LA[i]; if(!(d>-3&&d<3)) return; }
    if(!(t[2][1]>60&&t[2][1]<400)) return; const float* esp=hMun(h[2]); float es=raizA(esp[0]*esp[0]+esp[4]*esp[4]+esp[8]*esp[8]); if(!(es>.2f&&es<5)) return;
    // cuanto mas arriba o abajo que los de Leon tiene los hombros. Entra y sale de a poco, asi al levantar el arma no pega un salto
    float alto[3]={0,0,0}; suma3(alto,hMun(h[1]),0,t[2][1]-ESPALDA_L[1],0); suma3(alto,esp,0,(t[5][1]+t[11][1])/2-HOMBRO_L[0][1],0);
    { bool ap=(!rd&&!ri)||(m[0xFC]==0&&m[0xFD]==6); u32 now=GetTickCountReal(),pasa=now-a->t; float q=ap?1.f:0.f; if(a->m!=m||pasa>400) a->k=q; else{ float d=(float)pasa/(esOriginal()?90.f:220.f);      // la pistola termina de subir en 0,2 s: si el ajuste sigue despues, se ve bajar
         a->k=a->k<q?(a->k+d>q?q:a->k+d):(a->k-d<q?q:a->k-d); } a->t=now; a->m=m; float k=a->k*a->k*(3-2*a->k); for(int i=0;i<3;i++) alto[i]*=k; }
    if((rd||ri)&&largo3(alto)<.5f) return;
    float p[2][3]; for(int b=0;b<2;b++){ float* q=p[b]; q[0]=q[1]=q[2]=0; int c=b?11:5; float x=b?1.f:-1.f; suma3(q,hMun(h[1]),0,ESPALDA_L[1]-t[2][1],ESPALDA_L[2]-t[2][2]); suma3(q,esp,x*HOMBRO_L[0][0],HOMBRO_L[0][1],HOMBRO_L[0][2]);
        suma3(q,hMun(h[c]),x*HOMBRO_L[1][0],HOMBRO_L[1][1],HOMBRO_L[1][2]); for(int i=c+3;i<c+6;i++) suma3(q,hMun(h[i-1]),t[i][0],t[i][1],t[i][2]); for(int k=0;k<3;k++) q[k]+=esp[4*k+3]+alto[k]; }
    // con los brazos muy abiertos, los suyos
    float r[3]; for(int k=0;k<3;k++) r[k]=p[1][k]-p[0][k]; float d=largo3(r)/es; if(!(d<1200)&&!rd&&!ri) return; float w=d<1000?1:(1200-d)/200;
    float antes[8][12]; for(int i=0;i<8;i++) memcpy(antes[i],hLoc(h[brazoN(i)]),48);
    float T[3],D[3]; posDe(h[10],D); for(int k=0;k<3;k++) T[k]=D[k]+(rd?alto[k]:ri?0:w*(p[0][k]-D[k])); float fd=dobla(m,h,7,T); posDe(h[10],D);
    // si a la derecha no le alcanzo el brazo, la izquierda va con ella
    float W[3]; posDe(h[16],W); for(int k=0;k<3;k++) T[k]=W[k]+(ri?alto[k]:rd?0:w*(p[1][k]-W[k]))+(fd>0?D[k]-T[k]:0); float fi=dobla(m,h,13,T); if(!(fd>0||fi>0)) return;
    a->m=m; float inv[12]; for(int i=0;i<8;i++){ int b=brazoN(i); memcpy(a->antes[i],antes[i],48); ((u32(__cdecl*)(const float*,float*))(0x404D45+g_delta))(hMun(h[PA[b]]),inv); porM(inv,hMun(h[b]),hLoc(h[b])); memcpy(a->mio[i],hLoc(h[b]),48); } a->puesto=true;
    static int v=0; if(v<3){ v++; logx("grip: right hand moved ",(u32)(fd+.5f)); logx("  left hand moved ",(u32)(fi+.5f)); }
}
u32 a_resuelve; extern "C" void __cdecl hk_resuelve(u8* m,u32 q){ ((void(__cdecl*)(u8*,u32))a_resuelve)(m,q); agarrar(m); }
