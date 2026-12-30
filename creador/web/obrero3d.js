// Lee el modelo de una zona del juego (piezas y texturas) y lo deja listo para dibujar. Va aparte para no trabar la pagina
importScripts('conversor.js');
const sub=(d,o,n)=>d.subarray(o,o+n);
// que imagen del paquete es cada textura del modelo. En el juego original van en orden; el HD Project mueve algunas
function lugares(b,o){const p=o+b.u32(o+8);return imagenes(b,p+b.u32(p))}
// el HD Project tiene las cajas y los barriles en el paquete comun a todas las zonas, el 07000000: esas van con el numero corrido
const COMUN=100000;
function imagenes(b,z){const T=[];try{const n=b.u32(z+4),l=z+b.u32(z+8);if(n>2000)return T;for(let k=0;k<n;k++){const e=z+b.u32(z+b.u32(l+8*k)+8),q=b.u32(e);T.push(b.u32(e+4)+(q===0x07000000?COMUN:0))}}catch{}return T}
function lee(d,b,q){const x=Conv.leerBin(b,q);if(d[q+0x24+3]&0x40&&b.u32(q+0xc))x.col=sub(d,q+b.u32(q+0xc),4*x.n);
  // de que material es cada triangulo
  x.de=[];let mo=q+b.u32(q+0x1c),t=0;for(let m=0;m<x.mat.length;m++){const s=b.u32(mo+24),ns=b.u32(mo+32);let c=0;for(let j=0;j<ns;j++){const ti=b.u16(mo+36+4*j),cu=b.u16(mo+38+4*j);c+=ti===6?cu-2:ti===5?cu/3:cu/2}x.de.push([t,t+=c]);mo+=32+s}return x}
// lo suelto: puertas, cajas, lamparas y adornos (lista ETS, con sus modelos en ETM) y lo que agrega el codigo de la zona (agr: camiones, vagonetas)
function sueltos(d,U,agr){
  const b=U.b,R=[],par=t=>{for(let i=0;i<U.n;i++)if(String.fromCharCode(...sub(d,U.z+16+4*U.n+4*i,3))===t)return U.o(i);return 0},ets=par('ETS'),etm=par('ETM');
  if(ets&&etm){const A={};let o=etm+32;for(let k=b.u32(etm);k>0&&o+64<d.length;k--){const t=b.u32(o);if(t<64)break;let n='';for(let i=o+32;d[i]&&n.length<20;i++)n+=String.fromCharCode(d[i]);A[n]=[o+64,o+t];o+=t}
    for(let i=0,n=b.u16(ets);i<n;i++){const e=ets+16+40*i,h='et'+b.u16(e).toString(16).padStart(2,'0'),m=A[h+'00.bin'];if(!m)continue;let T=null;
      if(A[h+'00.tpl'])T=imagenes(b,A[h+'00.tpl'][0]);
      else if(A[h+'.eff']){let mx=0,mo=m[0]+b.u32(m[0]+0x1c);for(let k=b.u16(m[0]+0x1a);k>0;k--){mx=Math.max(mx,d[mo+12]);mo+=32+b.u32(mo+24)}for(let q=A[h+'.eff'][0],f=A[h+'.eff'][1];q<f&&!T;q+=4)if(b.u32(q)===0x78563412&&b.u32(q+4)>mx&&b.u32(q+4)<500)T=imagenes(b,q)}      // los que se rompen llevan sus imagenes con los pedazos
      const f=k=>b.f(e+4+4*k);R.push({k:'e'+b.u16(e+2),q:m[0],T:T||[],v:[f(6),f(7),f(8),f(3),f(4),f(5),f(0),f(1),f(2)]})}}
  for(const u of agr)for(const[m,t,...v]of u.m)R.push({k:u.k,q:U.o(m),T:imagenes(b,U.o(t)),v:[...v,1,1,1]});return R}
