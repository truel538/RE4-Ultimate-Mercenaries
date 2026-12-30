// Junta (o cambia) los textos en español de las paginas. Solo mira lo que esta entre comillas, nunca el codigo
const a=require('internal/deps/acorn/acorn/dist/acorn');
// f(texto, tipo) devuelve el reemplazo o undefined
module.exports=function(s,f){
  const cam=[];const seg=(t,ini)=>{if(!/[A-Za-zÁÉÍÓÚÑáéíóúñ]/.test(t))return;const l=t.length-t.trimStart().length,x=t.trim();const r=f(x);if(r!==undefined&&r!==x)cam.push([ini+l,ini+l+x.length,r])};
  const html=(t,ini,e0)=>{                                // e0: 0 en el texto, 1 adentro de una etiqueta, 2 adentro de las comillas de un atributo (lo cortan los ${}). Devuelve como termina
    let e=e0||0,a=0,k=0;const cierra=q=>{if(e===0)seg(t.slice(a,q),ini+a);else if(e===2&&a===0)seg(t.slice(0,q),ini)};
    for(;k<t.length;k++){const c=t[k];
      if(e===0){if(c==='<'&&/[a-z\/!]/i.test(t[k+1]||'')){cierra(k);e=1;a=k}}
      else if(e===1){if(c==='>'){e=0;a=k+1}else if(c==='"'){const m=/(aria-label|title|placeholder|alt)=$/.test(t.slice(0,k));e=2;a=m?-(k+1):-1e9}}
      else if(c==='"'){if(a===0)seg(t.slice(0,k),ini);else if(a>-1e9)seg(t.slice(-a,k),ini-a);e=1;a=-1}}
    if(e===0)seg(t.slice(a),ini+a);else if(e===2){if(a===0)seg(t,ini);else if(a>-1e9)seg(t.slice(-a),ini-a)}return e};
  const walk=(n,pa,k)=>{if(!n||typeof n!=='object')return;if(Array.isArray(n))return n.forEach(x=>walk(x,pa,k));
    if(n.type==='TemplateLiteral'){let e=0;n.quasis.forEach(q=>{e=html(s.slice(q.start,q.end),q.start,e)});n.expressions.forEach(x=>walk(x,n));return}
    if(n.type==='Literal'){if(typeof n.value==='string'&&!(pa&&pa.type==='Property'&&k==='key')){const t=s.slice(n.start+1,n.end-1);if(t.length<3)return;if(/<[a-z\/]/i.test(t))html(t,n.start+1);else seg(t,n.start+1)}return}
    for(const q in n)if(q!=='type'&&n[q]&&typeof n[q]==='object')walk(n[q],n,q)};
  walk(a.parse(s,{ecmaVersion:'latest',sourceType:'script'}));
  return cam};
