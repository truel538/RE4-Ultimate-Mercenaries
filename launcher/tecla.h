// la tecla del modo foto: cuales valen y como se llaman. El mismo archivo va en el launcher y en el mod
static bool teclaVale(int k){                              // no van las que usa el propio modo foto (WASD, Q, E, Z, X, H, 1 a 4, flechas), ni F12, que es la foto de Steam
    if(k>=0x70&&k<=0x7A) return true; if(k>='A'&&k<='Z'){ for(const char* p="WASDQEZXH";*p;p++) if(*p==k) return false; return true; }
    return k=='0'||(k>='5'&&k<='9')||k==0x60||(k>=0x65&&k<=0x6B)||(k>=0x6D&&k<=0x6F)||(k>=0x21&&k<=0x24)||k==0x2D||k==0x2E; }
static const char* teclaNombre(int k,bool en){
    static char b[8]; int n=0; if(k>=0x70&&k<=0x7B){ b[n++]='F'; k-=0x6F; if(k>9) b[n++]='1'; b[n++]=(char)('0'+k%10); b[n]=0; return b; } if((k>='A'&&k<='Z')||(k>='0'&&k<='9')){ b[0]=(char)k; b[1]=0; return b; }
    if(k>=0x60&&k<=0x6F){ static const char C_[]="0123456789*+?-./"; b[0]='N'; b[1]='u'; b[2]='m'; b[3]=' '; b[4]=C_[k-0x60]; b[5]=0; return b; }
    switch(k){ case 0x21: return en?"Page Up":"Re Pág"; case 0x22: return en?"Page Down":"Av Pág"; case 0x23: return en?"End":"Fin"; case 0x24: return en?"Home":"Inicio"; case 0x2D: return en?"Insert":"Insert"; case 0x2E: return en?"Delete":"Supr"; } return "?"; }
