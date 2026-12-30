'use strict';
// la primera vez, las fotos de los objetos se hacen con el juego instalado (obrero_piezas.js)
const Piezas={async lista(){
  const r=await(await fetch('/api/piezas')).json();if(!r.faltan)return;const d=document.createElement('div');d.className='prepara';d.setAttribute('role','status');d.innerHTML='<div><p><i class="gira"></i> <b>Preparando los objetos…</b></p><p>Ultimate Mercenaries saca sus fotos de tu juego. Se hace una sola vez.</p><div class="barra"><i></i></div></div>';document.body.append(d);
  const mal=await new Promise(ok=>{const w=new Worker('obrero_piezas.js');w.onmessage=e=>{if(e.data.van)d.querySelector('.barra i').style.width=100*e.data.van/e.data.de+'%';else{w.terminate();ok(e.data.mal||'')}};w.onerror=()=>{w.terminate();ok('error')};w.postMessage(0)});
  if(!mal){d.remove();return}d.querySelector('div').innerHTML='<p><b>No se pudieron preparar los objetos.</b></p><p>Comprueba que el juego esté bien instalado. Puedes seguir, pero los objetos no se verán.</p><button type="button" class="oro">Seguir</button>';await new Promise(ok=>d.querySelector('button').onclick=ok);d.remove()}};
