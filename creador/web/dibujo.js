'use strict';
// Todas las imagenes que antes habia que preparar a mano: nombre de la barra de vida, nombre del menu, foto del maletin y pantalla de resultados
const lienzo=(w,h)=>{const c=document.createElement('canvas');c.width=w;c.height=h;return c};
const imagen=u=>new Promise((ok,no)=>{const i=new Image;i.onload=()=>ok(i);i.onerror=()=>no(Error('No se pudo leer esa imagen.'));i.src=u});
const png=c=>new Promise(ok=>c.toBlob(ok,'image/png'));
const fuentes=()=>Promise.all(['Vida','Menu','Cursiva'].map(f=>document.fonts.load('40px '+f)));
function desenfocar(c,s){const o=lienzo(c.width,c.height),x=o.getContext('2d');x.filter=`blur(${s}px)`;x.drawImage(c,0,0);return o}
function umbral(c,a,b){const x=c.getContext('2d'),d=x.getImageData(0,0,c.width,c.height),p=d.data;for(let i=0;i<p.length;i+=4){p[i+3]=Math.max(0,Math.min(255,(p[i+3]-a)*b))}x.putImageData(d,0,0);return c}
function tenir(c,col){const o=lienzo(c.width,c.height),x=o.getContext('2d');x.drawImage(c,0,0);x.globalCompositeOperation='source-in';x.fillStyle=col;x.fillRect(0,0,o.width,o.height);return o}
function achicar(c,w,h){let a=c;while(a.width/2>w){const m=lienzo(Math.round(a.width/2),Math.round(a.height/2)),x=m.getContext('2d');x.imageSmoothingQuality='high';x.drawImage(a,0,0,m.width,m.height);a=m}const o=lienzo(w,h),x=o.getContext('2d');x.imageSmoothingQuality='high';x.drawImage(a,0,0,w,h);return o}
// El mod agranda el cartel hacia la izquierda segun el ancho de la imagen, asi entra el nombre entero. Si es muy largo va en dos renglones
function renglon(t){                                   // un renglon de 64 de alto, a cuatro veces su tamano
  const k=4,H=64,tam=66*k,m=lienzo(1,1).getContext('2d');m.font=tam+'px Vida';const an=m.measureText('A').width*.86,paso=[...t].map(l=>/[ .,'’·-]/.test(l)?an*.55:/[ilIjJ1]/.test(l)?an*.84:an),c=lienzo(Math.ceil(paso.reduce((a,b)=>a+b,0)+90*k),H*k),x=c.getContext('2d');x.font=tam+'px Vida';x.fillStyle='#fff';const alto=x.measureText('A').actualBoundingBoxAscent;let p=25*k;[...t].forEach((l,i)=>{x.fillText(l,p-(/[ilIjJ1]/.test(l)?an*.08:/[.,'’·]/.test(l)?an*.25:0),(H*k+alto)/2);p+=paso[i]});
  const caja=recorte(c),o=lienzo(caja.w+14*k,H*k);o.getContext('2d').drawImage(c,7*k-caja.x,0);return o}
async function nombreVida(t){
  await fuentes();const k=4,al=128;t=t.trim().replace(/\s+/g,' ');let l=[renglon(t)];const letra=(w,h)=>Math.min(26/h,72/w);   // tamano al que se ve la letra en la pantalla
  const pal=t.split(' '),ALTO2=52;if(pal.length>1){let mj=null;for(let i=1;i<pal.length;i++){const d=[pal.slice(0,i),pal.slice(i)].map(x=>renglon(x.join(' '))),w=Math.max(d[0].width,d[1].width);if(!mj||w<mj.w)mj={d,w}}if(letra(mj.w,(64+ALTO2)*k)>1.25*letra(l[0].width,64*k))l=mj.d}
  const W=Math.max(l.length>1?0:128*k/2,...l.map(c=>c.width)),H=(64+ALTO2*(l.length-1))*k,s=lienzo(W,H),y=s.getContext('2d');l.forEach((c,i)=>y.drawImage(c,l.length>1?W-c.width:(W-c.width)/2,ALTO2*k*i));
  const cl=umbral(desenfocar(s,1.6*k),105,8),bo=umbral(desenfocar(cl,3*k),14,9),w=Math.max(128,Math.round(W*al/H)),o=lienzo(w,al),z=o.getContext('2d');z.drawImage(achicar(tenir(bo,'rgb(50,44,28)'),w,al),0,0);z.drawImage(achicar(tenir(cl,'rgb(206,203,197)'),w,al),0,0);return o}
function recorte(c,min=20){const p=c.getContext('2d').getImageData(0,0,c.width,c.height).data;let a=c.width,b=c.height,d=0,e=0;for(let y=0,i=3;y<c.height;y++)for(let x=0;x<c.width;x++,i+=4)if(p[i]>min){if(x<a)a=x;if(x>d)d=x;if(y<b)b=y;if(y>e)e=y}return d<a?{x:0,y:0,w:c.width,h:c.height,vacia:1}:{x:a,y:b,w:d-a+1,h:e-b+1}}
function linea(t,cap){ // letra inclinada y ancha, como la del menu original
  const k=3,m=lienzo(1,1).getContext('2d'); m.font='400px Menu'; const f=400*cap*k/m.measureText('H').actualBoundingBoxAscent,x0=lienzo(1,1).getContext('2d'); x0.font=f+'px Menu'; let L=0; const pos=[...t].map(q=>{const p=L;L+=x0.measureText(q).width+.12*cap*k;return p});
  const H=Math.round(cap*k*2.2),yb=cap*k*1.5,c=lienzo(Math.ceil(L*1.16+H*.6+cap*k),H),x=c.getContext('2d'); x.setTransform(1.16,0,-.3,1,.3*yb+cap*k*.3,0); x.font=f+'px Menu'; x.fillStyle=x.strokeStyle='#fff'; x.lineWidth=Math.max(1,.008*cap*k); [...t].forEach((q,i)=>{x.fillText(q,pos[i],yb);x.strokeText(q,pos[i],yb)});
  const b=recorte(c),o=lienzo(b.w,H); o.getContext('2d').drawImage(c,-b.x,0); return {c:achicar(o,Math.max(1,Math.round(b.w/k)),Math.round(H/k)),b:Math.round(cap*1.5)};
}
async function nombreMenu(t){
  await fuentes(); const W=916,H=1440,M=lienzo(W,H),x=M.getContext('2d'),p=t.trim().split(' '),ps=p.length>1?[p[0],p.slice(1).join(' ')]:p;
  if(ps.length===1){const {c,b}=linea(ps[0],98),w=Math.min(800,c.width);x.drawImage(c,Math.max(20,Math.min(580-(w>>1),W-30-w)),1075-b,w,c.height)}
  else{const a=linea(ps[0],70),b=linea(ps[1],70),w2=Math.min(840,b.c.width),x2=870-w2,w1=Math.min(840,a.c.width);x.drawImage(a.c,Math.max(20,Math.min(x2-120,w2>560?140:x2-120)),1012-a.b,w1,a.c.height);x.drawImage(b.c,Math.max(20,x2),1117-b.b,w2,b.c.height)}
  const g=lienzo(W,H),y=g.getContext('2d'); for(let i=0;i<24;i++){const a=i*Math.PI/12;y.drawImage(M,Math.cos(a)*11,Math.sin(a)*11)} y.drawImage(M,0,0); const bo=umbral(desenfocar(g,4),100,5),o=lienzo(W,H),z=o.getContext('2d'); z.drawImage(tenir(bo,'rgb(18,18,18)'),0,0); z.drawImage(tenir(M,'rgb(200,200,200)'),0,0); return o;
}
// ---------- foto del maletin: las casillas estan apenas en perspectiva ----------
const YS=[118,201,285,370,456,543,626],yDe=q=>{const i=Math.min(5,Math.max(0,Math.floor(q)));return YS[i]+(YS[i+1]-YS[i])*(q-i)},XY=(c,q)=>{const y=yDe(q),a=165-(y-118)*.0915,b=1170+(y-118)*.012;return[a+(b-a)*c/10,y]},XYH=(c,q)=>[84+112.1*c,97+107*q];
async function fotoMaletin(objs){
  await fuentes(); const f=await imagen('img/maletin_vacio.png'),o=lienzo(1280,768),x=o.getContext('2d'); x.drawImage(f,0,0); x.imageSmoothingQuality='high'; const hd=x.getImageData(5,5,1,1).data[3]>200,xy=hd?XYH:XY,le=hd?62:54; if(hd){x.save();x.beginPath();x.rect(56,48,1184,681);x.clip()}
  for(const p of objs){const {w,h}=huella(p),a=xy(p.x,p.y),b=xy(p.x+w,p.y),c=xy(p.x+w,p.y+h),d=xy(p.x,p.y+h);
    x.strokeStyle=hd?'rgb(72,54,42)':'rgb(104,70,52)';x.lineWidth=2;x.beginPath();x.moveTo(...a);x.lineTo(...b);x.lineTo(...c);x.lineTo(...d);x.closePath();x.stroke();
    const im=await imagen(`items/${p.id}.png`),cw=((b[0]-a[0])+(c[0]-d[0]))/2,ch=d[1]-a[1],t=COSA[p.id],ew=p.g&1?ch:cw,eh=p.g&1?cw:ch; x.save(); x.translate((a[0]+b[0]+c[0]+d[0])/4,(a[1]+d[1])/2); x.rotate(p.g*Math.PI/2); x.filter='brightness(.9)'; x.shadowColor='#000b'; x.shadowBlur=8; x.shadowOffsetX=5; x.shadowOffsetY=6; const s=Math.min(ew/(t.w*120),eh/(t.h*120))*.95; x.drawImage(im,-t.w*60*s,-t.h*60*s,t.w*120*s,t.h*120*s); x.restore();
    {const A=ARMAS[p.id],s=COSA[p.id].bala?''+p.n:A&&A[5]?''+A[5][+p.nivel[0]]:'';if(s){x.font=le+'px Cursiva';const by=hd?Math.min(c[1],727):c[1];const l=x.measureText(s).width;x.fillStyle='rgb(27,23,24)';x.fillRect(c[0]-l-18,by-le+4,l+14,le-9);x.fillStyle='rgb(178,172,176)';x.fillText(s,c[0]-l-12,by-10)}}}
  if(hd)x.restore();
  const y=lienzo(1280,768),z=y.getContext('2d'); z.drawImage(o,0,0); z.globalCompositeOperation='destination-in'; z.drawImage(f,0,0); return y;
}
// ---------- pantalla de resultados: retrato a la izquierda y luces desenfocadas en los tonos del personaje ----------
function azar(s){return()=>{s|=0;s=s+0x6D2B79F5|0;let t=Math.imul(s^s>>>15,1|s);t=t+Math.imul(t^t>>>7,61|t)^t;return((t^t>>>14)>>>0)/4294967296}}
async function resultado(ret){
  const W=1280,H=720,src=lienzo(ret.width,ret.height);src.getContext('2d').drawImage(ret,0,0);const b=recorte(src),p=achicar(src,60,Math.round(60*src.height/src.width)).getContext('2d').getImageData(0,0,60,Math.round(60*src.height/src.width)).data;
  let s=[0,0,0],n=0;for(let i=0;i<p.length;i+=4)if(p[i+3]>200){const mx=Math.max(p[i],p[i+1],p[i+2]),mn=Math.min(p[i],p[i+1],p[i+2]),w=1+(mx-mn)/40;for(let k=0;k<3;k++)s[k]+=p[i+k]*w;n+=w}
  s=n?s.map(v=>v/n):[90,90,90];const l=(s[0]+s[1]+s[2])/3||1,t1=s.map(v=>Math.round(88*(1+(v/l-1)*.8))),t2=t1.map(v=>Math.round(v*.19));
  const o=lienzo(W,H),x=o.getContext('2d');x.save();x.scale(1,1/1.2);const g=x.createRadialGradient(330,360,0,330,360,900);for(let i=0;i<=10;i++){const t=i/10,q=t*t*(3-2*t);g.addColorStop(t,`rgb(${t1.map((v,k)=>v*(1-q)+t2[k]*q)})`)}x.fillStyle=g;x.fillRect(0,0,W,H*1.2+2);x.restore();
  const R=azar(3);x.save();x.globalCompositeOperation='lighter';x.filter='blur(3px)';for(let i=0;i<26;i++){x.fillStyle=`rgba(255,225,180,${.04+R()*.09})`;x.beginPath();x.arc(R()*W,R()*H*.8,14+R()*46,0,7);x.fill()}x.restore();
  const e=1.15*H/b.h,w=b.w*e,h=b.h*e;x.save();x.imageSmoothingQuality='high';x.shadowColor='#0009';x.shadowBlur=36;x.shadowOffsetX=14;x.shadowOffsetY=10;const ca=achicar(src,Math.round(src.width*e),Math.round(src.height*e));x.drawImage(ca,Math.round(b.x*e),Math.round(b.y*e),Math.round(w),Math.round(h),Math.max(20,350-w/2),32,Math.round(w),Math.round(h));x.restore();return o;
}
// foto cualquiera -> tamaño exacto. El icono sale de la parte de arriba del retrato
async function encajar(img,W,H){if(img.width===W&&img.height===H)return img;const o=lienzo(W,H),x=o.getContext('2d'),s=Math.min(W/img.width,H/img.height),w=img.width*s,h=img.height*s,c=lienzo(img.width,img.height);c.getContext('2d').drawImage(img,0,0);x.imageSmoothingQuality='high';x.drawImage(s<.5?achicar(c,Math.round(w),Math.round(h)):c,(W-w)/2,H-h,w,h);return o}
async function iconoDe(ret){const W=288,H=352,c=lienzo(ret.width,ret.height);c.getContext('2d').drawImage(ret,0,0);const b=recorte(c),alto=Math.min(b.h,b.h*.42),x=c.getContext('2d').getImageData(0,b.y,c.width,Math.max(1,Math.round(alto*.5))).data;let sx=0,n=0;for(let i=3,k=0;i<x.length;i+=4,k++)if(x[i]>120){sx+=k%c.width;n++}const cx=n?sx/n:b.x+b.w/2,an=alto*W/H,o=lienzo(W,H),z=o.getContext('2d');z.imageSmoothingQuality='high';z.drawImage(c,cx-an/2,b.y-alto*.04,an,alto*1.04,0,H*.06,W,H*.94);return o}
