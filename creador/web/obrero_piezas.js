// Las fotos de los objetos y del maletin se hacen con los modelos y las texturas del juego instalado. Una sola vez: el creador las guarda en _piezas
importScripts('datos.js','conversor.js');
const lado=1024,sub=(d,o,n)=>d.subarray(o,o+n);
// objetos que usan el modelo de otro, con sus texturas
const DE={2:1,14:1,4:0,7:0,24:0,32:0,26:0,106:0,9:8,10:8,19:18,20:18,21:18,22:18,28:6,25:6,168:18};
async function baja(q){const r=await fetch('/api/piezas/juego/'+q);if(!r.ok)throw Error((await r.json()).error||'falta');return new Uint8Array(await r.arrayBuffer())}
// un paquete: se abren solo los pedazos que hacen falta
function paquete(d){const I=Conv.lfsInfo(d),o=I?new Uint8Array(I.tot):d,ya=I&&new Uint8Array(I.n),v=new DataView(o.buffer,o.byteOffset,o.byteLength),pide=(a,n)=>{if(!I)return;const l=[];for(let i=a>>16;i<=Math.min(I.n-1,a+n-1>>16);i++)if(!ya[i]){ya[i]=1;l.push(i)}if(l.length)Conv.lfs(d,o,l)};
  return{img(k){pide(0,8);if(k>=v.getUint32(4,true))return null;pide(8+4*k,4);const a=v.getUint32(8+4*k,true);pide(a,16);const n=v.getUint32(a,true);pide(a+16,n);return sub(o,a+16,n)}}}
function pinta(d,tope){                                  // TGA de 24 o 32 bits o DDS, a {w,h,p}: RGBA. Si es mas grande que el tope, se achica
  const v=new DataView(d.buffer,d.byteOffset,d.byteLength);let w,h,p;
  if(String.fromCharCode(...sub(d,0,4))==='DDS '){h=v.getUint32(12,true);w=v.getUint32(16,true);const fo=String.fromCharCode(...sub(d,84,4)),bl=fo==='DXT1'?8:16;let o=128;while(tope&&Math.max(w,h)>tope&&w>4&&h>4&&o+Math.ceil(w/4)*Math.ceil(h/4)*bl*1.25<=d.length){o+=Math.ceil(w/4)*Math.ceil(h/4)*bl;w>>=1;h>>=1}
    p=new Uint8Array(4*w*h);const c5=c=>[(c>>11)*255/31,(c>>5&63)*255/63,(c&31)*255/31];for(let y=0;y<h;y+=4)for(let x=0;x<w;x+=4,o+=bl){const q=o+bl-8,a=v.getUint16(q,true),b=v.getUint16(q+2,true),t=v.getUint32(q+4,true),P=c5(a),S=c5(b),cu=a>b||bl>8,L=cu?[P,S,P.map((z,i)=>(2*z+S[i])/3),P.map((z,i)=>(z+2*S[i])/3)]:[P,S,P.map((z,i)=>(z+S[i])/2),[0,0,0]];
      let al=null;if(fo==='DXT5'){const a0=d[o],a1=d[o+1],A=[a0,a1];for(let i=1;i<(a0>a1?7:5);i++)A.push(a0>a1?((7-i)*a0+i*a1)/7:((5-i)*a0+i*a1)/5);if(a0<=a1)A.push(0,255);al=j=>{const b=16+3*j,k=o+(b>>3);return A[(d[k]|d[k+1]<<8)>>(b&7)&7]}}else if(fo==='DXT3')al=j=>(d[o+(j>>1)]>>4*(j&1)&15)*17;
      for(let j=0;j<16;j++){const X=x+(j&3),Y=y+(j>>2);if(X<w&&Y<h){const i=t>>>2*j&3,z=L[i],k=4*(Y*w+X);p[k]=z[0];p[k+1]=z[1];p[k+2]=z[2];p[k+3]=al?al(j):!cu&&i===3?0:255}}}}
  else{if(d[2]!==2)return null;w=v.getUint16(12,true);h=v.getUint16(14,true);const bp=d[16]/8,ar=d[17]&32,q=18+d[0];p=new Uint8Array(4*w*h);for(let y=0;y<h;y++){let a=q+bp*w*(ar?y:h-1-y),t=4*w*y;for(let x=0;x<w;x++,a+=bp,t+=4){p[t]=d[a+2];p[t+1]=d[a+1];p[t+2]=d[a];p[t+3]=bp===4?d[a+3]:255}}}
  while(tope&&Math.max(w,h)>tope){const W=w>>1,H=h>>1,r=new Uint8Array(4*W*H);for(let y=0;y<H;y++)for(let x=0;x<W;x++)for(let c=0;c<4;c++)r[4*(y*W+x)+c]=p[8*(2*y*W+x)+c]+p[8*(2*y*W+x)+4+c]+p[4*((2*y+1)*w+2*x)+c]+p[4*((2*y+1)*w+2*x+1)+c]>>2;p=r;w=W;h=H}
  return{w,h,p}}
