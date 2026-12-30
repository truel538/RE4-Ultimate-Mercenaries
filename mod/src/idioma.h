// ---------- idioma ----------
// Sale del que tiene puesto el juego: 5 es español. En cualquier otro, los textos del mod van en ingles
static bool ingles(){ const u8* s=*(u8**)a_pSys; return s&&s[8]!=5; }
static const char* X(const char* es,const char* en){ return ingles()?en:es; }
static void diceIdioma(){ static int v=-1; const u8* s=*(u8**)a_pSys; if(!s||s[8]==v) return; v=s[8]; logx(ingles()?"language: texts in English, the game uses number ":"language: texts in Spanish, the game uses number ",(u32)v); }
// la version en ingles de una imagen: _comun\\menu_0.png -> _comun\\en\\menu_0.png, y mapa\\nombre.png -> mapa\\nombre_en.png. Si no esta, queda la de siempre
static void enIngles(char* p){
    if(!ingles()) return; char q[720]; u32 n=slen(p),b=n; if(n>700) return; while(b&&p[b-1]!='\\') b--; if(!b) return;
    if(b>7&&ieqn(p+b-7,"_comun\\",7)){ memcpy(q,p,b); q[b]=0; join(q+b,"en\\",p+b); } else{ if(n<4) return; memcpy(q,p,n-4); q[n-4]=0; join(q+n-4,"_en",p+n-4); }
    if(exists(q)) join(p,q,""); }
