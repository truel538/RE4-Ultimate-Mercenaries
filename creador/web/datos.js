'use strict';
// id, nombre, ancho, alto (en casillas). Los tamaños, topes y capacidades salen del ejecutable del juego (1.0.6)
const ARMAS={ // max: potencia, velocidad, recarga, capacidad. cap: balas por nivel. t: cuanto pesa en el balance
35:['Silver Ghost',3,2,4,[6,3,3,6],[10,13,16,19,22,25],1],33:['Punisher',3,2,4,[6,3,3,6],[10,13,16,20,24,28],1.1],37:['Red9',4,2,4,[6,3,3,6],[8,10,12,15,18,22],1.3],39:['Blacktail',3,2,4,[6,3,3,6],[15,18,21,25,30,35],1.2],3:['Matilda',5,2,4,[6,1,3,6],[15,18,21,24,27,30],1.3],
41:['Broken Butterfly',4,2,0,[4,1,3,4],[6,8,10,12],3],42:['Killer7',4,2,0,[3,1,3,3],[7,10,14],3.2],55:['Handcannon',4,2,26,[6,1,3,6],[3,4,5,6,8,10],4.5],
44:['Escopeta',8,2,24,[6,1,3,6],[6,8,10,12,15,18],2],148:['Antidisturbios',8,2,24,[6,1,3,6],[7,9,11,13,15,17],2.3],45:['Striker',5,2,24,[6,1,3,6],[12,14,16,20,24,28],2.7],
46:['Rifle',9,1,7,[6,1,3,6],[5,7,9,12,15,18],2.2],47:['Rifle semiautomático',7,2,7,[6,1,3,6],[10,12,14,17,20,24],2.6],48:['TMP',3,2,32,[6,1,3,6],[30,50,100,150,200,250],1.7],52:['Chicago Typewriter',7,3,106,[6,1,1,6],[20,25,30,35,40,50],4.5],
54:['Lanzaminas',5,2,70,[3,1,2,3],[5,7,10],2.4],53:['Lanzacohetes',8,2,null,null,null,3],65:['P.R.L. 412',7,3,null,null,null,5],
62:['TMP de HUNK',4,2,32,[6,1,3,6],[30,50,100,150,200,250],1.8],71:['Escopeta de Ada',6,2,24,[6,1,3,1],[12],2.2],82:['Arco de Krauser',7,3,114,null,null,2.6],16:['Ballesta de Ada',5,3,17,null,null,3]};
// municion: cantidad inicial normal, maximo por caja
const BALAS={4:['Balas de pistola',30,50],24:['Cartuchos de escopeta',10,15],7:['Balas de rifle',10,10],32:['Balas de TMP',60,100],0:['Balas de Magnum',6,10],26:['Balas de Handcannon',4,10],106:['Balas de Chicago',50,100],70:['Minas',3,5],114:['Flechas',10,20],17:['Flechas de ballesta',5,10]};
const ACC={63:['Silenciador',2,1,[35]],66:['Culata de Red9',3,1,[37]],67:['Culata de TMP',2,2,[48]],68:['Mira de rifle',3,1,[46]],69:['Mira de semiauto.',3,1,[47]],170:['Mira de lanzaminas',2,2,[54]],197:['Mira infrarroja',3,1,[46,47]]};
const NOM={1:['Granada',1,2],2:['Incendiaria',1,2],14:['Cegadora',1,2],5:['Spray',1,2],6:['Hierba verde',1,2],25:['Hierba roja',1,2],28:['Hierba amarilla',1,2],18:['Verde + verde',1,2],19:['Verde x3',1,2],20:['Verde + roja',1,2],22:['Verde + amarilla',1,2],21:['V + R + amarilla',1,2],168:['Roja + amarilla',1,2],8:['Huevo blanco',1,1],9:['Huevo marrón',1,1],10:['Huevo de oro',1,1],149:['Perca americana',1,3],151:['Perca americana grande',2,6]};
const CORTO={4:'Pistola',24:'Escopeta',7:'Rifle',32:'TMP',0:'Magnum',26:'Handcannon',106:'Chicago',70:'Minas',114:'Arco',17:'Ballesta'};
const COSA={};for(const k in ARMAS)COSA[k]={n:ARMAS[k][0],w:ARMAS[k][1],h:ARMAS[k][2],arma:1};for(const k in BALAS)COSA[k]={n:BALAS[k][0],w:k==114||k==17?4:2,h:1,bala:1};for(const k in ACC)COSA[k]={n:ACC[k][0],w:ACC[k][1],h:ACC[k][2],acc:1};for(const k in NOM)COSA[k]={n:NOM[k][0],w:NOM[k][1],h:NOM[k][2]};
const GRUPOS=[['Pistolas',[35,33,37,39,3]],['Magnums',[41,42,55]],['Escopetas',[44,148,45]],['Rifles y automáticas',[46,47,48,52]],['Pesadas',[54,53,65]],['De otros personajes',[62,71,82,16]],['Accesorios',[63,66,67,68,69,197,170]],['Municiones',[4,24,7,32,0,26,106,70,114,17]],['Granadas',[1,2,14]],['Curas',[5,6,25,28,18,19,20,22,168,21]],['Huevos y pescado',[8,9,10,149,151]]];
const AUDIOS=[['golpe','Cuando te golpean','También suena una vez si te quemas.'],['agarre','Cuando te atrapan','Un ganado o un jefe te tiene atrapado.'],['muerte','Cuando te matan',''],['poca_vida','Cuando te queda poca vida','Una vez, al bajar del 25 %. Vuelve a sonar si te curas y bajas de nuevo.'],['curarse','Cuando te curas','Con un spray, una hierba o lo que sea.'],['headshot','Cuando haces un headshot',''],['granada','Cuando lanzas una granada','Las tres clases de granada.'],['racha','Cuando haces una racha','Cada 10 muertes seguidas, con menos de 8 segundos entre una y otra y sin que te golpeen.'],['jefe','Cuando matas a un jefe','Los de la motosierra, el garrador y J.J.'],['respiracion','Cuando respira agitado','Al quedarse quieto con poca vida.'],['esfuerzo','Cuando hace fuerza','Al esquivar, soltarse y otros esfuerzos. Si la dejas vacía, suena la de Patada.'],
['inicio','Cuando empieza la partida','También si reinicias o continúas.'],['reloj','Cuando recoges un reloj','Los de 30, 60 y 90 segundos.'],['poco_tiempo','Cuando queda poco tiempo','A los 30 segundos, cuando el reloj se pone rojo.'],['se_acabo','Cuando se acaba el tiempo','']];
// los golpes con el cuerpo que tiene cada estilo
const GOLPES={leon:[['patada','Patada',''],['suplex','Suplex','']],ada:[['patada','Patada 1','Con el enemigo de frente.'],['patada2','Patada 2','La otra. Si la dejas vacía, suena la 1.']],hunk:[['rompecuello','Rompecuello',''],['patada','Patada','']],krauser:[['patada','Patada doble',''],['rodillazo','Rodillazo','Con el enemigo de rodillas.']],wesker:[['palma','Golpe con la palma',''],['patada','Patada','']]};
const PAGINAS=[['Nexus Mods · Resident Evil 4','https://www.nexusmods.com/residentevil4/mods/top','La más grande. Hace falta una cuenta gratis para descargar.'],['Mods de kreed','https://next.nexusmods.com/profile/kreedyk/mods?gameId=441','Jill, Kasumi y otros personajes muy bien hechos.'],['Foro Resident Evil Modding','https://residentevilmodding.boards.net/board/68/re4-uhd-model-modification','Sección de modelos UHD. Evita los enlaces que pasan por Adfly.']];
const BASES={leon:'Leon',ada:'Ada',hunk:'HUNK',krauser:'Krauser',wesker:'Wesker'};