const lienzo=(w,h)=>new OffscreenCanvas(w,h),png=c=>c.convertToBlob({type:'image/png'});
function modelo(b,o){const x=Conv.leerBin(b,o),T=[];let mo=o+b.u32(o+0x1c),t=0;for(let m=0;m<x.mat.length;m++){const s=b.u32(mo+24),ns=b.u32(mo+32);for(let j=0;j<ns;j++){const ti=b.u16(mo+36+4*j),cu=b.u16(mo+38+4*j),n=ti===6?cu-2:ti===5?cu/3:cu/2;for(let q=0;q<n;q++)T[t++]=m}mo+=32+s}x.T=T;return x}
// estos se ven mejor con el modelo que se gira en la mano: que eje va a lo ancho, cual a lo alto y cual hacia adelante. Se agrandan hasta llenar su lugar
const GIRO={16:[1,2,3],17:[1,2,3],62:[1,2,3],71:[1,2,3],82:[-2,1,3],114:[1,2,3]};
function dibuja(x,tx,w,h,eje){const r=lienzo(w,h),c=r.getContext('2d'),W=2*w,H=2*h,g=lienzo(W,H);g.getContext('2d').putImageData(new ImageData(puntos(x,tx,W,H,eje),W,H),0,0);c.imageSmoothingQuality='high';c.drawImage(g,0,0,w,h);return r}
function puntos(x,tx,W,H,eje){                               // de frente, a 120 puntos por casilla, y el doble de grande para que los bordes salgan suaves
  const im=new Uint8ClampedArray(4*W*H),zb=new Float32Array(W*H).fill(-1e9),U=x.uv;let k=2.4,P=x.pos,cx=0,cy=0;
  if(eje){const Q=new Float32Array(3*x.n);for(let i=0;i<x.n;i++)eje.forEach((e,j)=>Q[3*i+j]=Math.sign(e)*P[3*i+Math.abs(e)-1]);P=Q;const m=[1e9,1e9],M=[-1e9,-1e9];for(let i=0;i<x.n;i++)for(let j=0;j<2;j++){m[j]=Math.min(m[j],P[3*i+j]);M[j]=Math.max(M[j],P[3*i+j])}k=Math.min((W-16)/(M[0]-m[0]),(H-16)/(M[1]-m[1]));cx=(m[0]+M[0])/2;cy=(m[1]+M[1])/2}
  x.F.forEach((f,t)=>{const m=x.mat[x.T[t]];if(!f||!m||m[13]===255&&m[14]!==255&&m[14]!==m[12]&&m[15]===255)return;const g=tx[m[12]];if(!g)return;const X=f.map(i=>(P[3*i]-cx)*k+W/2),Y=f.map(i=>-(P[3*i+1]-cy)*k+H/2),Z=f.map(i=>P[3*i+2]),D=(Y[1]-Y[2])*(X[0]-X[2])+(X[2]-X[1])*(Y[0]-Y[2]);if(Math.abs(D)<1e-6)return;
    const e=q=>[0,1,2].map(c=>P[3*f[q]+c]-P[3*f[0]+c]),a=e(1),b=e(2),n=[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]],l=Math.hypot(...n)||1,s=.62+.5*Math.abs((-.35*n[0]+.5*n[1]+.79*n[2])/l);
    const x0=Math.max(0,Math.floor(Math.min(...X))),x1=Math.min(W,Math.ceil(Math.max(...X))+1),y0=Math.max(0,Math.floor(Math.min(...Y))),y1=Math.min(H,Math.ceil(Math.max(...Y))+1);
    for(let y=y0;y<y1;y++)for(let c=x0;c<x1;c++){const px=c+.5,py=y+.5,A=((Y[1]-Y[2])*(px-X[2])+(X[2]-X[1])*(py-Y[2]))/D,B=((Y[2]-Y[0])*(px-X[2])+(X[0]-X[2])*(py-Y[2]))/D,C=1-A-B;if(A<-.002||B<-.002||C<-.002)continue;const z=A*Z[0]+B*Z[1]+C*Z[2],i=y*W+c;if(z<=zb[i])continue;
      let u=A*U[2*f[0]]+B*U[2*f[1]]+C*U[2*f[2]],v=A*U[2*f[0]+1]+B*U[2*f[1]+1]+C*U[2*f[2]+1];u-=Math.floor(u);v-=Math.floor(v);const q=4*(Math.min(g.h-1,v*g.h|0)*g.w+Math.min(g.w-1,u*g.w|0));if(g.p[q+3]<=40)continue;zb[i]=z;im[4*i]=g.p[q]*s;im[4*i+1]=g.p[q+1]*s;im[4*i+2]=g.p[q+2]*s;im[4*i+3]=255}});
  return im}
