// ---------- el progreso de la carrera, arriba y en el centro ----------
// Usa las mismas letras y la misma imagen que el cartel del Modo Desafio, que nunca estan a la vez
static const char* const ARMA_NOM[ESCALONES]={"Cuchillo","Granada incendiaria","Granada explosiva","Pistola","Punisher","Red9","Blacktail","Matilda","TMP","TMP de HUNK","Escopeta","Escopeta de Ada","Rifle","Antidisturbios","Rifle semi","Striker","Arco","Broken Butterfly","Killer7","Handcannon","Chicago","Ballesta","Lanzaminas","Lanzacohetes","P.R.L. 412"};
static const char* const ARMA_EN[ESCALONES]={"Knife","Incendiary grenade","Hand grenade","Handgun","Punisher","Red9","Blacktail","Matilda","TMP","HUNK's TMP","Shotgun","Ada's shotgun","Rifle","Riot gun","Semi-auto rifle","Striker","Bow","Broken Butterfly","Killer7","Handcannon","Chicago","Bowgun","Mine thrower","Rocket launcher","P.R.L. 412"};
static const char* armaDeCarrera(int i){ return ingles()?ARMA_EN[i]:ARMA_NOM[i]; }
static void alMedio(int tam,int y,const char* s,u32 color){ escribe(tam,(PW-ancho(tam,s,cola(s)))/2,y,s,cola(s),color); }
static void dibujarAvance(){
    memset(g_tga,0,sizeof g_tga); g_tga[2]=2; g_tga[12]=PW&255; g_tga[13]=PW>>8; g_tga[14]=PH&255; g_tga[15]=PH>>8; g_tga[16]=32; g_tga[17]=0x28; if(!letras()) return; char t[96];
    if(g_fin) alMedio(0,2,X("¡CARRERA COMPLETA!","RACE COMPLETE!"),0x7CE07C); else{ join(t,armaDeCarrera(g_orden[g_niv]),"  "); cat(t,(u32)g_van); join(t+slen(t)," / ",""); cat(t,MUERTES); alMedio(0,2,t,0xFFFFFF); }
    enum { PASO=20,AN=PASO-3 }; int x0=(PW-PASO*ESCALONES+3)/2; caja(x0-3,46,x0+PASO*ESCALONES,66,0x000000,190);      // un cuadrito por arma; el de ahora se va llenando
    for(int i=0;i<ESCALONES;i++){ int x=x0+PASO*i,ll=g_fin||i<g_niv?AN:i==g_niv?AN*g_van/MUERTES:0; caja(x,49,x+AN,63,0x4A4A4A,220); if(ll) caja(x,49,x+ll,63,i==g_niv&&!g_fin?0xFFFFFF:0xFFB046,255); }
    if(g_fin) return; join(t,X("Arma ","Weapon "),""); cat(t,(u32)g_niv+1); join(t+slen(t),X(" de "," of "),""); cat(t,ESCALONES); const char* sig=g_niv+1>=ESCALONES?"":g_azarosa?X("sorpresa","surprise"):armaDeCarrera(g_orden[g_niv+1]); if(*sig){ join(t+slen(t),X("  ·  Sigue: ","  ·  Next: "),sig); } else join(t+slen(t),X("  ·  ¡La última!","  ·  Last one!"),"");
    alMedio(1,76,t,0xFFB046); }
static void carreraPanel(){
    int b=panelBase(); if(b<0) return; void* m=(void*)(0xC55F08+g_delta); u8* u=((UnitPtrH)a_unitPtr)(m,cartelDe(BASES[b].pl),0x21); if(!u||u[3]!=cartelDe(BASES[b].pl)) return;
    u32 h=0xC4000000u|(g_azarosa?0x10000u:0)|(g_fin?0x20000u:0)|(u32)(g_niv*10+g_van);
    if(h!=g_visto||g_pic[b].shown!=-3){ dibujarAvance(); ((void(__cdecl*)())(0x403C0B+g_delta))(); bool ok=paint(g_pic[b].tex,g_tga,sizeof g_tga); ((void(__cdecl*)())(0x407068+g_delta))(); static bool dije=false; if(!dije){ dije=true; logs(ok?"race: progress on screen":"race: could not draw the progress"); } g_visto=h; g_pic[b].shown=-3; }
    // el centro de la pantalla es el 0 y el borde de arriba el 180; se cuenta desde el medidor de vida, en 230,-110
    *u|=8; *(float*)(u+0x94)=-90.f-230.f; *(float*)(u+0x98)=172.f+110.f; *(float*)(u+0xDC)=180.f; *(float*)(u+0xE0)=45.f; u[0xEC]=u[0xED]=u[0xEE]=u[0xEF]=0xFF; }
