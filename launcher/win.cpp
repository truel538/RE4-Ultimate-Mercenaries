// ventana y archivos en Windows, sin bibliotecas aparte de las del sistema
#include "ui.h"
#include "png.h"
#include "app.h"
typedef unsigned short W; typedef void* H; typedef long long I64; typedef u64 U64;
#define IMP extern "C" __declspec(dllimport)
IMP H CreateFileW(const W*,u32,u32,void*,u32,u32,H); IMP int ReadFile(H,void*,u32,u32*,void*); IMP int WriteFile(H,const void*,u32,u32*,void*); IMP int CloseHandle(H); IMP u32 GetFileSize(H,u32*); IMP int CopyFileW(const W*,const W*,int); IMP int DeleteFileW(const W*); IMP int MoveFileExW(const W*,const W*,u32); IMP int CreateDirectoryW(const W*,void*); IMP u32 GetFileAttributesW(const W*); IMP int SetFileAttributesW(const W*,u32);
IMP H FindFirstFileW(const W*,void*); IMP int FindNextFileW(H,void*); IMP int FindClose(H); IMP H VirtualAlloc(void*,U64,u32,u32); IMP int VirtualFree(void*,U64,u32); IMP u32 GetTickCount(); IMP H GetModuleHandleW(const W*); IMP u32 GetModuleFileNameW(H,W*,u32); IMP H LoadLibraryW(const W*); IMP void* GetProcAddress(H,const char*); IMP int MultiByteToWideChar(u32,u32,const char*,int,W*,int); IMP int WideCharToMultiByte(u32,u32,const W*,int,char*,int,const char*,int*);
IMP H CreateThread(void*,U64,u32(*)(void*),void*,u32,u32*); IMP H CreateMutexW(void*,int,const W*); IMP u32 GetLastError(); IMP void ExitProcess(u32); IMP H CreateToolhelp32Snapshot(u32,u32); IMP int Process32FirstW(H,void*); IMP int Process32NextW(H,void*);
struct Msg{ H w; u32 m; U64 wp; I64 lp; u32 t; int x,y; u32 z; }; struct Rc{ int l,t,r,b; }; struct Clase{ u32 cb,st; I64(*f)(H,u32,U64,I64); int a,b; H inst,ico,cur,br; const W* menu; const W* nom; H ic2; }; struct Pint{ H dc; int er; Rc r; int x,y; u8 z[32]; }; struct Bmi{ u32 sz; int w,h; u16 pl,bc; u32 co,si; int a,b; u32 c,d; };
IMP u16 RegisterClassExW(const Clase*); IMP H CreateWindowExW(u32,const W*,const W*,u32,int,int,int,int,H,H,H,void*); IMP I64 DefWindowProcW(H,u32,U64,I64); IMP int GetMessageW(Msg*,H,u32,u32); IMP int PeekMessageW(Msg*,H,u32,u32,u32); IMP int TranslateMessage(const Msg*); IMP I64 DispatchMessageW(const Msg*); IMP int ShowWindow(H,int); IMP int InvalidateRect(H,void*,int); IMP int UpdateWindow(H); IMP H BeginPaint(H,Pint*); IMP int EndPaint(H,Pint*); IMP H SetCapture(H); IMP int ReleaseCapture(); IMP H LoadCursorW(H,const W*); IMP H SetCursor(H); IMP H LoadIconW(H,const W*); IMP U64 SetTimer(H,U64,u32,void*); IMP int DestroyWindow(H); IMP void PostQuitMessage(int); IMP int SystemParametersInfoW(u32,u32,void*,u32); IMP int ScreenToClient(H,int*); IMP H FindWindowW(const W*,const W*); IMP int SetForegroundWindow(H); IMP int IsIconic(H); IMP int SetWindowPos(H,H,int,int,int,int,u32); IMP int TrackMouseEvent(void*); IMP H GetDC(H); IMP int ReleaseDC(H,H); IMP int MessageBoxW(H,const W*,const W*,u32);
IMP int EnumWindows(int(*)(H,I64),I64); IMP int IsWindowVisible(H); IMP int GetWindowTextW(H,W*,int); IMP int GetClassNameW(H,W*,int); IMP int IsWindow(H); IMP H GetForegroundWindow(); IMP u32 GetWindowThreadProcessId(H,u32*); IMP int BringWindowToTop(H); IMP int SetDIBitsToDevice(H,int,int,u32,u32,int,int,u32,u32,const void*,const void*,u32); IMP int GetDeviceCaps(H,int);
IMP u8 SystemFunction036(void*,u32); IMP H ShellExecuteW(H,const W*,const W*,const W*,const W*,int); IMP H SHBrowseForFolderW(void*); IMP int CoCreateInstance(const void*,void*,u32,const void*,void**); IMP int CreateProcessW(const W*,W*,void*,void*,int,u32,void*,const W*,void*,void*); IMP u32 WaitForSingleObject(H,u32); IMP int GetExitCodeProcess(H,u32*); IMP u32 GetCurrentProcessId(); IMP int SetEnvironmentVariableW(const W*,const W*); IMP u32 GetSystemDirectoryW(W*,u32); IMP int RemoveDirectoryW(const W*); IMP int AllowSetForegroundWindow(u32); IMP int SHGetPathFromIDListW(H,W*); IMP int SHGetFolderPathW(H,int,H,u32,W*); IMP void CoTaskMemFree(void*); IMP int CoInitialize(void*); IMP const W* GetCommandLineW(); IMP int RegGetValueW(H,const W*,const W*,u32,u32*,void*,u32*);
extern "C"{ int _fltused=0; void* memcpy(void* d,const void* s,decltype(sizeof 0) n){ void* r=d; __asm__ volatile("rep movsb":"+D"(d),"+S"(s),"+c"(n)::"memory"); return r; } void* memset(void* d,int v,decltype(sizeof 0) n){ void* r=d; __asm__ volatile("rep stosb":"+D"(d),"+c"(n):"a"(v):"memory"); return r; } }
#define w_(s) ((const W*)u##s)
enum{ LP=700 }; static W g_dir[LP],g_juego[LP],g_raiz[LP];   // g_raiz: donde estan creador, personajes e instalar
static bool g_acceso=false; static H g_ven,g_inst; static u32 g_ult=0; static bool g_sale=false;
static u32 wl(const W* s){ u32 n=0; while(s[n]) n++; return n; }
static void wc(W* d,const W* s){ u32 i=0; for(;s[i]&&i+1<LP;i++) d[i]=s[i]; d[i]=0; }
static void wp(W* d,const W* s){ u32 n=wl(d); u32 i=0; for(;s[i]&&n+i+1<LP;i++) d[n+i]=s[i]; d[n+i]=0; }
struct Ruta{ W s[LP]; Ruta(const W* a,const W* b=0,const W* c=0,const W* d=0){ wc(s,a); if(b) wp(s,b); if(c) wp(s,c); if(d) wp(s,d); } operator const W*()const{ return s; } };
static bool hay(const W* p){ return GetFileAttributesW(p)!=0xFFFFFFFF; }
static bool esU8(const char* s){ while(*s){ u8 c=(u8)*s++; if(c<0x80) continue; int n=c>=0xF0&&c<0xF5?3:c>=0xE0?2:c>=0xC2&&c<0xE0?1:-1; if(n<0) return false; while(n--) if(((u8)*s++&0xC0)!=0x80) return false; } return true; }
static void aW(const char* s,W* d,int max){ if(!MultiByteToWideChar(esU8(s)?65001:0,0,s,-1,d,max)) d[0]=0; }
static void aU(const W* s,char* d,int max){ if(!WideCharToMultiByte(65001,0,s,-1,d,max,0,0)) d[0]=0; }
static char* leer(const W* p,u32* n=0){ H f=CreateFileW(p,0x80000000,3,0,3,0,0); if(f==(H)-1) return 0; u32 t=GetFileSize(f,0),k=0; char* b=t<0x4000000?(char*)VirtualAlloc(0,t+16,0x3000,4):0; if(b&&!ReadFile(f,b,t,&k,0)) k=0; CloseHandle(f); if(b){ b[k]=0; if(n) *n=k; } return b; }
static void libera(void* b){ if(b) VirtualFree(b,0,0x8000); } static void* pl_pide(u64 n){ return VirtualAlloc(0,n,0x3000,4); } static void pl_suelta(void* p){ libera(p); }
static bool escribir(const W* p,const char* s){ Ruta t(p,w_(".tmp")); H f=CreateFileW(t,0x40000000,0,0,2,0x80,0); if(f==(H)-1) return false; u32 n=largo(s),k=0; bool ok=WriteFile(f,s,n,&k,0)&&k==n; CloseHandle(f); if(ok) for(int i=0;i<5;i++){ if(MoveFileExW(t,p,1)) return true; u32 z=GetTickCount(); while(GetTickCount()-z<20); } DeleteFileW(t); return false; }
// clave = valor, una por linea
static bool dato(const char*& s,char* k,char* v){ while(*s){ const char* q=s; while(*q&&*q!='='&&*q!='\n') q++; const char* f=q; while(*f&&*f!='\n') f++; const char* a=s; s=*f?f+1:f; if(*q!='='||*a==';'||*a=='#') continue; while(a<q&&(u8)*a>=0x7F) a++; while(a<q&&*a==' ') a++; const char* e=q; while(e>a&&(e[-1]==' '||e[-1]=='\t')) e--; u32 n=0; while(a<e&&n<62) k[n++]=*a++; k[n]=0; q++; while(q<f&&(*q==' '||*q=='\t')) q++; while(f>q&&((u8)f[-1]<=32)) f--; n=0; while(q<f&&n<510) v[n++]=*q++; v[n]=0; return true; } return false; }
static int ent(const char* s){ int x=0; while(*s>='0'&&*s<='9'&&x<1000000) x=x*10+(*s++-'0'); return x; }
static u32 hex(const char* s){ u32 x=0; if(*s=='#') s++; for(;;s++){ char c=*s; if(c>='a'&&c<='f') c-=32; if(c>='0'&&c<='9') x=x<<4|(u32)(c-'0'); else if(c>='A'&&c<='F') x=x<<4|(u32)(c-'A'+10); else return x&0xFFFFFF; } }
static u32 pl_ms(){ return GetTickCount(); }
static bool esJuego(const W* p){ return hay(Ruta(p,w_("\\Bin32\\bio4.exe"))); }
// que version del juego es: 106, 110 o 0 si no se conoce. Sale de la fecha en que se compilo, que va dentro del propio bio4.exe
static int verJuego(const W* p){ u8 b[1024]; u32 n=0; H h=CreateFileW(Ruta(p,w_("\\Bin32\\bio4.exe")),0x80000000,3,0,3,0,0); if(h==(H)-1) return 0; bool ok=ReadFile(h,b,sizeof b,&n,0)&&n==sizeof b; CloseHandle(h); u32 e=ok?*(u32*)(b+60):0; if(!e||e>1000||*(u32*)(b+e)!=0x4550) return 0; u32 f=*(u32*)(b+e+8); return f==0x53510F46?106:f==0x5A6192E5?110:0; }
static bool ponerJuego(const W* p){ if(!esJuego(p)) return false; wc(g_juego,p); aU(g_juego,A.juego,520); A.hayJuego=true; A.ver=verJuego(p); return true; }
static void buscarSolo(){
    static const W SU[]={'\\','s','t','e','a','m','a','p','p','s','\\','c','o','m','m','o','n','\\','R','e','s','i','d','e','n','t',' ','E','v','i','l',' ','4',0}; W st[LP]; u32 n=sizeof st; bool r=!RegGetValueW((H)(U64)(I64)(int)0x80000001,w_("Software\\Valve\\Steam"),w_("SteamPath"),2,0,st,&n);
    if(!r) wc(st,w_("C:\\Program Files (x86)\\Steam")); for(W* q=st;*q;q++) if(*q=='/') *q='\\'; if(ponerJuego(Ruta(st,SU))) return;
    char* b=leer(Ruta(st,w_("\\steamapps\\libraryfolders.vdf"))); if(b){ for(const char* s=b;*s;s++) if(s[0]=='"'&&s[1]=='p'&&s[2]=='a'&&s[3]=='t'&&s[4]=='h'&&s[5]=='"'){ s+=6; while(*s&&*s!='"') s++; if(*s) s++; char t[520]; int k=0; while(*s&&*s!='"'&&k<510){ if(*s=='\\'&&s[1]=='\\') s++; t[k++]=*s++; } t[k]=0; W w[LP]; aW(t,w,LP); if(ponerJuego(Ruta(w,SU))) break; if(!*s) break; } libera(b); }
    if(!A.hayJuego) ponerJuego(Ruta(w_("C:\\Program Files (x86)\\Steam"),SU)); }