// el maletin vacio: la foto del de HUNK, con las casillas de abajo copiadas encima de las que ocupan sus cosas
const YS=[118,201,285,370,456,543,626],yDe=q=>{const i=Math.min(5,Math.max(0,Math.floor(q)));return YS[i]+(YS[i+1]-YS[i])*(q-i)},xDe=(c,q)=>{const y=yDe(q),l=165-(y-118)*.0915,r=1170+(y-118)*.012;return l+(r-l)*c/10};
// Las del HD Project son otra foto: de frente, con las casillas parejas (112,1 x 107 desde 84,97). Se reconoce porque llega hasta la esquina
function maletinHD(a){const W=a.w,d=Uint8ClampedArray.from(a.p),S=a.p;for(let y=92;y<345;y++)for(let x=60;x<1236;x++){const e=Math.min(1,(y-91)/5,(345-y)/8,(x-59)/3,(1236-x)/3);if(y<97)continue;for(let k=0;k<3;k++){const t=4*(y*W+x)+k;d[t]=S[t]*(1-e)+S[4*((y+321)*W+x)+k]*e}}
  for(let y=50;y<97;y++)for(let k=0;k<3;k++){let s=0;for(let x=800;x<1100;x++)s+=S[4*(y*W+x)+k];for(let x=150;x<790;x++)d[4*(y*W+x)+k]=s/300;for(let x=1100;x<1200;x++)d[4*(y*W+x)+k]=s/300}
  const g=lienzo(a.w,a.h);g.getContext('2d').putImageData(new ImageData(d,a.w,a.h),0,0);return g}
