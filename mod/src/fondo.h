// fondo del menu, TGA de 32 bits guardado de abajo hacia arriba. Rehace la franja de casilleros de 5 a 6.
// Las medidas estan en pixeles de la version HD (2560x1440); la normal mide la mitad (D=2)
enum { FW=2560, FH=1440, PX0=1024, PX1=2496, PY0=960, PY1=1344, YS0=1015, YS1=1294 };
static u32 fondoX(u32 v){                              // destino -> origen, en 1/256 de pixel HD
    static const u16 S[6]={1048,1337,1625,1912,2200,1337};            // casillero de origen de cada uno
    int x=(int)v-1048*256; if(x<0||v>=2472*256) return v;             // borde: igual
    int k=x/(240*256), o=x-k*240*256; if(k>5) k=5;
    if(o>=224*256) return 1328*256;                                    // separador
    u32 r=(u32)o/224*271+47; if(r>270*256) r=270*256;
    return k==5?(S[k]+270)*256-r:S[k]*256+r;                           // el sexto es el segundo espejado
}
static u32 fondoY(u32 v){
    if(v<YS0*256) return PY0*256+(v-PY0*256)/(YS0-PY0)*(988-PY0);
    if(v<YS1*256) return 988*256+(v-YS0*256)/(YS1-YS0)*(1324-988);
    return 1324*256+(v-YS1*256)/(PY1-YS1)*(PY1-1324);
}
static bool fondoEs(const u8* d,u32 n){                // reconoce la imagen por una fila que cruza los casilleros
    for(int D=1;D<=2;D++){ u32 w=FW/D,h=FH/D; if(n!=w*h*4+44||*(u16*)(d+12)!=w||*(u16*)(d+14)!=h||d[16]!=32) continue;
        return fnv(d+18+(h-1-1150/D)*w*4,w*4)==(D==1?0xCD49CA28u:0x9171A036u); }
    return false;
}
static void fondo6(const u8* src,u8* dst){             // dst ya es copia de src
    static u32 mx[PX1-PX0];
    int w=*(u16*)(src+12), h=*(u16*)(src+14), D=FW/w, x0=PX0/D, x1=PX1/D, y0=PY0/D, y1=PY1/D; u32 c0=(D-1)*128;
    for(int x=x0;x<x1;x++) mx[x-x0]=(fondoX(x*D*256+c0)-c0)/D;
    for(int y=y0;y<y1;y++){
        u32 v=y*D*256+c0, sy=(fondoY(v)-c0)/D; int a0=sy>>8,fy=sy&255,b0=a0+1<y1?a0+1:a0; bool fila=v>=YS0*256&&v<YS1*256;
        const u8* a=src+18+(h-1-a0)*w*4; const u8* b=src+18+(h-1-b0)*w*4; u8* o=dst+18+((h-1-y)*w+x0)*4;
        for(int x=x0;x<x1;x++,o+=4){ // arriba y abajo de los casilleros queda el original
            u32 sx=fila?mx[x-x0]:x*256; int i=(sx>>8)*4,fx=sx&255;
            for(int c=0;c<3;c++) o[c]=(u8)(((a[i+c]*(256-fx)+a[i+4+c]*fx)*(256-fy)+(b[i+c]*(256-fx)+b[i+4+c]*fx)*fy+32768)>>16); }
    }
}
// En el HD Project el fondo viene comprimido (DDS DXT1): se lo pasa a una TGA igual a la del original. Se pide con el lugar que tiene en su paquete
static u32 fondoTam(const u8* d,u32 n){ if(n<128||*(u32*)d!=0x20534444||*(u32*)(d+84)!=0x31545844) return 0; u32 h=*(u32*)(d+12),w=*(u32*)(d+16); return w*9==h*16&&(w==FW||w==FW/2)&&n>=128+w*h/2?w*h*4+44:0; }
static void deDXT1(const u8* d,u8* o){
    u32 h=*(u32*)(d+12),w=*(u32*)(d+16); memset(o,0,w*h*4+44); o[2]=2; *(u16*)(o+12)=(u16)w; *(u16*)(o+14)=(u16)h; o[16]=32; o[17]=8; const u8* b=d+128;
    for(u32 y=0;y<h;y+=4) for(u32 x=0;x<w;x+=4,b+=8){
        u32 c0=*(u16*)b,c1=*(u16*)(b+2),bits=*(u32*)(b+4); u8 p[4][4]; for(int k=0;k<2;k++){ u32 c=k?c1:c0; p[k][0]=(u8)((c&31)*255/31); p[k][1]=(u8)((c>>5&63)*255/63); p[k][2]=(u8)((c>>11)*255/31); }
        for(int k=0;k<3;k++){ if(c0>c1){ p[2][k]=(u8)((2*p[0][k]+p[1][k])/3); p[3][k]=(u8)((p[0][k]+2*p[1][k])/3); } else{ p[2][k]=(u8)((p[0][k]+p[1][k])/2); p[3][k]=0; } } for(int k=0;k<4;k++) p[k][3]=255;
        for(u32 j=0;j<4;j++) for(u32 i=0;i<4;i++,bits>>=2) if(y+j<h&&x+i<w) *(u32*)(o+18+((h-1-y-j)*w+x+i)*4)=*(u32*)p[bits&3]; } }