struct Busca{ u32 at; u32 t[6]; u32 alto,bajo; u32 r[2]; W nom[260]; W c[14]; };
static void leerNombre(const W* ini,char* nom,int* orden){ bool en=false; char* b=leer(ini); if(!b) return; const char* s=b; char k[64],v[512]; while(dato(s,k,v)){ if(igual(k,"nombre")&&!en||igual(k,"nombre_en")&&g_en&&v[0]){ en=k[6]!=0; W w[260]; aW(v,w,260); aU(w,nom,80); } if(orden&&igual(k,"orden")) *orden=ent(v); } libera(b); }
static void leerFoto(const W* p,Item& t);
static void leerPersona(const W* dir,Item& t){           // tamano, base, si tiene armas y la foto
    t.tam=100; t.armas=0; t.base=0; int est=-1; char* b=leer(Ruta(dir,w_("\\personaje.ini"))); if(b){ const char* s=b; char k[64],v[512]; static const char* const B_[]={"leon","ada","hunk","krauser","wesker"}; while(dato(s,k,v)){ if(igual(k,"tamano")){ int x=ent(v); t.tam=x<50?50:x>150?150:x; } if(igual(k,"objeto")) t.armas++; if(igual(k,"base")) for(int i=0;i<5;i++) if(igual(v,B_[i])) t.base=i; if(igual(k,"movimientos")) for(int i=0;i<5;i++) if(igual(v,B_[i])) est=i; } if(est>=0) t.base=est; libera(b); } t.tamG=t.tam;
    leerFoto(Ruta(dir,w_("\\icono.png")),t); }
static void leerFoto(const W* p,Item& t){ static Busca f; H h=FindFirstFileW(p,&f); u32 m=0; if(h!=(H)-1){ FindClose(h); m=f.bajo^f.t[4]*31^f.t[5]; if(!m) m=1; } if(m==t.marca) return; t.marca=m; libera((void*)t.foto); t.foto=0; if(m){ u32 n=0; char* q=leer(p,&n); if(q){ t.foto=foto((const u8*)q,n); libera(q); } } }
static void listar(const W* base,const W* ini,Item* l,int* n,int max,int* ord){
    static Busca f; H h=FindFirstFileW(Ruta(base,w_("\\*")),&f); if(h==(H)-1) return;
    do{ if(!(f.at&0x10)||f.nom[0]=='.'||f.nom[0]=='_'||*n>=max) continue; if(!hay(Ruta(base,w_("\\"),f.nom,ini))) continue; Item it; it.dir[0]=0; if(!WideCharToMultiByte(0,0,f.nom,-1,it.dir,64,0,0)) continue; bool ya=false; for(int i=0;i<*n;i++) if(igual(l[i].dir,it.dir)) ya=true; if(ya) continue;
        aU(f.nom,it.nom,80); it.si=true; it.foto=0; it.marca=0; it.tam=it.tamG=100; it.armas=1; it.base=0; int o=1000; leerNombre(Ruta(base,w_("\\"),f.nom,ini),it.nom,&o); int i=*n; if(ord){ while(i>0&&ord[i-1]>o){ l[i]=l[i-1]; ord[i]=ord[i-1]; i--; } ord[i]=o; } l[i]=it; (*n)++;
    }while(FindNextFileW(h,&f)); FindClose(h); }
