// lector de PNG comun (8 bits, sin entrelazar), para las fotos de los personajes. Devuelve la foto ya achicada a FW x FH, con transparencia
enum{ FW=112,FH=137 };
static void* pl_pide(u64 n); static void pl_suelta(void* p);
struct Bits{ const u8 *p,*f; u32 b; int n; bool mal; }; 
static u32 saca(Bits& s,int k){ while(s.n<k){ if(s.p>=s.f){ s.mal=true; return 0; } s.b|=(u32)*s.p++<<s.n; s.n+=8; } u32 v=s.b&((1u<<k)-1); s.b>>=k; s.n-=k; return v; }
struct Arbol{ u16 c[16],s[288]; }; static void arbol(Arbol& a,const u8* l,int n){ u16 o[16]; for(int i=0;i<16;i++) a.c[i]=0; for(int i=0;i<n;i++) a.c[l[i]]++; a.c[0]=0; o[1]=0; for(int i=1;i<15;i++) o[i+1]=o[i]+a.c[i]; for(int i=0;i<n;i++) if(l[i]) a.s[o[l[i]]++]=(u16)i; }
static int lee(Bits& s,const Arbol& a){ int c=0,p=0,i=0; for(int l=1;l<16;l++){ c|=saca(s,1); if(s.mal) return -1; int n=a.c[l]; if(c-n<p) return a.s[i+(c-p)]; i+=n; p+=n; p<<=1; c<<=1; } return -1; }
static bool inflar(const u8* d,u32 n,u8* o,u32 max){
    static const u16 LB[]={3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258},LE[]={0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0},DB[]={1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577},DE[]={0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13};
    Bits s={d,d+n,0,0,false}; u32 k=0; Arbol L,D; for(bool fin=false;!fin;){ fin=saca(s,1); u32 t=saca(s,2); if(s.mal||t==3) return false;
        if(!t){ s.b=0; s.n=0; if(s.p+4>s.f) return false; u32 q=s.p[0]|s.p[1]<<8; s.p+=4; if(s.p+q>s.f||k+q>max) return false; memcpy(o+k,s.p,q); s.p+=q; k+=q; continue; }
        u8 l[320]; if(t==1){ int i=0; for(;i<144;i++) l[i]=8; for(;i<256;i++) l[i]=9; for(;i<280;i++) l[i]=7; for(;i<288;i++) l[i]=8; arbol(L,l,288); for(i=0;i<30;i++) l[i]=5; arbol(D,l,30); }
        else{ int a=saca(s,5)+257,b=saca(s,5)+1,c=saca(s,4)+4; static const u8 O[19]={16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15}; if(a>286||b>30) return false; for(int i=0;i<19;i++) l[i]=0; for(int i=0;i<c;i++) l[O[i]]=(u8)saca(s,3); Arbol H; arbol(H,l,19); int i=0; while(i<a+b){ int v=lee(s,H); if(v<0) return false; if(v<16){ l[i++]=(u8)v; continue; } u8 p=0; int r; if(v==16){ if(!i) return false; p=l[i-1]; r=3+saca(s,2); } else r=v==17?3+saca(s,3):11+saca(s,7); if(i+r>a+b) return false; while(r--) l[i++]=p; } arbol(L,l,a); arbol(D,l+a,b); }
        for(;;){ int v=lee(s,L); if(v<0) return false; if(v<256){ if(k>=max) return false; o[k++]=(u8)v; continue; } if(v==256) break; v-=257; if(v>28) return false; u32 q=LB[v]+saca(s,LE[v]); int e=lee(s,D); if(e<0||e>29) return false; u32 g=DB[e]+saca(s,DE[e]); if(g>k||k+q>max||s.mal) return false; while(q--){ o[k]=o[k-g]; k++; } } }
    return k==max; }