function piezas(d,trozo=[],agr=[]){
  const U=Conv.udas(d),S=[];for(let i=0;i<U.n;i++)if(String.fromCharCode(...sub(d,U.z+16+4*U.n+4*i,3))==='SMD')S.push([d,U.b,U.o(i)]);if(!S.length)throw Error('Esta zona no trae modelo.');
  const L=new Map,caja=[1e9,1e9,1e9,-1e9,-1e9,-1e9];
  // casi todas traen un solo modelo. El bosque del comienzo trae dos, y antes de sus piezas lleva una tabla de grupos: cuantos son y un numero por cada uno
  // y casi todo lo demas (el suelo, los arboles, las casas) esta en cinco archivos aparte, que el juego carga de a poco
  for(const t of trozo){const b=new Conv.Bin(t);S.push([t,b,b.u32(16)])}
  const objs={};
  for(const[d,b,o]of S){const n=b.u16(o+2),bo=o+b.u32(o+4),hechos={},ini=b.u16(o)&0x100?20+4*b.u32(o+16):16,T=lugares(b,o);
  for(let i=0;i<n;i++){const e=o+ini+72*i,k=b.u16(e+36);let x=hechos[k];if(!x)try{x=hechos[k]=lee(d,b,bo+b.u32(bo+4*k))}catch{continue}
    mete(d,b,x,T,[0,4,8,12,16,20,24,28,32].map(q=>b.f(e+q)))}}
  for(const s of sueltos(d,U,agr)){try{mete(d,U.b,lee(d,U.b,s.q),s.T,s.v,s.k)}catch{}}
  function mete(d,b,x,T,[px,py,pz,rx,ry,rz,sx,sy,sz],ob){const va=k=>k in T?T[k]:ob?-1:k,caja_=ob?objs[ob]||(objs[ob]=[1e9,1e9,1e9,-1e9,-1e9,-1e9]):caja,A=Math.cos(rx),D=Math.sin(rx),B=Math.cos(ry),E=Math.sin(ry),K=Math.cos(rz),F=Math.sin(rz);
    const R=[K*B,K*E*D-F*A,K*E*A+F*D,F*B,F*E*D+K*A,F*E*A-K*D,-E,B*D,B*A],vuelta=sx*sy*sz<0;
    x.mat.forEach((m,j)=>{const[t0,t1]=x.de[j];if(t1<=t0)return;const te=va(m[12]),al=m[11]===4&&m[14]!==255?va(m[14]):-1,cl=te+'/'+al+'/'+(ob||'');let g=L.get(cl);if(!g)L.set(cl,g={ob,tex:te,alfa:al,P:[],N:[],U:[],C:[],F:[],n:0});
      const ix=new Map;for(let t=t0;t<t1;t++){const c=x.F[t];if(!c)continue;const r=[];for(const v of c){let q=ix.get(v);if(q===undefined){q=g.n++;ix.set(v,q);const a=x.pos[3*v]*sx,h=x.pos[3*v+1]*sy,w=x.pos[3*v+2]*sz,P=[R[0]*a+R[1]*h+R[2]*w+px,R[3]*a+R[4]*h+R[5]*w+py,R[6]*a+R[7]*h+R[8]*w+pz];g.P.push(...P);for(let z=0;z<3;z++){caja_[z]=Math.min(caja_[z],P[z]);caja_[3+z]=Math.max(caja_[3+z],P[z])}
          const na=x.nor[3*v]/sx,nh=x.nor[3*v+1]/sy,nw=x.nor[3*v+2]/sz,N=[R[0]*na+R[1]*nh+R[2]*nw,R[3]*na+R[4]*nh+R[5]*nw,R[6]*na+R[7]*nh+R[8]*nw],l=Math.hypot(...N)||1;if(!(N[0]||N[1]||N[2]))N[1]=1;g.N.push(N[0]/l*127,N[1]/l*127,N[2]/l*127,0);g.U.push(x.uv[2*v],x.uv[2*v+1]);if(x.col)g.C.push(x.col[4*v+1],x.col[4*v+2],x.col[4*v+3],x.col[4*v]);else g.C.push(255,255,255,255)}r.push(q)}
        vuelta?g.F.push(r[0],r[2],r[1]):g.F.push(...r)}})}
  return{caja,objs,grupos:[...L.values()].map(g=>({ob:g.ob,tex:g.tex,alfa:g.alfa,P:new Float32Array(g.P),N:new Int8Array(g.N),U:new Float32Array(g.U),C:new Uint8Array(g.C),...trozos(g.F,g.P)}))}}