static struct{ char dir[64]; int n; } g_tope[80]; static int g_nTope=0;   // enemigos a la vez de cada mapa, como estan en ajustes.ini
static char g_oc[8000];                                     // lo apagado que figura en ajustes.ini
static bool apagado(char t,const char* d){ char k[80]; k[0]='\n'; k[1]=t; k[2]=':'; k[3]=0; pega(k,d,78); pega(k,"\n",80); u32 n=largo(k); for(const char* s=g_oc;*s;s++){ u32 i=0; while(i<n&&s[i]==k[i]) i++; if(i==n) return true; } return false; }
static bool dirMapas(W* o){ Ruta a(g_dir,w_("mapas")),b(g_raiz,w_("mapas")),c(g_raiz,w_("mapas prueba\\mapas")); const W* L[]={a,g_raiz[0]?(const W*)b:0,g_raiz[0]?(const W*)c:0}; for(int i=0;i<3;i++) if(L[i]&&hay(L[i])){ wc(o,L[i]); return true; } return false; }
static void leerListas(){
    if(g_act) return;                                      // no cambiar la lista en medio de un arrastre
    static int om[60]; static Item vm[60]; static Item vp[100]; int nm=A.nm,np=A.np; for(int i=0;i<nm;i++) vm[i]=A.map[i]; for(int i=0;i<np;i++){ vp[i]=A.per[i]; }
    A.nm=A.np=0; W dm_[LP]; bool aca=dirMapas(dm_); if(aca) listar(dm_,w_("\\mapa.ini"),A.map,&A.nm,60,om); if(g_raiz[0]) listar(Ruta(g_raiz,w_("personajes")),w_("\\personaje.ini"),A.per,&A.np,100,0); if(A.hayJuego){ if(!aca) listar(Ruta(g_juego,w_("\\Bin32\\mercenario\\mapas")),w_("\\mapa.ini"),A.map,&A.nm,60,om); if(!g_raiz[0]) listar(Ruta(g_juego,w_("\\Bin32\\mercenario\\personajes")),w_("\\personaje.ini"),A.per,&A.np,100,0); }
    for(int i=1;i<A.np;i++) for(int j=i;j>0;j--){ const char *a=A.per[j].dir,*b=A.per[j-1].dir; while(*a&&*a==*b){ a++; b++; } if((u8)*a>=(u8)*b) break; Item t=A.per[j]; A.per[j]=A.per[j-1]; A.per[j-1]=t; }
    W mj[LP]; if(aca) wc(mj,dm_); else wc(mj,Ruta(g_juego,w_("\\Bin32\\mercenario\\mapas"))); for(int i=0;i<A.nm;i++){ Item& t=A.map[i]; t.si=!apagado('m',t.dir); t.tam=0; for(int k=0;k<g_nTope;k++) if(igual(g_tope[k].dir,t.dir)) t.tam=g_tope[k].n; for(int k=0;k<nm;k++) if(igual(vm[k].dir,t.dir)){ t.si=vm[k].si; t.tam=vm[k].tam; t.foto=vm[k].foto; t.marca=vm[k].marca; vm[k].foto=0; } W d[LP]; aW(t.dir,d,LP); leerFoto(Ruta(mj,w_("\\"),d,w_("\\foto.png")),t); } for(int k=0;k<nm;k++) if(vm[k].foto) libera((void*)vm[k].foto); for(int i=0;i<A.np;i++){ Item& t=A.per[i]; t.si=!apagado('p',t.dir); for(int k=0;k<np;k++) if(igual(vp[k].dir,t.dir)){ t.si=vp[k].si; t.foto=vp[k].foto; t.marca=vp[k].marca; vp[k].foto=0; } W d[LP]; aW(t.dir,d,LP); if(g_raiz[0]) leerPersona(Ruta(g_raiz,w_("personajes\\"),d),t); else leerPersona(Ruta(g_juego,w_("\\Bin32\\mercenario\\personajes\\"),d),t); }
    for(int k=0;k<np;k++) if(vp[k].foto){ libera((void*)vp[k].foto); vp[k].foto=0; } }
static const char* const TAM[5]={"tamano_tiempo","tamano_racha","tamano_armas","tamano_retos","tamano_vida"};
IMP u16 GetUserDefaultUILanguage();
// el idioma en que Steam tiene puesto el juego; si no se sabe, el de Windows
static void idioma(){
    if(g_idi){ g_en=g_idi==2; return; } g_en=(GetUserDefaultUILanguage()&0x3FF)!=0x0A; if(!A.hayJuego) return; char* b=leer(Ruta(g_juego,w_("\\..\\..\\appmanifest_254700.acf"))); if(!b) return;
    for(const char* s=b;*s;s++){ const char *a="\"language\"",*q=s; while(*a&&*q==*a){ a++; q++; } if(*a) continue; while(*q==' '||*q=='\t') q++; if(*q!='"'||q[1]=='"') continue; q++; g_en=!((q[0]=='s'&&q[1]=='p'&&q[2]=='a')||(q[0]=='l'&&q[1]=='a'&&q[2]=='t')); break; } libera(b); }
static bool g_relee=false; static void pl_idioma(){ idioma(); g_relee=true; }
static void leerTodo(){
    A.a=ORIG; char k[64],v[512]; char* b=leer(Ruta(g_dir,w_("launcher.ini"))); if(b){ const char* s=b; while(dato(s,k,v)){ W w[LP]; if(igual(k,"juego")){ aW(v,w,LP); ponerJuego(w); } if(igual(k,"acceso")) g_acceso=ent(v)!=0; if(igual(k,"idioma")) g_idi=igual(v,"es")?1:igual(v,"en")?2:0; } libera(b); }
    if(!A.hayJuego) buscarSolo(); idioma(); g_nTope=0; copia(g_oc,"\n",8); static const char* const SU[4]={"Pueblo","Castillo","Isla","Waterworld"}; for(int i=0;i<4;i++){ memset(&A.suyo[i],0,sizeof(Item)); copia(A.suyo[i].dir,"@1",8); A.suyo[i].dir[1]=(char)('1'+i); copia(A.suyo[i].nom,SU[i],80); A.suyo[i].si=true; } if(!A.hayJuego){ leerListas(); return; }
    b=leer(Ruta(g_juego,w_("\\Bin32\\mercenario\\ajustes.ini"))); if(b){ const char* s=b; Aj& a=A.a; auto li=[](int x,int m,int M){ return x<m?m:x>M?M:x; }; while(dato(s,k,v)){
        if(igual(k,"puntos_modo")) a.modo=li(ent(v),0,2); if(igual(k,"puntos_color")) a.color=hex(v); if(igual(k,"arcoiris_velocidad")) a.vel=li(ent(v),5,300); if(igual(k,"arcoiris_onda")) a.onda=ent(v)!=0; if(igual(k,"arcoiris_intensidad")) a.sat=li(ent(v),20,100); if(igual(k,"puntos_sumados")) a.sumados=ent(v)!=0; if(igual(k,"mapas")) a.mapas=ent(v)!=0; if(igual(k,"mercenarios_primero")) a.merc=ent(v)!=0; if(igual(k,"medallon")) a.medallon=li(ent(v),0,60); if(igual(k,"a_la_vez")) a.aLaVez=li(ent(v),0,20); if(igual(k,"tambien_desde_steam")) a.steam=ent(v)!=0; if(igual(k,"tecla_foto")){ int x=ent(v); a.tecla=teclaVale(x)?x:0x78; } for(int i=0;i<5;i++) if(igual(k,TAM[i])) a.tam[i]=li(ent(v),25,100);
        if(igual(k,"mapa_enemigos")){ const char* d=v; int x=li(ent(v),0,20); while(*d>='0'&&*d<='9') d++; while(*d==' ') d++; if(*d=='@'&&d[1]>='1'&&d[1]<='4'&&!d[2]) A.suyo[d[1]-'1'].tam=x; else if(g_nTope<80){ copia(g_tope[g_nTope].dir,d,64); g_tope[g_nTope++].n=x; } }
        if(igual(k,"mapa_oculto")||igual(k,"personaje_oculto")){ pega(g_oc,k[0]=='m'?"m:":"p:",8000); pega(g_oc,v,8000); pega(g_oc,"\n",8000); } } libera(b); }
    leerListas(); if(A.a.aLaVez){ for(int i=0;i<A.nm;i++) if(!A.map[i].tam) A.map[i].tam=A.a.aLaVez; A.a.aLaVez=0; } }      // antes era un solo numero para todos