static u32 be(const u8* p){ return (u32)p[0]<<24|p[1]<<16|p[2]<<8|p[3]; }
static u32* foto(const u8* d,u32 n){
    if(n<60||be(d)!=0x89504E47) return 0; u32 w=be(d+16),h=be(d+20); int t=d[25],c=t==6?4:t==2?3:t==4?2:(t==0||t==3)?1:0; if(!c||d[24]!=8||d[28]||!w||!h||w>4096||h>4096) return 0;
    u8* z=(u8*)pl_pide(n),*o=(u8*)pl_pide((u64)(w*c+1)*h+8); const u8 *pal=0,*tr=0; u32 k=0,np=0,nt=0; if(!z||!o){ pl_suelta(z); pl_suelta(o); return 0; }
    for(u32 i=8;i+12<=n;){ u32 l=be(d+i),q=be(d+i+4); if(l>n-i-12) break; if(q==0x49444154){ memcpy(z+k,d+i+8,l); k+=l; } if(q==0x504C5445){ pal=d+i+8; np=l/3; } if(q==0x74524E53){ tr=d+i+8; nt=l; } i+=l+12; }
    u32* r=0; u32 f=w*c; if(k>6&&inflar(z+2,k-2,o,(f+1)*h)&&(t!=3||pal)){
        for(u32 y=0;y<h;y++){ u8 *a=o+y*(f+1)+1,*b=y?a-f-1:0; int q=a[-1]; for(u32 x=0;x<f;x++){ int A=x>=(u32)c?a[x-c]:0,B=b?b[x]:0,K=b&&x>=(u32)c?b[x-c]:0,p; if(q==1) p=A; else if(q==2) p=B; else if(q==3) p=(A+B)/2; else if(q==4){ int e=A+B-K,u=e>A?e-A:A-e,v=e>B?e-B:B-e,m=e>K?e-K:K-e; p=u<=v&&u<=m?A:v<=m?B:K; } else p=0; a[x]=(u8)(a[x]+p); } }
        r=(u32*)pl_pide(FW*FH*4); float ex=(float)w/FW,ey=(float)h/FH; if(r) for(int j=0;j<FH;j++) for(int i=0;i<FW;i++){ int x0=(int)(i*ex),x1=(int)((i+1)*ex),y0=(int)(j*ey),y1=(int)((j+1)*ey); if(x1<=x0) x1=x0+1; if(y1<=y0) y1=y0+1; u32 s[4]={0,0,0,0},m=0;
            for(int y=y0;y<y1&&y<(int)h;y++) for(int x=x0;x<x1&&x<(int)w;x++){ const u8* a=o+(u64)y*(f+1)+1+x*c; u32 R,G,B,L=255; if(t==3){ u32 q=a[0]; if(q>=np) q=0; R=pal[3*q];G=pal[3*q+1];B=pal[3*q+2]; if(q<nt) L=tr[q]; } else if(c<3){ R=G=B=a[0]; if(c==2) L=a[1]; } else{ R=a[0];G=a[1];B=a[2]; if(c==4) L=a[3]; } s[0]+=R*L;s[1]+=G*L;s[2]+=B*L;s[3]+=L; m++; }
            u32 L=s[3]; r[j*FW+i]=L?(L/(m?m:1))<<24|(s[0]/L)<<16|(s[1]/L)<<8|s[2]/L:0; } }
    pl_suelta(z); pl_suelta(o); return r; }
// la dibuja con las puntas redondeadas
static void pegaFoto(const u32* f,float x,float y,float w,float h,float r,float a){ float S=C.S; int X0=(int)mx(C.x0,piso(x*S)),X1=(int)mn(C.x1,techo((x+w)*S)),Y0=(int)mx(C.y0,piso(y*S)),Y1=(int)mn(C.y1,techo((y+h)*S)); float hx=w*S/2,hy=h*S/2,cx=x*S+hx,cy=y*S+hy; r*=S;
    for(int j=Y0;j<Y1;j++) for(int i=X0;i<X1;i++){ float qx=ab(i+.5f-cx)-hx+r,qy=ab(j+.5f-cy)-hy+r,ox=mx(qx,0),oy=mx(qy,0),k=cl(.5f-(raiz(ox*ox+oy*oy)+mn(mx(qx,qy),0)-r),0,1); if(k<=0) continue; float u=cl((i+.5f-x*S)/(w*S)*FW-.5f,0,FW-1.01f),v=cl((j+.5f-y*S)/(h*S)*FH-.5f,0,FH-1.01f); int I=(int)u,J=(int)v; float fu=u-I,fv=v-J; const u32* q=f+J*FW+I; float p[4]={(1-fu)*(1-fv),fu*(1-fv),(1-fu)*fv,fu*fv},c[4]={0,0,0,0}; const u32 e[4]={q[0],q[1],q[FW],q[FW+1]};
        for(int z=0;z<4;z++){ float L=(e[z]>>24)*p[z]; c[3]+=L; c[0]+=(e[z]>>16&255)*L; c[1]+=(e[z]>>8&255)*L; c[2]+=(e[z]&255)*L; } if(c[3]<.5f) continue; u32& d=C.p[j*C.W+i]; d=mezcla(d,rgb((int)(c[0]/c[3]),(int)(c[1]/c[3]),(int)(c[2]/c[3])),(int)(c[3]/255*k*a*256)); } }
