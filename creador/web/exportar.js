'use strict';
// exportar e importar, igual en los dos creadores. Se elige donde guardar con la ventana de Windows
const Exp=(()=>{
const manda=async(u,o)=>{let r;try{r=await fetch(u,{headers:{'X-Creador':'1'},...o})}catch{throw Error('El creador se apagó. Cierra esta ventana y ábrelo de nuevo desde el launcher.')}if(!r.ok)throw Error((await r.json()).error);return r};
const peso=n=>n<1048576?Math.max(1,Math.round(n/1024))+' KB':(n/1048576).toFixed(n<10485760?1:0)+' MB';
// true si se guardo, false si se cancelo
async function guarda(e){
  if(!window.showSaveFilePicker){const a=document.createElement('a');a.href='/api/exportado';a.download=e.archivo;document.body.append(a);a.click();a.remove();return'baja'}
  let h;try{h=await showSaveFilePicker({suggestedName:e.archivo,types:[{description:'ZIP',accept:{'application/zip':['.zip']}}]})}catch(x){if(x.name==='AbortError')return false;throw Error('Windows no dejó guardar ahí. Prueba en otra carpeta.')}
  try{const w=await h.createWritable();await w.write(await(await manda('/api/exportado')).blob());await w.close()}catch(x){throw Error('No se pudo guardar el archivo. Prueba en otra carpeta.')}
  return h.name}
return{
  async sale(ruta,titulo,texto){const e=await(await manda('/api/'+ruta+'/exportar',{method:'POST'})).json();estado('');if(!await preguntar(titulo,`${texto} Pesa ${peso(e.bytes)}.`,'Elegir dónde guardarlo'))return;const r=await guarda(e);if(r)avisar(r==='baja'?`Listo: ${e.archivo} quedó en Descargas.`:`Listo: se guardó ${r}.`,1)},
  async entra(tipo,f){if(!/\.zip$/i.test(f.name))throw Error('Elige un archivo ZIP exportado desde Ultimate Mercenaries.');return(await manda('/api/importar/'+tipo,{method:'PUT',body:f})).json()},
  foto:async()=>(await manda('/api/importado')).blob()}})();
