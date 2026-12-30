// ---------- archivos preparados para el juego que esta instalado ----------
// El HD Project cambia los modelos y el lugar de sus texturas. Los mapas y las armas de Ada llevan modelos del juego original, asi que el launcher arma una
// copia con los del juego instalado en mercenario\\_preparado. El nombre lleva el tamano y la fecha del archivo de donde sale: si cambio, no se usa
static bool preparado(char* out,const char* src,const char* nombre,const char* rel){
    u32 fd[100]; void* h=FindFirstFileA(src,fd); if(h==(void*)-1) return false; FindClose(h); u32 k[3]={fd[5],fd[6],fd[8]},x=2166136261u; for(int i=0;i<12;i++) x=(x^((const u8*)k)[i])*16777619u;
    char t[10],p[700],q[720]; for(int i=0;i<8;i++) t[i]="0123456789abcdef"[x>>(28-4*i)&15]; t[8]=0; join(p,g_dir,"mercenario\\_preparado\\"); join(p+slen(p),nombre,"."); join(p+slen(p),t,rel); join(q,p,"");
    u32 n=slen(q); if(ends(q,n,".das")) join(q+n-4,".udas",""); if(!exists(q)||slen(p)>240) return false; join(out,p,""); return true; }
static bool maletinRuta(const char* in,char* out){      // las piezas del maletin de Leon, que en este mod usan todos: SS\\<idioma>\\ss_pzzl.dat
    u32 n=slen(in); if(n<15||n>400||!ieqn(in+n-11,"ss_pzzl.dat",11)||(in[n-12]!='/'&&in[n-12]!='\\')) return false; char l[5]; for(int i=0;i<3;i++) l[i]=in[n-15+i]; l[3]=0; if(l[0]=='/'||l[1]=='/'||l[2]=='/') return false;
    char s[700]; join(s,g_dir,"..\\BIO4\\SS\\"); join(s+slen(s),l,"\\ss_pzzl.dat"); if(!exists(s)) join(s+slen(s),".lfs",""); char m[20]; join(m,"maletin_",l); return preparado(out,s,m,"\\ss_pzzl.dat"); }
