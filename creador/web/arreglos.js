// Lo que muchos modelos sacados de otros juegos traen mal en la cara, y el creador corrige solo al abrirlos. Las dos cosas se pueden deshacer en la pagina.
//  - El pelo va en tiras con una imagen que en su juego era transparente entre mechon y mechon, y esa transparencia se perdio: queda como tablas macizas.
//    Se le rehace el recorte mirando los mechones de la imagen, y las puntas se deshilachan
//  - Una pieza lisa, de un solo color, que en su juego era una sombra o un brillo casi invisible, y maciza tapa los ojos: se saca
(function(G){'use strict';
const gris=f=>{const L=new Float32Array(f.w*f.h);for(let k=0;k<L.length;k++)L[k]=.3*f.d[4*k]+.59*f.d[4*k+1]+.11*f.d[4*k+2];return L};
const medidas=f=>{const L=gris(f);let a=0,b=0,neg=0;for(const x of L){a+=x;b+=x*x;if(x<10)neg++}const n=L.length,m=a/n;let cla=0,cn=0;for(const x of L)if(x>=10){cla+=x;cn++}return{clara:cn?cla/cn:0,luz:m,varia:Math.sqrt(Math.max(0,b/n-m*m)),negro:neg/n,ancho:f.w,alto:f.h}};
function mirar(m,fotos,mats){                          // m: el modelo ya parado y de frente, en milimetros
  let top=0,cx=0,cy=0,cz=0,cn=0;const V=m.V,nv=V.length/3;for(let i=0;i<nv;i++)if(V[3*i+1]>top)top=V[3*i+1];for(let i=0;i<nv;i++)if(V[3*i+1]>top-240){cx+=V[3*i];cy+=V[3*i+1];cz+=V[3*i+2];cn++}const c=[cx/cn,cy/cn,cz/cn];
  const por=new Map;m.F.forEach((t,k)=>{const l=por.get(m.mat[k]);l?l.push(t):por.set(m.mat[k],[t])});const pelo=[],tapa=[];
  for(const[q,F]of por){const f=fotos[q];if(!f||f.alfa||mats[q]?.alfa||F.length>60000)continue;let y0=1e9,y1=-1e9,x0=1e9,x1=-1e9;for(const t of F)for(const i of t){const x=V[3*i],y=V[3*i+1];if(y<y0)y0=y;if(y>y1)y1=y;if(x<x0)x0=x;if(x>x1)x1=x}if(y1<top-300||(y0+y1)/2<top-420)continue;
    const K=new Map,pa=[],de=[],bu=x=>{while(pa[x]!==x)x=pa[x]=pa[pa[x]];return x},id=i=>{const s=Math.round(V[3*i]*20)+','+Math.round(V[3*i+1]*20)+','+Math.round(V[3*i+2]*20)+','+Math.round(m.U[2*i]*2048)+','+Math.round(m.U[2*i+1]*2048);let r=K.get(s);if(r===undefined){r=pa.length;K.set(s,r);pa.push(r);de.push(i)}return r},ed=new Map,T=F.map(t=>t.map(id)),cel=new Uint8Array(16384);let au=0;
    T.forEach((a,z)=>{for(let e=0;e<3;e++){const x=a[e],y=a[(e+1)%3],s=x<y?x*1048576+y:y*1048576+x;ed.set(s,(ed.get(s)||0)+1);const u=bu(x),v=bu(y);if(u!==v)pa[u]=v}const U=F[z].map(i=>[m.U[2*i],m.U[2*i+1]]);au+=Math.abs((U[1][0]-U[0][0])*(U[2][1]-U[0][1])-(U[2][0]-U[0][0])*(U[1][1]-U[0][1]))/2;
      for(let a=0;a<=12;a++)for(let b=0;b<=12-a;b++){const c=12-a-b,u=(U[0][0]*a+U[1][0]*b+U[2][0]*c)/12,v=(U[0][1]*a+U[1][1]*b+U[2][1]*c)/12;cel[(((Math.floor(v*128)%128)+128)%128)*128+((Math.floor(u*128)%128)+128)%128]=1}});
    const islas=pa.reduce((n,_,x)=>n+(bu(x)===x),0);let ab=0;ed.forEach(v=>{if(v===1)ab++});const borde=ab/ed.size,repite=au/Math.max(1e-6,cel.reduce((a,b)=>a+b,0)/16384),M=medidas(f);
    // tiras: muchos pedacitos sueltos y abiertos que usan una y otra vez el mismo lugar de la imagen
    if(M.varia>8&&M.ancho>=64&&M.alto>=64&&repite>=4.5&&borde>=.24&&islas>=6&&F.length/islas<=80&&y0>top-900){
      const is=new Map;de.forEach((i,x)=>{const r=bu(x),l=is.get(r);l?l.push(i):is.set(r,[i])});const cu=[0,0],di=[0,0],ra=[1e9,-1e9,1e9,-1e9];let su=0;for(const l of is.values()){if(l.length<3)continue;const D=l.map(i=>Math.hypot(V[3*i]-c[0],V[3*i+1]-c[1],V[3*i+2]-c[2])),md=D.reduce((a,b)=>a+b)/l.length;for(let e=0;e<2;e++){const W=l.map(i=>m.U[2*i+e]),mw=W.reduce((a,b)=>a+b)/l.length;let lo=1e9,hi=-1e9,s=0,sa=0,sb=0;W.forEach((w,k)=>{lo=Math.min(lo,w);hi=Math.max(hi,w);s+=(w-mw)*(D[k]-md);sa+=(w-mw)**2;sb+=(D[k]-md)**2});ra[2*e]=Math.min(ra[2*e],lo);ra[2*e+1]=Math.max(ra[2*e+1],hi);if(sa&&sb)cu[e]+=l.length*s/Math.sqrt(sa*sb);di[e]+=l.length*(hi-lo)}su+=l.length}
      pelo.push({mat:q,hacia:cu.map(x=>x/su),largo:di.map(x=>x/su),va:ra,negro:M.negro,clara:M.clara});continue}
    // y las que traen los mechones pintados sobre negro: aunque no se repitan, ese negro era el hueco
    if(M.varia>8&&M.negro>.08&&M.clara>30&&borde>=.3&&islas>=4&&F.length/islas<=80&&y0>top-900&&rayada(f)){let ne=0,to=0;const N=vacios(f);for(const t of F)for(let a=0;a<=6;a++)for(let b=0;b<=6-a;b++){const c=6-a-b,u=(m.U[2*t[0]]*a+m.U[2*t[1]]*b+m.U[2*t[2]]*c)/6,v=(m.U[2*t[0]+1]*a+m.U[2*t[1]+1]*b+m.U[2*t[2]+1]*c)/6,x=Math.min(f.w-1,Math.floor((u-Math.floor(u))*f.w)),y=Math.min(f.h-1,Math.floor((v-Math.floor(v))*f.h));to++;ne+=N[y*f.w+x]}if(ne>to*.02&&ne<to*.6){pelo.push({mat:q,fondo:true});continue}}
    // tapa: lisa, chica, abierta, en la cara, con dibujo detras y nada adelante
    if(M.varia<4&&M.luz>60&&F.length<1500&&islas<=6&&borde>=.08&&y1-y0<70&&x1-x0>40&&x1-x0<170&&y0>top-260){
      const pu=de.length>300?de.filter((_,i)=>i%Math.ceil(de.length/300)===0):de,suyos=new Set(F.flat());let ta=0,ad=0;const cerca=[];for(let i=0;i<nv;i++)if(!suyos.has(i)&&V[3*i+1]>y0-10&&V[3*i+1]<y1+10&&V[3*i]>x0-10&&V[3*i]<x1+10)cerca.push(i);
      const tri=[];m.F.forEach((t,k)=>{if(m.mat[k]===q)return;const X=t.map(i=>V[3*i]),Y=t.map(i=>V[3*i+1]);if(Math.max(...Y)<y0||Math.min(...Y)>y1||Math.max(...X)<x0||Math.min(...X)>x1)return;tri.push([t,(fotos[m.mat[k]]&&(fotos[m.mat[k]].med||(fotos[m.mat[k]].med=medidas(fotos[m.mat[k]]))).varia>8)])});
      for(const i of pu){const x=V[3*i],y=V[3*i+1],z=V[3*i+2];let a=false,b=false;for(const[t,dib]of tri){const[A,B,D]=t,ax=V[3*A],ay=V[3*A+1],bx=V[3*B]-ax,by=V[3*B+1]-ay,dx=V[3*D]-ax,dy=V[3*D+1]-ay,de_=bx*dy-dx*by;if(Math.abs(de_)<1e-9)continue;const u=((x-ax)*dy-dx*(y-ay))/de_,v=(bx*(y-ay)-(x-ax)*by)/de_;if(u<0||v<0||u+v>1)continue;const w=V[3*A+2]+u*(V[3*B+2]-V[3*A+2])+v*(V[3*D+2]-V[3*A+2]);if(w>z+1.5&&w<z+60)b=true;else if(dib&&w<z&&w>z-25)a=true}if(b)ad++;else if(a)ta++}
      if(ta>=pu.length*.5&&ad<=pu.length*.35)tapa.push(q)}}
  return{pelo,tapa}}
// el negro de fondo: manchas grandes y parejas. Lo oscuro entre dos pelos no cuenta
function vacios(f){if(f.vac)return f.vac;const{w,h}=f,L=gris(f),n=w*h,N=new Uint8Array(n),vi=new Uint8Array(n),pi=[],mi=n*.0015;for(let i=0;i<n;i++){if(vi[i]||L[i]>=9)continue;const l=[i];vi[i]=1;for(let q=0;q<l.length;q++){const k=l[q],x=k%w;if(x&&!vi[k-1]&&L[k-1]<9){vi[k-1]=1;l.push(k-1)}if(x<w-1&&!vi[k+1]&&L[k+1]<9){vi[k+1]=1;l.push(k+1)}if(k>=w&&!vi[k-w]&&L[k-w]<9){vi[k-w]=1;l.push(k-w)}if(k<n-w&&!vi[k+w]&&L[k+w]<9){vi[k+w]=1;l.push(k+w)}}if(l.length>=mi)for(const k of l)N[k]=1}return f.vac=N}
// pelo: la imagen tiene rayas en una direccion
function rayada(f){const{w,h}=f,L=gris(f),N=vacios(f);let gx=0,gy=0;for(let y=1;y<h-1;y++)for(let x=1;x<w-1;x++){const k=y*w+x;if(N[k]||N[k+1]||N[k+w]||N[k-1]||N[k-w])continue;gx+=Math.abs(L[k+1]-L[k]);gy+=Math.abs(L[k+w]-L[k])}const r=gx/Math.max(1,gy);return r>1.35||r<.74}
const borrosa=(x,w,h,rx,ry)=>{                        // promedio en una caja de 2r+1, con los bordes repetidos
  const una=(x,n,m,paso,salto,r)=>{if(!r)return x;const o=new Float32Array(x.length);for(let j=0;j<m;j++){const b=j*salto,at=i=>x[b+paso*(i<0?0:i>=n?n-1:i)];let s=0;for(let i=-r;i<=r;i++)s+=at(i);for(let i=0;i<n;i++){o[b+paso*i]=s/(2*r+1);s+=at(i+r+1)-at(i-r)}}return o};return una(una(x,w,h,1,w,rx),h,w,w,1,ry)};
const tramo=(x,X,Y)=>{if(x<=X[0])return Y[0];for(let i=1;i<X.length;i++)if(x<=X[i])return Y[i-1]+(Y[i]-Y[i-1])*(x-X[i-1])/(X[i]-X[i-1]);return Y[Y.length-1]};
function recortar(f,p){                                // la misma imagen con el recorte rehecho
  const{w,h}=f,n=w*h,d=new Uint8ClampedArray(f.d),L=gris(f),A=new Float32Array(n);let cer=null;
  if(p.fondo){const N=vacios(f),B=new Float32Array(n);for(let k=0;k<n;k++)B[k]=N[k]?0:1;const S=borrosa(B,w,h,1,1);cer=borrosa(B,w,h,3,3);for(let k=0;k<n;k++)A[k]=N[k]?0:Math.max(0,Math.min(1,S[k]*2.6-1.4))}
  else if(p.negro>.12&&p.clara>35){const S=borrosa(L,w,h,1,1);for(let k=0;k<n;k++)A[k]=Math.max(0,Math.min(1,(S[k]-7)/20))}      // mechones pintados sobre negro: lo negro es el hueco
  else{let gx=0,gy=0;for(let y=0;y<h-1;y+=2)for(let x=0;x<w-1;x+=2){const k=y*w+x;gx+=Math.abs(L[k+1]-L[k]);gy+=Math.abs(L[k+w]-L[k])}const e=gx>=gy?1:0,na=e?w:h,nl=e?h:w,esc=nl/512,anc=na/512;      // e: los mechones van a lo alto (1) o a lo ancho (0)
    const R=(a,l)=>e?[a,l]:[l,a],S=borrosa(L,w,h,...R(0,Math.round(5*esc))),q=[Math.round(26*anc),Math.round(14*esc)],Me=borrosa(L,w,h,...R(...q)),Q=new Float32Array(n);for(let k=0;k<n;k++)Q[k]=(S[k]-Me[k])**2;const D=borrosa(Q,w,h,...R(...q));
    let s=4;const az=()=>(s=(s*1103515245+12345)%2147483648)/2147483648,jx=[];for(let i=0;i<=na/Math.max(2,7*anc)+2;i++)jx.push(az()*.11-.05);const pj=Math.max(2,7*anc);
    // la punta es el lado que queda mas lejos de la cabeza. Si las tiras no recorren la imagen a lo largo, no hay una punta para todas y solo se abren los huecos
    const lo=p.va[2*e],hi=p.va[2*e+1],entera=p.largo[e]>=.45*Math.min(1,hi-lo)&&Math.abs(p.hacia[e])>.15,atras=p.hacia[e]>0,v0=hi-lo<=1.05?lo-Math.floor(lo):0,vl=hi-lo<=1.05?hi-lo:1;
    for(let y=0;y<h;y++)for(let x=0;x<w;x++){const k=y*w+x,a=e?x:y,l=((e?y:x)+.5)/nl;let v=(((l-v0)%1)+1)%1/vl;if(v>1)v=v>1+(1/vl-1)/2?0:1;if(atras)v=1-v;const u=a/pj,i=Math.floor(u),j=jx[i]+(jx[i+1]-jx[i])*(u-i),z=(S[k]-Me[k])/Math.sqrt(Math.max(D[k],4)),co=entera?Math.max(tramo(v+j,[0,.08,.2,.3,.4],[2.2,1.3,.35,-1,-4]),tramo(v+j*.6,[.86,.92,.97,1],[-4,-.9,.5,2])):-1.1;let r=(z-co)*1.8+.5;A[k]=r<.12?0:r>1?1:r}}
  // donde es transparente queda un color parecido al del pelo: si no, los bordes salen oscuros
  let mr=0,mg=0,mb=0,mw=0;for(let k=0;k<n;k++){const a=A[k];mr+=a*d[4*k];mg+=a*d[4*k+1];mb+=a*d[4*k+2];mw+=a}if(mw<n*.02)return null;mr=mr/mw*.75;mg=mg/mw*.75;mb=mb/mw*.75;const mo=Math.max(1,.3*mr+.59*mg+.11*mb);      // mo: por debajo de esa luz es fondo de la imagen, no pelo

  for(let k=0;k<n;k++){const o=cer?A[k]===0?1:Math.max(0,Math.min(1,(.97-cer[k])*2.2)):p.negro>.12&&p.clara>35?Math.max(0,Math.min(1,(60-L[k])/60))*(1-A[k]):Math.max(0,Math.min(.8,(mo-L[k])/mo*1.5));d[4*k]=d[4*k]*(1-o)+mr*o;d[4*k+1]=d[4*k+1]*(1-o)+mg*o;d[4*k+2]=d[4*k+2]*(1-o)+mb*o;d[4*k+3]=255*A[k]}
  return{w,h,d,alfa:true}}
G.Arr={mirar,recortar,medidas}})(typeof self!=='undefined'?self:globalThis);
