'use strict';
const huella=o=>{const c=COSA[o.id]||{w:1,h:1};return o.g&1?{w:c.h,h:c.w}:{w:c.w,h:c.h}};
const entra=(objs,o,x,y,menos)=>{const {w,h}=huella(o);if(x<0||y<0||x+w>10||y+h>6)return false;return!objs.some(p=>{if(p===o||p===menos)return false;const q=huella(p);return x<p.x+q.w&&p.x<x+w&&y<p.y+q.h&&p.y<y+h})};
function lugar(objs,o){for(const g of[o.g||0,(o.g||0)^1])for(let y=0;y<6;y++)for(let x=0;x<10;x++){const p={id:o.id,g};if(entra(objs,p,x,y,o))return{x,y,g}}return null}
function acomodar(objs){const r=[];for(const o of objs)if(o.x!=null&&entra(r,o,o.x,o.y)){r.push(o)}for(const o of objs.filter(o=>!r.includes(o)).sort((a,b)=>COSA[b.id].w*COSA[b.id].h-COSA[a.id].w*COSA[a.id].h)){o.g=0;const l=lugar(r,o);if(l){Object.assign(o,l);r.push(o)}}return r}
function girada(o,c){const t=COSA[o.id];return`<img src="items/${o.id}.png" alt="" draggable="false" style="width:${t.w*c}px;height:${t.h*c}px;transform:translate(-50%,-50%) rotate(${o.g*90}deg)">`}
class Maletin{
  constructor(caja,paleta,objs,cambio){this.objs=objs;this.cambio=cambio;this.r=caja;this.sel=null;
    paleta.innerHTML=GRUPOS.map(([t,ids])=>`<section><h3>${t}</h3><div class="g">${ids.map(i=>`<button type="button" class="cosa${COSA[i].w>4?' larga':''}" data-id="${i}" title="${COSA[i].n}: ${COSA[i].w} x ${COSA[i].h} casillas"><img src="items/${i}.png" alt="" draggable="false"><span>${CORTO[i]||COSA[i].n}</span></button>`).join('')}</div></section>`).join('');
    paleta.onpointerdown=e=>{const b=e.target.closest('.cosa');if(b&&e.button===0)this.agarrar(e,{id:+b.dataset.id,g:0,n:1,nivel:'0000'},true)};
    paleta.onclick=e=>{if(e.detail===0){const b=e.target.closest('.cosa');if(b)this.poner({id:+b.dataset.id,g:0,n:1,nivel:'0000'})}};
    caja.onpointerdown=e=>{const b=e.target.closest('.pieza');if(b&&e.button===0)this.agarrar(e,this.objs[+b.dataset.i],false)};
    caja.oncontextmenu=e=>{e.preventDefault();const b=e.target.closest('.pieza');if(b)this.girar(this.objs[+b.dataset.i])};
    caja.ondblclick=e=>{const b=e.target.closest('.pieza');if(b)this.sacar(this.objs[+b.dataset.i])};
    caja.onkeydown=e=>{const b=e.target.closest('.pieza');if(!b)return;const o=this.objs[+b.dataset.i],m={ArrowLeft:[-1,0],ArrowRight:[1,0],ArrowUp:[0,-1],ArrowDown:[0,1]}[e.key];if(m){e.preventDefault();if(entra(this.objs,o,o.x+m[0],o.y+m[1])){o.x+=m[0];o.y+=m[1];this.listo(o)}}else if(e.key==='Delete'||e.key==='Backspace'){e.preventDefault();this.sacar(o)}else if(e.key.toLowerCase()==='r')this.girar(o)};
    this.pintar()}
  get c(){return this.r.clientWidth/10}
  pintar(){const c=this.c;this.r.innerHTML=this.objs.map((o,i)=>{const {w,h}=huella(o),t=COSA[o.id];return`<button type="button" class="pieza${o===this.sel?' sel':''}" data-i="${i}" title="${t.n}" aria-label="${t.n}, columna ${o.x+1}, fila ${o.y+1}" style="left:${o.x*c}px;top:${o.y*c}px;width:${w*c}px;height:${h*c}px">${girada(o,c)}${t.bala?`<span class="n">${o.n}</span>`:''}${o.mano?'<span class="m" title="La lleva en la mano">★</span>':''}</button>`}).join('')}
  listo(o){this.sel=o;this.cambio();this.pintar();const i=this.objs.indexOf(o);if(i>=0)this.r.querySelector(`[data-i="${i}"]`)?.focus({preventScroll:true})}
  poner(o){const l=lugar(this.objs,o);if(!l){avisar('No cabe: no queda lugar para '+COSA[o.id].n+'.');return}Object.assign(o,l);this.objs.push(o);this.listo(o)}
  sacar(o){const i=this.objs.indexOf(o);if(i>=0)this.objs.splice(i,1);this.sel=null;this.cambio();this.pintar()}
  girar(o){const g=o.g;o.g=(g+1)&3;const {w,h}=huella(o);for(const [x,y] of[[o.x,o.y],[Math.min(o.x,10-w),Math.min(o.y,6-h)],[o.x-w+1,o.y],[o.x,o.y-h+1]])if(entra(this.objs,o,x,y)){o.x=x;o.y=y;return this.listo(o)}o.g=g;avisar('Aquí no cabe girado. Muévelo a un lugar con más espacio.')}
  agarrar(e,o,nuevo){e.preventDefault();const x0=e.clientX,y0=e.clientY,c=this.c,ini={x:o.x,y:o.y,g:o.g};let f=null,s=null,dest=null,off={x:.5,y:.5};
    if(!nuevo){const r=this.r.getBoundingClientRect();off={x:(x0-r.left)/c-o.x,y:(y0-r.top)/c-o.y};this.sel=o}
    let px=x0,py=y0;const v={id:o.id,g:o.g},mover=()=>{const {w,h}=huella(v);if(nuevo||off.x>w||off.y>h)off={x:w/2,y:h/2};if(!f){f=document.createElement('div');f.id='fantasma';document.body.append(f);s=document.createElement('div');this.r.append(s);if(!nuevo)this.r.querySelector(`[data-i="${this.objs.indexOf(o)}"]`)?.classList.add('va')}
      f.style.cssText=`width:${w*c}px;height:${h*c}px;left:${px-off.x*c}px;top:${py-off.y*c}px`;f.innerHTML=girada(v,c);const r=this.r.getBoundingClientRect(),x=Math.round((px-r.left)/c-off.x),y=Math.round((py-r.top)/c-off.y),cerca=x>-w&&y>-h&&x<10&&y<6;dest=cerca?{x:Math.max(0,Math.min(10-w,x)),y:Math.max(0,Math.min(6-h,y))}:null;
      s.className='sombra';s.hidden=!dest;if(dest){dest.ok=entra(this.objs,v,dest.x,dest.y,nuevo?null:o);s.classList.toggle('no',!dest.ok);s.style.cssText=`left:${dest.x*c}px;top:${dest.y*c}px;width:${w*c}px;height:${h*c}px`}};
    const mv=ev=>{px=ev.clientX;py=ev.clientY;if(f||Math.hypot(px-x0,py-y0)>5)mover()},gi=ev=>{ev.preventDefault();ev.stopPropagation();v.g=(v.g+1)&3;off={x:99,y:99};mover()},te=ev=>{if(ev.key.toLowerCase()==='r')gi(ev);if(ev.key==='Escape')fin(null)},ru=ev=>{if(f)gi(ev)};
    const fin=ev=>{removeEventListener('pointermove',mv);removeEventListener('pointerup',fin);removeEventListener('pointercancel',fin);removeEventListener('keydown',te,true);removeEventListener('contextmenu',ru,true);removeEventListener('wheel',ru,{capture:true});const movio=!!f;f?.remove();s?.remove();
      if(!ev||ev.type==='pointercancel'){this.pintar();return}if(!movio){if(nuevo)this.poner(o);else this.listo(o);return}
      if(dest?.ok){o.g=v.g;o.x=dest.x;o.y=dest.y;if(nuevo)this.objs.push(o);this.listo(o)}else if(!dest&&!nuevo)this.sacar(o);else{if(dest)avisar('Ahí ya hay algo.');this.pintar()}};
    addEventListener('pointermove',mv);addEventListener('pointerup',fin);addEventListener('pointercancel',fin);addEventListener('keydown',te,true);addEventListener('contextmenu',ru,true);addEventListener('wheel',ru,{capture:true,passive:false})}
}
