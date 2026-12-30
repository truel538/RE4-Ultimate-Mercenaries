// ---------- el texto de arranque ----------
// Al empezar, Mercenarios escribe "Acaba con tantos Ganados como puedas...". En los modos nuevos dice de que se trata cada uno. El juego busca el texto por
// numero en la lista de la zona, en el idioma puesto: mientras lo busca, ese numero apunta al nuestro. Letras del juego: A 0xA7, a 0xC1, 0 0x83. Los
// controles son 0 empieza, 3 baja de renglon, 8 y 4 pasa de pantalla, 8 y 1 termina
static u16 g_tx[400];
static void textoJuego(const char* s){                   // '/' baja de renglon y '|' pasa de pantalla
    u32 n=0; g_tx[n++]=0; while(*s&&n<390){ u8 c=(u8)*s++; if(c==0xC2&&(u8)*s==0xA1){ s++; g_tx[n++]=0x121; continue; }
        if(c==0xC3){ c=(u8)*s++; g_tx[n++]=c==0xA1?0xEF:c==0xA9?0xF0:c==0xAD?0xF1:c==0xB3?0xF2:c==0xBA?0xF3:c==0xB1?0x10B:0x80; continue; }
        if(c>='A'&&c<='Z') g_tx[n++]=(u16)(0xA7+c-'A'); else if(c>='a'&&c<='z') g_tx[n++]=(u16)(0xC1+c-'a'); else if(c>='0'&&c<='9') g_tx[n++]=(u16)(0x83+c-'0');
        else if(c=='.') g_tx[n++]=0x95; else if(c==',') g_tx[n++]=0x94; else if(c=='!') g_tx[n++]=0x9A; else if(c=='/') g_tx[n++]=3; else if(c=='|'){ g_tx[n++]=8; g_tx[n++]=4; } else g_tx[n++]=0x80; }
    g_tx[n++]=0x80; g_tx[n++]=8; g_tx[n++]=1; }
static const char* ayudaModo(){
    if(!g_modo){ static char t[240]; join(t,X("¡Mata a todos los que puedas/antes de que termine el tiempo!|","Kill as many as you can/before time runs out!|"),""); if(!COMP[g_cDif].cada) join(t+slen(t),X("Los enemigos y los jefes/son los del juego original.","Enemies and bosses/are the ones from the original game."),"");
        else{ join(t+slen(t),X("Cada ","A boss comes every "),""); cat(t,(u32)COMP[g_cDif].cada); join(t+slen(t),X(" muertes viene un jefe./Hasta "," kills./Up to "),""); cat(t,(u32)COMP[g_cDif].tope); join(t+slen(t),X(" enemigos a la vez."," enemies at once."),""); } return t; }
    if(g_modo==1) return g_azarosa?X("Mata 5 enemigos con cada arma/para pasar a la siguiente.|Las armas salen en cualquier orden./¡Completa las 25 antes de que termine el tiempo!","Kill 5 enemies with each weapon/to move on to the next one.|Weapons come in random order./Finish all 25 before time runs out!"):X("Mata 5 enemigos con cada arma/para pasar a la siguiente.|Empiezas con el cuchillo./¡Completa las 25 antes de que termine el tiempo!","Kill 5 enemies with each weapon/to move on to the next one.|You start with the knife./Finish all 25 before time runs out!");
    if(g_modo==2){ static char t[240]; join(t,X("Cumple los retos que van saliendo/para ganar tiempo, armas y balas.|¡Completa los ","Complete the challenges as they come/to earn time, weapons and ammo.|Finish all "),""); cat(t,(u32)desTotal()); join(t+slen(t),X(" retos/antes de que termine el tiempo!"," challenges/before time runs out!"),""); return t; }
    return g_eDif==0?X("Aguanta 5 minutos con vida./Vienen muchos enemigos, y de vez en cuando un jefe.|Cada minuto te llegan suministros./¡No dejes que te maten!","Stay alive for 5 minutes./Lots of enemies, and a boss now and then.|You get supplies every minute./Do not let them kill you!"):g_eDif==1?X("Aguanta 7 minutos con vida./Cada 5 enemigos viene un jefe.|Cada minuto te llegan suministros./¡No dejes que te maten!","Stay alive for 7 minutes./A boss comes every 5 enemies.|You get supplies every minute./Do not let them kill you!"):X("Aguanta 10 minutos con vida./¡Todos los enemigos son jefes!|Cada minuto te llegan suministros./¡No dejes que te maten!","Stay alive for 10 minutes./Every enemy is a boss!|You get supplies every minute./Do not let them kill you!"); }
typedef void(__cdecl* Mens)(u32,u32,u32,u32,u32);
extern "C" void __cdecl hk_mens(u32 id,u32 a,u32 b,u32 c,u32 d){
    Mens f=(Mens)(0x401F55+g_delta); u8* m=*(u8**)(0xC6DD10+g_delta); if((!g_modo&&!comp())||!m){ f(id,a,b,c,d); return; }
    u8* L=m; if(!*(u32*)(0xC6DD24+g_delta)) L=m+*(u32*)(m+4+4**(u32*)(0xC6DD08+g_delta)); if(id>=*(u32*)(L+4)||*(u32*)(L+4)>500){ logs("help: unexpected text list"); f(id,a,b,c,d); return; }
    textoJuego(ayudaModo()); u32* e=(u32*)(L+8+4*id); u32 o=*e; *e=(u32)g_tx-(u32)L; f(id,a,b,c,d); *e=o; logs("help: mode text"); }
extern "C" void __cdecl hk_mens2(u32 id,u32 a,u32 b,u32 c,u32 d){ if(!g_modo&&!comp()) ((Mens)(0x401F55+g_delta))(id,a,b,c,d); }      // "consigue 4 estrellas y desbloquea...": aca no corre