// por pedazos de 12 metros: asi solo se dibuja lo que esta a la vista, y tocar algo es rapido
function trozos(F,P){const n=F.length/3,C=new Map;for(let t=0;t<n;t++){let x=0,z=0;for(let q=0;q<3;q++){x+=P[3*F[3*t+q]];z+=P[3*F[3*t+q]+2]}const k=Math.floor(x/36000)+','+Math.floor(z/36000);(C.get(k)||C.set(k,[]).get(k)).push(t)}
  const r=new Uint32Array(F.length),T=[];let i=0;for(const l of C.values()){const c=[1e9,1e9,1e9,-1e9,-1e9,-1e9],de=i;for(const t of l)for(let q=0;q<3;q++){const v=r[i++]=F[3*t+q];for(let z=0;z<3;z++){const a=P[3*v+z];if(a<c[z])c[z]=a;if(a>c[3+z])c[3+z]=a}}T.push({de,n:i-de,c})}return{F:r,T}}
// sombras pintadas: planos acostados que usan una esquina negra de una imagen cualquiera. En el juego son transparentes
function sombras(z,tex){const L=[];for(const g of z.grupos){if(g.ob||g.alfa>=0||!tex[g.tex])continue;const i=tex[g.tex],m=i.mips?.[0],b=i.fo==='DXT1'?0:8,p=b+8,luz=(u,w)=>{const x=Math.min(i.w-1,Math.floor((u-Math.floor(u))*i.w)),y=Math.min(i.h-1,Math.floor((w-Math.floor(w))*i.h));if(!m){const q=4*(y*i.w+x);return i.rgba[q]+i.rgba[q+1]+i.rgba[q+2]}const q=((y>>2)*Math.max(1,i.w+3>>2)+(x>>2))*p+b,s=c=>(c>>11)*8+(c>>5&63)*4+(c&31)*8;return Math.max(s(m.d[q]|m.d[q+1]<<8),s(m.d[q+2]|m.d[q+3]<<8))};
    const si=[],no=[];for(let t=0;t<g.F.length;t+=3){const v=[g.F[t],g.F[t+1],g.F[t+2]],P=v.map(k=>[g.P[3*k],g.P[3*k+1],g.P[3*k+2]]),U=v.map(k=>[g.U[2*k],g.U[2*k+1]]);let neg=true;for(const[a,c,e]of[[.9,.05,.05],[.05,.9,.05],[.05,.05,.9],[1/3,1/3,1/3]])if(neg&&luz(a*U[0][0]+c*U[1][0]+e*U[2][0],a*U[0][1]+c*U[1][1]+e*U[2][1])>36)neg=false;
      if(neg){const a=P[1].map((x,q)=>x-P[0][q]),c=P[2].map((x,q)=>x-P[0][q]),n=[a[1]*c[2]-a[2]*c[1],a[2]*c[0]-a[0]*c[2],a[0]*c[1]-a[1]*c[0]],l=Math.hypot(...n);if(l&&Math.abs(n[1])/l<.9)neg=false}(neg?si:no).push(...v)}
    if(si.length){L.push({...g,...trozos(si,g.P),sombra:true,P:g.P.slice(),N:g.N.slice(),U:g.U.slice(),C:g.C.slice()});Object.assign(g,trozos(no,g.P))}}z.grupos=z.grupos.filter(g=>g.F.length).concat(L)}
function imagen(d,v,o){
  if(String.fromCharCode(...sub(d,o,4))==='DDS '){const h=v.getUint32(o+12,true),w=v.getUint32(o+16,true),fo=String.fromCharCode(...sub(d,o+84,4)),bl=fo==='DXT1'?8:16,mips=[];let q=o+128,a=w,c=h;for(let k=Math.max(1,v.getUint32(o+28,true));k>0;k--){const n=Math.max(1,a+3>>2)*Math.max(1,c+3>>2)*bl;if(q+n>d.length)break;mips.push({w:a,h:c,d:d.slice(q,q+n)});q+=n;a=Math.max(1,a>>1);c=Math.max(1,c>>1)}return{w,h,fo,mips}}
  if(d[o+2]!==2)return null;const w=v.getUint16(o+12,true),h=v.getUint16(o+14,true),bp=d[o+16]/8,ar=d[o+17]&32,q=o+18+d[o],r=new Uint8Array(4*w*h);for(let y=0;y<h;y++){let a=q+bp*w*(ar?y:h-1-y),t=4*w*y;for(let x=0;x<w;x++,a+=bp,t+=4){r[t]=d[a+2];r[t+1]=d[a+1];r[t+2]=d[a];r[t+3]=bp===4?d[a+3]:255}}return{w,h,rgba:r}}