static bool guardarTodo(){
    static char t[16000]; char h[8]; char u[1500]; t[0]=0; auto L=[&](const char* k,int v){ pega(t,k,16000); pega(t," = ",16000); numero(t,v,16000); pega(t,"\r\n",16000); }; auto S=[&](const char* k,const char* v){ pega(t,k,16000); pega(t," = ",16000); pega(t,v,16000); pega(t,"\r\n",16000); };
    if(A.hayJuego) S("juego",A.juego); L("acceso",g_acceso); S("idioma",g_idi==1?"es":g_idi==2?"en":"auto"); S("idioma_actual",g_en?"en":"es"); escribir(Ruta(g_dir,w_("launcher.ini")),t); if(!A.hayJuego) return false;
    t[0]=0; L("puntos_modo",A.a.modo); deHex(h,A.a.color); S("puntos_color",h); L("arcoiris_velocidad",A.a.vel); L("arcoiris_onda",A.a.onda); L("arcoiris_intensidad",A.a.sat); L("puntos_sumados",A.a.sumados); L("medallon",A.a.medallon); L("a_la_vez",A.a.aLaVez); L("mapas",A.a.mapas); L("mercenarios_primero",A.a.merc); for(int i=0;i<5;i++) L(TAM[i],A.a.tam[i]); L("tecla_foto",A.a.tecla); L("tambien_desde_steam",A.a.steam);
    for(int i=0;i<A.nm;i++) if(!A.map[i].si) S("mapa_oculto",A.map[i].dir); for(int i=0;i<A.nm+4;i++){ Item& m=i<4?A.suyo[i]:A.map[i-4]; if(!m.tam) continue; char v[90]=""; numero(v,m.tam,90); pega(v," ",90); pega(v,m.dir,90); S("mapa_enemigos",v); } for(int i=0;i<A.np;i++) if(!A.per[i].si) S("personaje_oculto",A.per[i].dir); for(int i=0;i<A.np;i++){ char v[90]=""; numero(v,A.per[i].tam,90); pega(v," ",90); pega(v,A.per[i].dir,90); S("personaje_tamano",v); }
    Ruta d(g_juego,w_("\\Bin32\\mercenario")); if(!hay(d)) return true;        // todavia no se instalo: se escribe al jugar
    return escribir(Ruta(d,w_("\\ajustes.ini")),t); }
static void pl_guardar(){ if(guardarTodo()) A.sucio=false; else{ A.sucio=false; avisar(A.hayJuego?"Ultimate Mercenaries no pudo guardar en la carpeta del juego. Prueba a abrir el launcher como administrador.":"Ultimate Mercenaries no encuentra el juego. Elige su carpeta en la pestaña Juego.",2); } }
static bool abiertoAhora(){ H s=CreateToolhelp32Snapshot(2,0); if(s==(H)-1) return false; struct{ u32 sz,a,pid,p; U64 h; u32 m,t,pp,pc,fl; W e[260]; } p; p.sz=568; bool r=false; static const W N[]={'b','i','o','4','.','e','x','e',0}; if(Process32FirstW(s,&p)) do{ int i=0; for(;N[i];i++){ W c=p.e[i]; if(c>='A'&&c<='Z') c+=32; if(c!=N[i]) break; } if(!N[i]&&!p.e[i]){ r=true; break; } }while(Process32NextW(s,&p)); CloseHandle(s); return r; }
static bool copiarArbol(const W* a,const W* b){       // solo lo que cambio
    CreateDirectoryW(b,0); Busca* f=(Busca*)VirtualAlloc(0,sizeof(Busca)*2,0x3000,4); H h=FindFirstFileW(Ruta(a,w_("\\*")),f); bool ok=h!=(H)-1; if(ok){ do{ if(f->nom[0]=='.'&&(!f->nom[1]||f->nom[1]=='.')) continue; Ruta x(a,w_("\\"),f->nom),y(b,w_("\\"),f->nom); if(f->at&0x10){ if(!copiarArbol(x,y)) ok=false; continue; }
        const W* P=w_("portada.jpg"); int i=0; while(P[i]&&P[i]==f->nom[i]) i++; if(!P[i]&&!f->nom[i]) continue; Busca g; H k=FindFirstFileW(y,&g); if(k!=(H)-1){ FindClose(k); if(g.bajo==f->bajo&&g.alto==f->alto&&g.t[4]==f->t[4]&&g.t[5]==f->t[5]) continue; SetFileAttributesW(y,0x80); } if(!CopyFileW(x,y,0)) ok=false; }while(ok&&FindNextFileW(h,f)); FindClose(h); } libera(f); return ok; }