// ---------- balance automatico ----------
// Cuanto mas fuerte es el conjunto, menos mejoras y menos balas de arranque. Las municiones repetidas rinden menos.
function balancear(objs){
  const as=objs.filter(o=>ARMAS[o.id]),T=as.reduce((s,o)=>s+ARMAS[o.id][6],0),curas=objs.filter(o=>[5,6,18,19,20,21,22,9,10,149,151].includes(o.id)).length;
  const f=T?Math.min(1.25,Math.max(.35,(5.2-.12*Math.max(0,curas-2))/Math.max(T,2.6))):1,vistas={},r=new Map();
  for(const o of objs){
    if(ARMAS[o.id]){ const [, , ,,mx,,t]=ARMAS[o.id]; if(!mx){r.set(o,{n:1,nivel:'0000'});continue}
      const solo=as.length===1?1:0,q=Math.min(.85,Math.max(0,.62*f-(t>=3?.22:0)+(t<=1.3?.12:0)+solo*.1)),e=(m,k)=>Math.max(0,Math.min(m-1,Math.round((m-1)*k)));
      r.set(o,{n:1,nivel:''+e(mx[3],q*.55)+e(mx[2],q*.9)+e(mx[1],q*.8)+e(mx[0],q)}); }
    else if(BALAS[o.id]){ const c=vistas[o.id]=(vistas[o.id]||0)+1,[,base,max]=BALAS[o.id],tiene=as.some(a=>ARMAS[a.id][3]==o.id),x=base*Math.min(1.3,.45+.6*f)*(c===1?1:c===2?.6:.4)*(tiene?1:.5),paso=base>=30?5:1;
      r.set(o,{n:Math.max(1,Math.min(max,Math.round(x/paso)*paso||1)),nivel:'0000'}); }
    else r.set(o,{n:1,nivel:'0000'});
  } return r;
}