// las imagenes de una zona pesan hasta 250 MB: se abren solo las que se usan, repartidas entre varios ayudantes
function parte(d,l){                                     // un archivo chico con esos pedazos
  const v=new DataView(d.buffer,d.byteOffset,d.byteLength),I=Conv.lfsInfo(d),n=l.length,t=l.map(i=>Math.min(65536,I.tot-65536*i)),z=l.map((i,k)=>{const c=v.getUint32(24+8*i,true)&1;return Math.min(d.length-I.pos(i),(c?I.largo(i):Math.max(I.largo(i),t[k]))+1&~1)}),r=new Uint8Array(20+8*n+z.reduce((a,b)=>a+b+1&~1,0)),w=new DataView(r.buffer);
  r.set(sub(d,0,20));w.setUint32(8,t.reduce((a,b)=>a+b,0),true);w.setUint32(16,n,true);let o=20+8*n;l.forEach((i,k)=>{w.setUint32(20+8*k,I.largo(i),true);w.setUint32(24+8*k,o-20|v.getUint32(24+8*i,true)&1,true);r.set(sub(d,I.pos(i),z[k]),o);o+=z[k]+1&~1});return r}
async function abrirPack(d,usa){
  const I=Conv.lfsInfo(d);if(!I)return d;const out=new Uint8Array(I.tot),v=new DataView(out.buffer),ya=new Uint8Array(I.n),pide=(a,b,l=[])=>{for(let i=a>>16;i<=Math.min(I.n-1,b-1>>16);i++)if(!ya[i]){ya[i]=1;l.push(i)}return l};
  Conv.lfs(d,out,pide(0,8));const n=v.getUint32(4,true);Conv.lfs(d,out,pide(0,8+4*n));const ini=[...Array(n).keys()].map(k=>v.getUint32(8+4*k,true)),ord=[...new Set(ini),I.tot].sort((a,b)=>a-b),l=[];for(const k of usa)if(k>=0&&k<n)pide(ini[k],ord[ord.indexOf(ini[k])+1],l);l.sort((a,b)=>a-b);
  const c=Math.min(6,(navigator.hardwareConcurrency||2)-1,Math.floor(l.length/150));if(c<2||typeof Worker==='undefined'){Conv.lfs(d,out,l);return out}
  let sig=0;const tanda=Math.ceil(l.length/(c*3)),toma=()=>{const x=l.slice(sig,sig+tanda);sig+=x.length;return x};
  await Promise.all([...Array(c)].map(async()=>{let x=toma();while(x.length){let r=null;try{r=await new Promise((ok,no)=>{const w=new Worker('obrero_lfs.js'),f=m=>{w.terminate();m?ok(m):no()};w.onmessage=e=>f(e.data.ok);w.onerror=()=>f();const b=parte(d,x);w.postMessage(b.buffer,[b.buffer])})}catch{}
    if(r)x.forEach((i,k)=>out.set(sub(r,65536*k,Math.min(65536,I.tot-65536*i)),65536*i));else Conv.lfs(d,out,x);x=toma()}}));      // si un ayudante no pudo, se hace aca
  return out}
onmessage=async e=>{try{const{udas,pack,comun,trozo=[],agr=[]}=e.data,z=piezas(Conv.lfs(new Uint8Array(udas)),trozo.map(t=>Conv.lfs(new Uint8Array(t))),agr),tex={},T=new Set(z.grupos.flatMap(g=>[g.P.buffer,g.N.buffer,g.U.buffer,g.C.buffer,g.F.buffer]));
    if(pack){const todas=[...new Set(z.grupos.flatMap(g=>[g.tex,g.alfa]))];for(const[pq,mas]of[[pack,0],[comun,COMUN]]){const usa=new Set(todas.filter(k=>k>=mas&&k<mas+COMUN).map(k=>k-mas));if(!pq||!usa.size)continue;const d=await abrirPack(new Uint8Array(pq),usa),v=new DataView(d.buffer,d.byteOffset,d.byteLength),n=v.getUint32(4,true);for(const k of usa)if(k<n){const i=imagen(d,v,v.getUint32(8+4*k,true)+16);if(i)tex[k+mas]=i}}sombras(z,tex);for(const k in tex){if(tex[k].rgba)T.add(tex[k].rgba.buffer);tex[k].mips?.forEach(m=>T.add(m.d.buffer))}}
    for(const g of z.grupos)for(const q of [g.P,g.N,g.U,g.C,g.F])T.add(q.buffer);postMessage({ok:{...z,tex}},[...T])}catch(x){postMessage({mal:x.message})}};