static void borrarArbol(const W* a){ Busca* f=(Busca*)VirtualAlloc(0,sizeof(Busca)*2,0x3000,4); H h=FindFirstFileW(Ruta(a,w_("\\*")),f); if(h!=(H)-1){ do{ if(f->nom[0]=='.'&&(!f->nom[1]||f->nom[1]=='.')) continue; Ruta x(a,w_("\\"),f->nom); if(f->at&0x400) continue; if(f->at&0x10) borrarArbol(x); else{ SetFileAttributesW(x,0x80); DeleteFileW(x); } }while(FindNextFileW(h,f)); FindClose(h); } libera(f); RemoveDirectoryW(a); }
// deja la copia del juego igual a la de aca: lo que se saco del creador tambien se va
static void sobrantes(const W* a,const W* b){ Busca* f=(Busca*)VirtualAlloc(0,sizeof(Busca)*2,0x3000,4); H h=FindFirstFileW(Ruta(b,w_("\\*")),f); if(h!=(H)-1){ do{ if(f->nom[0]=='.'&&(!f->nom[1]||f->nom[1]=='.')) continue; Ruta x(a,w_("\\"),f->nom),y(b,w_("\\"),f->nom); if(f->at&0x400) continue; if(f->at&0x10){ if(hay(x)) sobrantes(x,y); else borrarArbol(y); } else if(!hay(x)){ SetFileAttributesW(y,0x80); DeleteFileW(y); } }while(FindNextFileW(h,f)); FindClose(h); } libera(f); }
static bool iguales(const W* a,const W* b){ u32 n=0,m=0; char *x=leer(a,&n),*y=leer(b,&m); bool r=x&&y&&n==m; for(u32 i=0;r&&i<n;i++) if(x[i]!=y[i]) r=false; libera(x); libera(y); return r; }
#include "preparar.h"
#include "fotos.h"
#include "botones.h"
#include "receta.h"
#include "ada.h"
static volatile bool g_armando=false,g_armo=false;
static u32 hiloPrepara(void*){ hiloFotos(0); g_armando=true; recetas(); armasAda(); g_armando=false; if(g_recHechos||g_recMal) g_armo=true; return 0; }      // al abrir: las fotos y los mapas que falten
static void esperaPrepara(){ if(!g_fsHilo) return; if(g_armando) avisar("Ultimate Mercenaries está preparando los mapas con tu juego…",0); WaitForSingleObject(g_fsHilo,300000); }
static bool avisaMapas(){ if(g_recMal){ avisar("Ultimate Mercenaries no pudo preparar algunos mapas: los archivos del juego no son los esperados.",2); return true; } if(g_recHechos){ avisar("Ultimate Mercenaries preparó los mapas con tu juego.",0); return true; } return false; }
// el X3DAudio1_7.dll que esta en el juego, es el de este mod? El de otro no se toca
static bool esNuestro(const W* p){ u32 n=0; char* b=leer(p,&n); static const char T[]="mercenario.log"; bool r=false; for(u32 i=0;b&&!r&&i+14<=n;i++){ int k=0; while(k<14&&b[i+k]==T[k]) k++; r=k==14; } libera(b); return r; }
static const char* instalar(){
    if(!A.hayJuego) return "Ultimate Mercenaries no encuentra el juego. Elige su carpeta en la pestaña Juego."; if(abiertoAhora()) return "El juego ya está abierto. Ciérralo primero.";
    Ruta bin(g_juego,w_("\\Bin32")),me(bin,w_("\\mercenario")),dll(bin,w_("\\X3DAudio1_7.dll")),mia(g_dir,w_("X3DAudio1_7.dll")),per(g_raiz,w_("personajes")),pj(me,w_("\\personajes")); if(!hay(mia)&&g_raiz[0]) mia=Ruta(g_raiz,w_("instalar\\X3DAudio1_7.dll")); static const char* const MAL="Windows no dejó copiar los archivos al juego. Cierra el launcher y ábrelo como administrador."; static const char* const SIN="Falta el archivo del mod, X3DAudio1_7.dll. Si lo quitó el antivirus, aparece en Seguridad de Windows, Historial de protección.";
    if(!hay(mia)) return SIN; if(hay(dll)&&!esNuestro(dll)) return "Ya hay otro mod con el archivo X3DAudio1_7.dll. Se deja como está.";
    armasAda(); CreateDirectoryW(me,0); if(g_raiz[0]&&hay(per)){ if(!copiarArbol(per,pj)) return MAL; sobrantes(per,pj); }
    recetas(); W dm[LP]; if(dirMapas(dm)){ Ruta mm(me,w_("\\mapas")); if(!copiarArbol(dm,mm)) return MAL; sobrantes(dm,mm); } if(!iguales(mia,dll)){ SetFileAttributesW(dll,0x80); if(!CopyFileW(mia,dll,0)){ u32 e=GetLastError(); return e==225||e==226||!hay(mia)?SIN:MAL; } } if(!guardarTodo()) return MAL; preparar(); botones(); caras(); granadasOriginal(); if(!hay(dll)) return SIN; return 0; }
// saca el mod del juego. Quedan los records y los ajustes; lo demas se vuelve a copiar al pulsar Jugar
static const char* quitar(){
    if(!A.hayJuego) return "Ultimate Mercenaries no encuentra el juego. Elige su carpeta en la pestaña Juego."; if(abiertoAhora()) return "El juego ya está abierto. Ciérralo primero.";
    Ruta bin(g_juego,w_("\\Bin32")),dll(bin,w_("\\X3DAudio1_7.dll")); if(hay(dll)&&esNuestro(dll)){ SetFileAttributesW(dll,0x80); if(!DeleteFileW(dll)) return "Windows no dejó quitar el mod. Cierra el launcher y ábrelo como administrador."; }
    static const W* const C_[]={w_("personajes"),w_("mapas"),w_("fotos"),w_("_preparado")}; for(auto c:C_){ Ruta d(bin,w_("\\mercenario\\"),c); if(hay(d)) borrarArbol(d); } static const W* const F_[]={w_("mercenario\\prueba.txt"),w_("mercenario\\pase.txt"),w_("mercenario.log"),w_("mercenario_anterior.log"),w_("mercenario_anterior2.log")}; for(auto f:F_) DeleteFileW(Ruta(bin,w_("\\"),f)); return 0; }
static u32 hiloQuitar(void*){ esperaPrepara(); const char* e=quitar(); if(e) avisar(e,2); else avisar("El mod ya no está en el juego. Si pulsas Jugar, se instala de nuevo.",0); A.ocupado=false; return 0; }
static void pl_quitar(){ if(A.ocupado) return; static u32 t=0; if(!t||pl_ms()-t>9000){ t=pl_ms(); avisar("Pulsa Quitar de nuevo para sacar el mod del juego. Los personajes, los mapas y los récords quedan guardados.",1); return; } t=0; A.ocupado=true; H h=CreateThread(0,0,hiloQuitar,0,0,0); if(h) CloseHandle(h); else A.ocupado=false; }
// el permiso para que el mod se despierte: vale una sola vez y por media hora (ver pase() en mercenario.cpp)
IMP void GetSystemTimeAsFileTime(void*);
static bool dejaPase(){ u32 f[2]={0,0}; GetSystemTimeAsFileTime(f); u32 h=(f[1]<<9)|(f[0]>>23); char t[40]="hora = ",d[12]; int n=0; do d[n++]=(char)('0'+h%10); while(h/=10); u32 k=largo(t); while(n) t[k++]=d[--n]; t[k]=0; return escribir(Ruta(g_juego,w_("\\Bin32\\mercenario\\pase.txt")),t); }
// Steam abre siempre la carpeta donde tiene instalado el juego ("installdir" de su ficha). Si en el launcher se eligio otra, por ejemplo una copia, pedirselo a Steam abriria la que no es
static bool laDeSteam(){
    char* b=leer(Ruta(g_juego,w_("\\..\\..\\appmanifest_254700.acf"))); if(!b) return false; W d[LP]; d[0]=0;
    for(const char* s=b;*s;s++){ const char *a="\"installdir\"",*q=s; while(*a&&*q==*a){ a++; q++; } if(*a) continue; while(*q==' '||*q=='\t') q++; if(*q!='"') break; q++; char t[LP]; u32 n=0; while(*q&&*q!='"'&&n<LP-1) t[n++]=*q++; t[n]=0; aW(t,d,LP); break; } libera(b);
    u32 fin=0,ini=0; while(g_juego[fin]) fin++; while(fin&&(g_juego[fin-1]=='\\'||g_juego[fin-1]=='/')) fin--; ini=fin; while(ini&&g_juego[ini-1]!='\\'&&g_juego[ini-1]!='/') ini--;
    auto mi=[](W c)->W{ return c>='A'&&c<='Z'?(W)(c+32):c; }; u32 i=0; for(;ini+i<fin;i++) if(mi(g_juego[ini+i])!=mi(d[i])) return false; return i&&!d[i]; }
static bool steamCerrado(){ u32 v=1,n=4; return !RegGetValueW((H)(U64)0x80000001,w_("Software\\Valve\\Steam\\ActiveProcess"),w_("pid"),0x10,0,&v,&n)&&!v; }
static bool abreCopia(){
    SetEnvironmentVariableW(w_("SteamAppId"),w_("254700")); SetEnvironmentVariableW(w_("SteamGameId"),w_("254700")); Ruta bin(g_juego,w_("\\Bin32")),exe(bin,w_("\\bio4.exe")),lin(w_("\""),exe,w_("\""));
    struct{ u32 cb; W *a,*b,*c; u32 v[7],fl; u16 sw,r; void* q; H i,o,e; } si; memset(&si,0,sizeof si); si.cb=104; struct{ H p,t; u32 a,b; } pi; memset(&pi,0,sizeof pi); AllowSetForegroundWindow(0xFFFFFFFF);
    if(!CreateProcessW(exe,lin.s,0,0,0,0,0,bin,&si,&pi)) return false; CloseHandle(pi.t); CloseHandle(pi.p); return true; }