function maletin(a,b){if(a.p[4*(5*a.w+5)+3]>200)return maletinHD(a);const W=a.w,d=Float32Array.from(a.p),S=a.p;
  for(const dc of[0,5]){const sc=dc,sr=3,w=5,h=2.5,dr=0,Y0=yDe(dr)|0,Y1=(yDe(dr+h)|0)+3;for(let y=Y0;y<Y1;y++){let i=0;while(i<5&&YS[i+1]<=y)i++;const q=i+(y-YS[i])/(YS[i+1]-YS[i]),sq=q-dr+sr,j=Math.max(0,Math.min(5,Math.floor(sq+1e-9))),sy=Math.min(766,Math.max(0,YS[j]+(YS[j+1]-YS[j])*(sq-j))),xa=xDe(0,q),xb=xDe(10,q),A=xDe(0,sq),B=xDe(10,sq),p0=xDe(dc,q)-5|0,p1=xDe(dc+w,q)+5|0,n=p1-p0;
    for(let x=p0;x<p1;x++){const c=(x-xa)/(xb-xa)*10,sx=Math.max(0,Math.min(1278,A+(B-A)*(c-dc+sc)/10)),ix=sx|0,fx=sx-ix,iy=sy|0,fy=sy-iy,m=x-p0,e=Math.min(1,Math.min(m,n-1-m)/3)*Math.min(1,(y-Y0+1)/3,(Y1-y)/3);for(let k=0;k<3;k++){const o=4*(iy*W+ix)+k,v=(S[o]*(1-fx)+S[o+4]*fx)*(1-fy)+(S[o+4*W]*(1-fx)+S[o+4*W+4]*fx)*fy,t=4*(y*W+x)+k;d[t]=d[t]*(1-e)+v*e}}}}
  for(let y=96;y<119;y++)for(let k=0;k<3;k++){let s=0;for(let x=985;x<1160;x++)s+=b.p[4*(y*b.w+x)+k];for(let x=140;x<1186;x++)d[4*(y*W+x)+k]=s/175}
  const g=lienzo(a.w,a.h);g.getContext('2d').putImageData(new ImageData(Uint8ClampedArray.from(d),a.w,a.h),0,0);return g}
onmessage=async()=>{try{
  const guarda=async(n,c)=>{const b=await png(c),r=await fetch('/api/piezas/'+n,{method:'PUT',headers:{'X-Creador':'1'},body:b});if(!r.ok)throw Error((await r.json()).error||'')};
  const d=Conv.lfs(await baja('objetos')),b=new Conv.Bin(d),e=i=>b.u32(16+4*i),ids=Object.keys(COSA).map(Number),P={},tex={};
  const textura=async(p,i)=>{const k=p+'/'+i;if(!(k in tex)){if(!P[p])P[p]=paquete(await baja('texturas/'+p.toString(16).padStart(8,'0')));const q=P[p].img(i);tex[k]=q?pinta(q,lado):null}return tex[k]};
  let van=0;for(const i of ids){const w=120*COSA[i].w,h=120*COSA[i].h,G=GIRO[i],hx=i.toString(16).padStart(3,'0'),B=G?new Conv.Bin(Conv.lfs(await baja('modelo/'+hx))):b,L=G?new Conv.Bin(Conv.lfs(await baja('piel/'+hx))):b,mo=G?0:e(2*(DE[i]??i)),t=G?0:e(2*(i===151?149:i)+1);      // la ficha del pescado grande apunta a otra imagen
    
    const n=L.u32(t+4),o=L.u32(t+8),tx=[];if(n>9)throw Error('objeto '+i);for(let q=0;q<n;q++){const im=L.u32(t+o+8*q),z=L.u32(t+im+8);tx.push(await textura(L.u32(t+z),L.u32(t+z+4)))}
    let c=dibuja(modelo(B,mo),tx,w,h,G);if(i===70){const r=lienzo(w,h),x=r.getContext('2d');x.translate(w,h);x.rotate(Math.PI);x.drawImage(c,0,0);c=r}await guarda(i+'.png',c);postMessage({van:++van,de:ids.length+1})}
  const M=paquete(await baja('maletin')),a=pinta(M.img(30)),f=pinta(M.img(27));if(!a||!f||a.w!==1280||a.h!==768||f.w!==1280)throw Error('maletin');await guarda('maletin_vacio.png',maletin(a,f));postMessage({ok:1})}catch(x){postMessage({mal:x.message||'error'})}};