static u32 hiloJugar(void*){ esperaPrepara(); bool copia=!laDeSteam(); const char* e=copia&&steamCerrado()?"Steam está cerrado. Ábrelo y vuelve a pulsar Jugar.":instalar(); if(!e&&!dejaPase()) e="Windows no dejó copiar los archivos al juego. Cierra el launcher y ábrelo como administrador."; if(e) avisar(e,2); else{ avisar("Abriendo Resident Evil 4…",0); if(copia){ if(!abreCopia()) avisar("Windows no dejó abrir el juego de esa carpeta.",2); } else if((U64)ShellExecuteW(0,0,w_("steam://rungameid/254700"),0,0,1)<=32) avisar("Ultimate Mercenaries no pudo abrir Steam.",2); A.sucio=false; } A.ocupado=false; return 0; }
// re4_tweaks es un requisito del mod. Casi siempre es dinput8.dll, pero otros mods usan ese mismo nombre: se busca su nombre adentro del archivo
static bool conTweaks(){
    static const W* const N[]={w_("dinput8.dll"),w_("d3d9.dll"),w_("winmm.dll"),w_("dsound.dll"),w_("version.dll")}; if(hay(Ruta(g_juego,w_("\\Bin32\\re4_tweaks.asi")))||hay(Ruta(g_juego,w_("\\Bin32\\re4_tweaks.dll")))) return true;
    for(auto n:N){ Ruta p(g_juego,w_("\\Bin32\\"),n); if(!hay(p)) continue; u32 t=0; char* b=leer(p,&t); if(!b) return true; bool si=false; static const char T[]="re4_tweaks"; for(u32 i=0;i+10<=t&&!si;i++) if(b[i]=='r'&&b[i+1]=='e'){ u32 k=2; while(k<10&&b[i+k]==T[k]) k++; si=k==10; } libera(b); if(si) return true; }
    return false; }
static void pl_jugar(){ if(A.ocupado) return; static u32 duda=0; static char q[220]; q[0]=0; for(int i=0;i<A.np;i++) if(A.per[i].si&&!A.per[i].armas){ if(q[0]) pega(q,", ",140); pega(q,A.per[i].nom,140); }
    if(q[0]&&A.hayJuego&&(!duda||pl_ms()-duda>9000)){ duda=pl_ms(); pega(q,g_en?" won't show up: the case is missing. Click Play again to continue anyway.":" no va a aparecer: le falta el maletín. Pulsa Jugar de nuevo para seguir de todos modos.",220); avisar(q,1); return; }
    static u32 dv=0; if(A.hayJuego) A.ver=verJuego(g_juego); if(A.hayJuego&&A.ver!=106&&(!dv||pl_ms()-dv>9000)){ dv=pl_ms(); avisar(A.ver==110?"El juego instalado es la versión 1.1.0 y hace falta la 1.0.6. Pulsa Jugar de nuevo para abrirlo igual, sin el mod.":"No se reconoce la versión del juego: hace falta la 1.0.6. Pulsa Jugar de nuevo para probar de todos modos.",1); return; }
    static u32 dt=0; if(A.hayJuego&&A.ver==106&&(!dt||pl_ms()-dt>9000)&&!conTweaks()){ dt=pl_ms(); avisar("Falta re4_tweaks: sin él, algunos enemigos pueden no verse. Instálalo, o pulsa Jugar de nuevo para seguir.",1); return; } dt=0; dv=0; duda=0; A.ocupado=true; H h=CreateThread(0,0,hiloJugar,0,0,0); if(h) CloseHandle(h); else A.ocupado=false; }
static void pl_tamano(Item* t){                         // cambia solo esa linea del personaje
    t->tamG=t->tam; if(!g_raiz[0]) return; W d[LP]; aW(t->dir,d,LP); Ruta p(g_raiz,w_("personajes\\"),d,w_("\\personaje.ini")); u32 n=0; char* b=leer(p,&n); if(!b) return; char* o=(char*)VirtualAlloc(0,n+200,0x3000,4); u32 k=0; bool ya=false; char num[60]="tamano = "; numero(num,t->tam,60); pega(num,"\r\n",60);
    for(char* s=b;*s;){ char* f=s; while(*f&&*f!='\n') f++; if(*f) f++; char* c=s; while(*c==' '||*c=='\t') c++; auto es=[&](const char* w){ char* q=c; while(*w&&*q==*w){ q++; w++; } while(*q==' '||*q=='\t') q++; return !*w&&*q=='='; }; bool tm=es("tamano"),bs=es("base"); if(!tm){ memcpy(o+k,s,f-s); k+=(u32)(f-s); if(f>s&&f[-1]!='\n'){ o[k++]='\r'; o[k++]='\n'; } } if(bs&&!ya&&t->tam!=100){ u32 l=largo(num); memcpy(o+k,num,l); k+=l; ya=true; } s=f; }
    o[k]=0; if(!escribir(p,o)) avisar("No se pudo guardar el tamaño. Comprueba que el personaje no esté abierto en otro programa.",2); libera(b); libera(o); }
static W g_abrir[80];
static u32 hiloCreador(void*){                             // el creador corre escondido y abre su propia ventana
    esperaPrepara();
    W pid[16]; char n[16]=""; numero(n,(int)GetCurrentProcessId(),16); aW(n,pid,16); SetEnvironmentVariableW(w_("RE4_LAUNCHER"),pid); W yo[LP]; GetModuleFileNameW(0,yo,LP); SetEnvironmentVariableW(w_("RE4_EXE"),yo); SetEnvironmentVariableW(w_("RE4_ABRIR"),g_abrir); SetEnvironmentVariableW(w_("RE4_JUEGO"),A.hayJuego?g_juego:0); SetEnvironmentVariableW(w_("RE4_IDIOMA"),g_en?w_("en"):w_("es"));
    Ruta exe(g_raiz,w_("creador\\python\\pythonw.exe")),lin(w_("\""),exe,w_("\" creador.py --ventana")); if(!hay(exe)){ avisar("Faltan archivos del creador (carpeta creador\\python). Vuelve a copiar el mod completo.",2); A.abriendo=false; return 0; } struct{ u32 cb; W *a,*b,*c; u32 v[7],fl; u16 sw,r; void* q; H i,o,e; } si; memset(&si,0,sizeof si); si.cb=104; struct{ H p,t; u32 a,b; } pi; memset(&pi,0,sizeof pi); AllowSetForegroundWindow(0xFFFFFFFF);
    if(!CreateProcessW(exe,lin.s,0,0,0,0x08000000,0,Ruta(g_raiz,w_("creador")),&si,&pi)){ avisar("Windows no dejó abrir el creador.",2); A.abriendo=false; return 0; }
    CloseHandle(pi.t); u32 r=WaitForSingleObject(pi.p,4000),c=0; if(r==0){ GetExitCodeProcess(pi.p,&c); if(c) avisar("El creador no pudo abrir. El motivo quedó en creador\\registro.txt.",2); } CloseHandle(pi.p); if(!c) avisar("Creador abierto. Cuando termines, vuelve aquí y pulsa Jugar.",0); A.abriendo=false; return 0; }
static void pl_creador(const char* d){ if(A.abriendo) return; if(!g_raiz[0]||!hay(Ruta(g_raiz,w_("creador\\creador.py")))){ avisar("El creador no está en esta carpeta. La versión de prueba no lo trae.",2); return; } aW(d,g_abrir,80); A.abriendo=true; avisar("Abriendo el creador…",0); H h=CreateThread(0,0,hiloCreador,0,0,0); if(h) CloseHandle(h); else A.abriendo=false; }
static void acceso(){                                      // una sola vez: acceso directo en el Escritorio
    if(g_acceso||!g_raiz[0]) return; int i=0; while(g_dir[i]&&g_dir[i]==g_raiz[i]) i++; if(g_dir[i]||g_raiz[i]) return; W e[LP],x[LP]; e[0]=0; SHGetFolderPathW(0,0x10,0,0,e); Ruta l(e,w_("\\RE4 Ultimate Mercenaries.lnk")); if(!e[0]) return; g_acceso=true; GetModuleFileNameW(0,x,LP);
    static const u32 CL[4]={0x00021401,0,0xC0,0x46000000},IL[4]={0x000214F9,0,0xC0,0x46000000},IP[4]={0x0000010B,0,0xC0,0x46000000}; void **s=0,**p=0; if(CoCreateInstance(CL,0,1,IL,(void**)&s)<0||!s) return; void** t=*(void***)s; ((int(*)(void*,const W*))t[20])(s,x); ((int(*)(void*,const W*))t[9])(s,g_dir);
    bool ok=((int(*)(void*,const void*,void**))t[0])(s,IP,(void**)&p)>=0&&p&&((int(*)(void*,const W*,int))(*(void***)p)[6])(p,l,1)>=0; if(p) ((u32(*)(void*))(*(void***)p)[2])(p); ((u32(*)(void*))t[2])(s); if(ok) avisar("Se creó un acceso directo en el Escritorio.",0); guardarTodo(); }
static void pl_buscarJuego(){ struct{ H o; H r; W* n; const W* t; u32 fl; void* f; I64 l; int i; } b; memset(&b,0,sizeof b); W n[LP]; b.o=g_ven; b.n=n; b.t=g_en?w_("Pick the Resident Evil 4 folder"):w_("Elige la carpeta de Resident Evil 4"); b.fl=0x41; H id=SHBrowseForFolderW(&b); if(!id) return; W p[LP]; int ok=SHGetPathFromIDListW(id,p); CoTaskMemFree(id); if(!ok) return; for(int k=0;k<2;k++){ if(ponerJuego(p)){ W j[LP]; wc(j,g_juego); guardarTodo(); A.nm=A.np=0; leerTodo(); if(g_fsuyo) ponFotos(); else g_fsHilo=CreateThread(0,0,hiloPrepara,0,0,0); avisar("Listo: Ultimate Mercenaries encontró el juego.",0); return; } u32 m=wl(p); while(m&&p[m]!='\\') m--; p[m]=0; } avisar("Ahí no está Resident Evil 4: tiene que tener dentro Bin32\\bio4.exe.",2); }
static void pl_carpeta(){ ShellExecuteW(g_ven,0,g_juego,0,0,1); }
static void pl_registro(){ Ruta p(g_juego,w_("\\Bin32\\mercenario.log")); if(hay(p)) ShellExecuteW(g_ven,w_("open"),w_("notepad.exe"),Ruta(w_("\""),p,w_("\"")),0,1); else avisar("Todavía no hay registro: se escribe al jugar.",1); }
static void pl_cerrar(){ g_sale=true; } static void pl_minimizar(){ ShowWindow(g_ven,6); }
// ---- ventana ----
static void medida(float s){ int w=(int)(900*s+.5f),h=(int)(800*s+.5f); if(w==C.W&&h==C.H) return; libera(C.p); libera(g_fon); C.S=s; C.W=w; C.H=h; C.p=(u32*)VirtualAlloc(0,(U64)w*h*4,0x3000,4); g_fon=(u32*)VirtualAlloc(0,(U64)w*h*4,0x3000,4); g_fw=0; }
static float escala(int dpi){ Rc r; SystemParametersInfoW(0x30,0,&r,0); float s=dpi/96.f,m=(r.b-r.t-8)/800.f; return s>m?m:s; }
// El mouse solo deja pedido el dibujo: se hace uno solo cuando no quedan mensajes esperando. Antes cada movimiento redibujaba toda la ventana y la animacion se quedaba sin turno
static bool g_pide=false,g_fin=false; static u32 g_dib=0; static volatile bool g_abre=false,g_abOcupa=false;
static u32 hiloAbierto(void*){ g_abre=abiertoAhora(); g_abOcupa=false; return 0; }
static void cuadro(){ g_pide=false; g_dib=GetTickCount(); bool otra=E.solto||E.rueda||E.vk; cuadroUI(); E.apreto=E.solto=false; E.rueda=0; E.letra=0; E.tecla=0; E.vk=0; if(g_relee&&!g_act){ g_relee=false; leerListas(); otra=true; } if(otra) cuadroUI(); if(!g_ven) return; InvalidateRect(g_ven,0,0); if(g_sale){ g_sale=false; DestroyWindow(g_ven); } }
// ---- al cerrar el creador, esta ventana vuelve adelante ----
static bool tiene(const W* s,const W* q){ for(;*s;s++){ int i=0; while(q[i]&&s[i]==q[i]) i++; if(!q[i]) return true; } return false; }
static bool esCreador(H v){ W t[200],c[60]; t[0]=c[0]=0; if(!IsWindowVisible(v)) return false; GetClassNameW(v,c,60); if(!tiene(c,w_("Chrome_WidgetWin"))&&!tiene(c,w_("Mozilla"))) return false; GetWindowTextW(v,t,200); return tiene(t,w_("Creador de personajes"))||tiene(t,w_("Creador de mapas"))||tiene(t,w_("Character creator"))||tiene(t,w_("Map creator")); }
static H g_cre; static int g_sube;
static int busca(H v,I64){ if(!esCreador(v)) return 1; g_cre=v; return 0; }
static void adelante(){
    if(IsIconic(g_ven)) ShowWindow(g_ven,9); SetWindowPos(g_ven,(H)(I64)-1,0,0,0,0,0x43); SetWindowPos(g_ven,(H)(I64)-2,0,0,0,0,0x43); if(GetForegroundWindow()==g_ven) return; BringWindowToTop(g_ven); SetForegroundWindow(g_ven); }      // sube la ventana. Si Windows no le da el teclado, no se lo fuerza
static void cuidaCreador(){                               // con el reloj de la ventana, cinco veces por segundo
    static u32 ult=0; u32 t=GetTickCount(); if(t-ult<200) return; ult=t;
    if(g_sube>0){ g_sube--; if(GetForegroundWindow()==g_ven&&!IsIconic(g_ven)) g_sube=0; else adelante(); }
    if(g_cre&&IsWindow(g_cre)) return; bool habia=g_cre!=0; g_cre=0; EnumWindows(busca,0); if(habia&&!g_cre) g_sube=4; }
static void paso(){                                    // despues de cada mensaje
    if(g_fin||!g_ven||!C.p||IsIconic(g_ven)) return; u32 d=GetTickCount()-g_dib; if(d<12) return; if(A.hoja==0&&A.a.modo==2&&d>=30&&(!A.abierto||E.x>=0||GetForegroundWindow()==g_ven)) g_pide=true;      // sigue aunque la ventana activa sea otra; con el juego adelante descansa
    if(!g_pide) return;
    Msg q; if(d<33&&PeekMessageW(&q,0,0,0,0)) return; cuadro(); if(!g_fin&&g_ven) UpdateWindow(g_ven); }
static I64 proc(H v,u32 m,U64 w,I64 l){
    static bool sigue=false; short X=(short)(l&0xFFFF),Y=(short)(l>>16&0xFFFF);
    switch(m){
    case 0x0F:{ Pint p; H dc=BeginPaint(v,&p); Bmi b; memset(&b,0,sizeof b); b.sz=40; b.w=C.W; b.h=-C.H; b.pl=1; b.bc=32; SetDIBitsToDevice(dc,0,0,C.W,C.H,0,0,0,C.H,C.p,&b,0); EndPaint(v,&p); return 0; }
    case 0x14: return 1;
    case 0x84:{ int p[2]={X,Y}; ScreenToClient(v,p); if(p[1]<30*C.S&&p[0]<(900-92)*C.S&&p[1]>=0) return 2; return 1; }
    case 0x200: if(sigue&&E.x==X/C.S&&E.y==Y/C.S) return 0; E.x=X/C.S; E.y=Y/C.S; if(!sigue){ struct{ u32 s,f; H v; u32 t; } t={24,2,v,0}; TrackMouseEvent(&t); sigue=true; } g_pide=true; return 0;
    case 0x2A3: sigue=false; if(!E.abajo){ E.x=E.y=-100; g_pide=true; } return 0;
    case 0x201: case 0x203: SetCapture(v); E.x=X/C.S; E.y=Y/C.S; E.abajo=E.apreto=true; cuadro(); return 0;
    case 0x202: E.x=X/C.S; E.y=Y/C.S; if(!E.abajo) return 0; cuadroUI(); E.apreto=false; E.abajo=false; E.solto=true; ReleaseCapture(); cuadro(); return 0;
    case 0x215: if(E.abajo){ E.abajo=false; g_act=0; } return 0;
    case 0x20A:{ static int resto=0; int r=(short)(w>>16&0xFFFF); if((r<0)!=(resto<0)) resto=0; resto+=r; E.rueda+=resto/120; resto%=120; if(E.rueda) g_pide=true; return 0; }      // los paneles tactiles mandan de a poquito
    case 0x102: if(w>=32){ E.letra=(u32)w; cuadro(); } return 0;
    case 0x104: if(w!=0x79||!g_foco||g_foco!=g_capta) break;      // F10 llega por aca
    case 0x100: if(g_foco&&g_foco==g_capta){ E.vk=(int)w; cuadro(); return 0; } E.tecla=w==8?T_BORRA:w==13?T_ENTER:w==27?T_ESC:0; if(E.tecla) cuadro(); return 0;
    case 0x20: if((l&0xFFFF)==1){ SetCursor(LoadCursorW(0,(const W*)(U64)(g_mano?32649:32512))); return 1; } break;
    case 0x113:{ static u32 av=0,fase=0; u32 t=GetTickCount(); cuidaCreador(); if(g_armo){ g_armo=false; if(!A.ocupado&&!A.abriendo) avisaMapas(); g_pide=true; } if(g_fsNuevas){ g_fsNuevas=false; ponFotos(); g_pide=true; } if(IsIconic(v)) return 0; bool r=false; if(t-g_ult>1500&&!g_abOcupa){ g_ult=t; g_abOcupa=true; H z=CreateThread(0,0,hiloAbierto,0,0,0); if(z) CloseHandle(z); else g_abOcupa=false; } if(!g_abOcupa&&g_abre!=A.abierto){ A.abierto=g_abre; r=true; } static bool oc=false; if(oc!=(A.ocupado||A.abriendo)){ oc=A.ocupado||A.abriendo; r=true; } if(av!=A.avisoMs||(A.aviso[0]&&t-A.avisoMs<9500&&t/500!=fase)){ av=A.avisoMs; r=true; } if(g_foco&&t/500!=fase&&GetForegroundWindow()==v) r=true; fase=t/500; if(r) g_pide=true; paso(); return 0; }
    case 0x06: if(w&0xFFFF){ leerListas(); if(C.p) cuadro(); } break;            // al volver a la ventana, puede haber personajes nuevos
    case 0x2E0:{ Rc* r=(Rc*)l; medida(escala((int)(w&0xFFFF))); SetWindowPos(v,0,r->l,r->t,C.W,C.H,0x14); cuadro(); return 0; }
    case 0x8001: g_sube=4; return 0;                      // lo pide el creador
    case 0x10: if(A.sucio) guardarTodo(); DestroyWindow(v); return 0;
    case 0x02: g_fin=true; PostQuitMessage(0); return 0; }
    return DefWindowProcW(v,m,w,l); }
// "--preparar": lo pide el creador al probar un mapa. Sin ventana y aunque el launcher este abierto: adapta lo copiado al juego instalado y termina
static bool pidePreparar(){ const W* c=GetCommandLineW(); u32 n=wl(c); static const char T[]="--preparar"; if(n<10) return false; for(u32 i=0;i<10;i++) if(c[n-10+i]!=(W)T[i]) return false; return true; }
extern "C" void entrada(){
    const bool solo=pidePreparar(); g_inst=GetModuleHandleW(0); const W* CN=w_("RE4UltimateMercenaries"); if(!solo){ CreateMutexW(0,0,CN); if(GetLastError()==183){ H o=FindWindowW(CN,0); if(o){ ShowWindow(o,9); SetForegroundWindow(o); } ExitProcess(0); } }
    H u=GetModuleHandleW(w_("user32.dll")); void* f=GetProcAddress(u,"SetProcessDpiAwarenessContext"); if(!f||!((int(*)(I64))f)(-4)){ f=GetProcAddress(u,"SetProcessDPIAware"); if(f) ((int(*)())f)(); }
    CoInitialize(0); GetModuleFileNameW(0,g_dir,LP); u32 n=wl(g_dir); while(n&&g_dir[n-1]!='\\') n--; g_dir[n]=0; if(hay(Ruta(g_dir,w_("creador\\creador.py")))||(hay(Ruta(g_dir,w_("personajes")))&&hay(Ruta(g_dir,w_("instalar\\X3DAudio1_7.dll"))))) wc(g_raiz,g_dir); else{ wc(g_raiz,g_dir); if(n) n--; while(n&&g_raiz[n-1]!='\\') n--; g_raiz[n]=0; if(!n||!hay(Ruta(g_raiz,w_("creador\\creador.py")))) g_raiz[0]=0; } A.hoja=3; leerTodo(); if(solo){ if(!A.hayJuego) ExitProcess(3); preparar(); ExitProcess(g_prepMal?2:0); } A.abierto=g_abre=abiertoAhora();
    H dc=GetDC(0); int dpi=GetDeviceCaps(dc,88); ReleaseDC(0,dc); medida(escala(dpi)); E.x=E.y=-100; cuadroUI();
    Clase k; memset(&k,0,sizeof k); k.cb=80; k.st=0x20000|8; k.f=proc; k.inst=g_inst; k.ico=k.ic2=LoadIconW(g_inst,(const W*)1); k.cur=LoadCursorW(0,(const W*)(U64)32512); k.nom=CN; RegisterClassExW(&k); Rc r; SystemParametersInfoW(0x30,0,&r,0);
    g_ven=CreateWindowExW(0,CN,w_("RE4 Ultimate Mercenaries"),0x80000000|0x20000|0x80000,r.l+(r.r-r.l-C.W)/2,r.t+(r.b-r.t-C.H)/2,C.W,C.H,0,0,g_inst,0); if(!g_ven) ExitProcess(1);
    H d=LoadLibraryW(w_("dwmapi.dll")); if(d){ auto q=(int(*)(H,u32,const void*,u32))GetProcAddress(d,"DwmSetWindowAttribute"); int v=2; if(q) q(g_ven,33,&v,4); } 
    ShowWindow(g_ven,1); if(A.hayJuego) g_fsHilo=CreateThread(0,0,hiloPrepara,0,0,0); acceso(); cuadro(); UpdateWindow(g_ven); SetTimer(g_ven,1,15,0); Msg m; while(GetMessageW(&m,0,0,0)>0){ TranslateMessage(&m); DispatchMessageW(&m); paso(); } ExitProcess(0); }
