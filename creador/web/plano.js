'use strict';
// El plano de una zona: se dibuja visto de arriba con el piso real del juego
const Plano=(()=>{
  const cl=(i,j)=>(i+2048)*4096+(j+2048);
  function abrir(z){const nodos=new Map,N=z.nodos;let x0=1e9,x1=-1e9,z0=1e9,z1=-1e9,ys=[];for(let k=0;k<N.length;k+=3){const c=cl(N[k],N[k+1]);if(!nodos.has(c))nodos.set(c,[]);nodos.get(c).push(N[k+2]);ys.push(N[k+2]);x0=Math.min(x0,N[k]);x1=Math.max(x1,N[k]);z0=Math.min(z0,N[k+1]);z1=Math.max(z1,N[k+1])}
    const P=z.paso;ys.sort((a,b)=>a-b);return{z,P,nodos,D:new Map,x0:x0*P-2500,x1:x1*P+2500,z0:z0*P-2500,z1:z1*P+2500,y0:ys[0],y1:ys[ys.length-1]}}
  // piso transitable mas cercano a un punto
  function cerca(p,x,y,z,dist=2500){let m=null,md=dist*dist;const k=Math.ceil(dist/p.P),a=Math.round(x/p.P),b=Math.round(z/p.P);for(let i=a-k;i<=a+k;i++)for(let j=b-k;j<=b+k;j++)for(const h of p.nodos.get(cl(i,j))||[]){const d=(i*p.P-x)**2+(j*p.P-z)**2+(4*(h-y))**2;if(d<=md){md=d;m=[i,j,h]}}return m}
  // hasta donde se llega caminando
  function gruesa(p,s){const D=new Map,n=cerca(p,s[0],s[1],s[2]);if(!n)return D;const q=[n],k=(a,h)=>a+':'+h;D.set(k(cl(n[0],n[1]),n[2]),0);for(let c=0;c<q.length;c++){const[i,j,y]=q[c];for(const[a,b]of[[1,0],[-1,0],[0,1],[0,-1]]){const e=cl(i+a,j+b);for(const h of p.nodos.get(e)||[])if(Math.abs(h-y)<500&&!D.has(k(e,h))){D.set(k(e,h),0);q.push([i+a,j+b,h])}}}return D}
  // la cuadricula de la zona es de 600 y no ve las puertas angostas: esta es de 200 y mide la distancia a las paredes de verdad
  const E=200,R=260,C=600,BAJO=350,ALTO=1600;
  const seg=(x,z,a,b,c,d)=>{const u=c-a,w=d-b,l=u*u+w*w,t=l?Math.max(0,Math.min(1,((x-a)*u+(z-b)*w)/l)):0;return Math.hypot(a+t*u-x,b+t*w-z)};
  function franja(t,lo,hi){let p=t;for(const[v,s]of[[lo,1],[hi,-1]]){const o=[];for(let i=0;i<p.length;i++){const a=p[i],b=p[(i+1)%p.length],da=(a[1]-v)*s,db=(b[1]-v)*s;if(da>=0)o.push(a);if(da>=0!==db>=0){const f=da/(da-db);o.push([a[0]+f*(b[0]-a[0]),v,a[2]+f*(b[2]-a[2])])}}p=o;if(!p.length)break}return p}
  function fino(p,paredes){
    const T=p.z.tri,pis=new Map,G=new Map,N=new Map,pone=s=>{for(let i=Math.floor((s.x0-R)/C);i<=Math.floor((s.x1+R)/C);i++)for(let j=Math.floor((s.z0-R)/C);j<=Math.floor((s.z1+R)/C);j++){const q=cl(i,j);(G.get(q)||G.set(q,[]).get(q)).push(s)}};
    for(let t=0;t<T.length;t+=9){const a=[T[t],T[t+1],T[t+2]],b=[T[t+3],T[t+4],T[t+5]],c=[T[t+6],T[t+7],T[t+8]],u=[b[0]-a[0],b[1]-a[1],b[2]-a[2]],w=[c[0]-a[0],c[1]-a[1],c[2]-a[2]],n=[u[1]*w[2]-u[2]*w[1],u[2]*w[0]-u[0]*w[2],u[0]*w[1]-u[1]*w[0]],l=Math.hypot(...n);if(!l)continue;
      const s={t:[a,b,c],x0:Math.min(a[0],b[0],c[0]),x1:Math.max(a[0],b[0],c[0]),z0:Math.min(a[2],b[2],c[2]),z1:Math.max(a[2],b[2],c[2]),y0:Math.min(a[1],b[1],c[1]),y1:Math.max(a[1],b[1],c[1])};if((s.x1-s.x0)*(s.z1-s.z0)>4e10)continue;pone(s);
      if(Math.abs(n[1])/l<=.6)continue;const d=(b[2]-c[2])*(a[0]-c[0])+(c[0]-b[0])*(a[2]-c[2]);if(Math.abs(d)<1)continue;
      for(let i=Math.ceil(s.x0/E);i<=s.x1/E;i++)for(let j=Math.ceil(s.z0/E);j<=s.z1/E;j++){const x=i*E,z=j*E,f=((b[2]-c[2])*(x-c[0])+(c[0]-b[0])*(z-c[2]))/d,q=((c[2]-a[2])*(x-c[0])+(a[0]-c[0])*(z-c[2]))/d;if(f<-1e-6||q<-1e-6||f+q>1+1e-6)continue;const e=cl(i,j);(pis.get(e)||pis.set(e,[]).get(e)).push(f*a[1]+q*b[1]+(1-f-q)*c[1])}}
    const muro=(q,y,h)=>pone({q,x0:Math.min(...q.map(v=>v[0])),x1:Math.max(...q.map(v=>v[0])),z0:Math.min(...q.map(v=>v[1])),z1:Math.max(...q.map(v=>v[1])),y0:y,y1:y+Math.max(h,1500)});
    for(const[y,h,q]of p.z.muros||[])muro(q,y,h);for(const w of paredes||[])muro([[w[0],w[1]],[w[2],w[3]]],w[4]-300,3800);
    const libre=(x,z,y)=>{for(const s of G.get(cl(Math.floor(x/C),Math.floor(z/C)))||[]){if(s.y1<y+BAJO||s.y0>y+ALTO||x<s.x0-R||x>s.x1+R||z<s.z0-R||z>s.z1+R)continue;const f=s.q||franja(s.t,y+BAJO,y+ALTO).map(v=>[v[0],v[2]]);if(!f.length)continue;let den=f.length>2,sg=0;for(let i=0;i<f.length;i++){const a=f[i],b=f[(i+1)%f.length];if(seg(x,z,a[0],a[1],b[0],b[1])<R)return false;const c=Math.sign((b[0]-a[0])*(z-a[1])-(b[1]-a[1])*(x-a[0]));if(!c||sg&&c!==sg)den=false;sg=c}if(den)return false}return true};
    for(const[e,l]of pis){l.sort((a,b)=>a-b);const r=[];for(const y of l)if(r.length&&y-r[r.length-1]<120)r[r.length-1]=y;else r.push(y);const i=Math.floor(e/4096)-2048,j=e%4096-2048,o=r.filter(y=>libre(i*E,j*E,y));if(o.length)N.set(e,o)}
    return N}
  // hasta donde se llega caminando, subiendo escaleras de mano, pasando vallas y saltando para abajo
  function llegar(p,s,pl){
    const D=p.D=gruesa(p,s),par=pl?.paredes||[],k=JSON.stringify(par);if(p.fk!==k){p.N=fino(p,par);p.fk=k}const N=p.N,V=p.V=new Map,Q=[];
    const mete=(i,j,h)=>{const e=cl(i,j),l=V.get(e);if(l?.includes(h))return;l?l.push(h):V.set(e,[h]);Q.push([i,j,h])},alla=(x,z,r,f)=>{const a=Math.round(x/E),b=Math.round(z/E),n=Math.ceil(r/E);for(let i=a-n;i<=a+n;i++)for(let j=b-n;j<=b+n;j++)if(Math.hypot(i*E-x,j*E-z)<=r)for(const h of N.get(cl(i,j))||[])f(i,j,h)};
    for(const q of D.keys()){const[e,h]=q.split(':').map(Number);alla((Math.floor(e/4096)-2048)*p.P,(e%4096-2048)*p.P,150,(i,j,y)=>{if(Math.abs(y-h)<150)mete(i,j,y)})}
    if(!Q.length){let m=null;alla(s[0],s[2],1200,(i,j,y)=>{const d=Math.hypot(i*E-s[0],j*E-s[2],4*(y-s[1]));if(!m||d<m[0])m=[d,i,j,y]});if(m)mete(m[1],m[2],m[3])}
    let c=0,n=-1;const L=[...(pl?.sin_escaleras?[]:p.z.escaleras).map(q=>[q[0],q[2],q[1],'e']),...(p.z.bordes||[])];
    while(n!==Q.length){for(;c<Q.length;c++){const[i,j,y]=Q[c];for(const[a,b]of[[1,0],[-1,0],[0,1],[0,-1]])for(const h of N.get(cl(i+a,j+b))||[])if(Math.abs(h-y)<BAJO)mete(i+a,j+b,h)}
      n=Q.length;for(const[x,y,z,t]of L){const l=[];let ar=1e9;if(t==='e')alla(x,z,1050,(i,j,h)=>{if(h>y+1500&&h<ar)ar=h});   // la escalera une su base con el primer piso de arriba, no con lo que haya mas alla
        alla(x,z,t==='e'?1050:900,(i,j,h)=>{if(t==='b'||(t==='e'?Math.abs(h-y)<450||h>=ar&&h<ar+350:Math.abs(h-y)<2500))l.push([i,j,h])});const m=l.filter(q=>V.get(cl(q[0],q[1]))?.includes(q[2]));if(!m.length)continue;const top=Math.max(...m.map(q=>q[2]));for(const q of l)if(t!=='b'||q[2]<=top)mete(...q)}}
    for(const[e,l]of p.nodos){const i=Math.floor(e/4096)-2048,j=e%4096-2048;for(const h of l){const q=e+':'+h;if(!D.has(q)&&(V.get(cl(i*p.P/E,j*p.P/E))||[]).some(y=>Math.abs(y-h)<150))D.set(q,0)}}
    return D.size}
  const llega=(p,i,j,h)=>p.D.has(cl(i,j)+':'+h);
  function llegaA(p,x,y,z){const a=Math.round(x/p.P),b=Math.round(z/p.P);for(let i=a-3;i<=a+3;i++)for(let j=b-3;j<=b+3;j++)for(const h of p.nodos.get(cl(i,j))||[])if(Math.abs(h-y)<2000&&llega(p,i,j,h))return true;const c=Math.round(x/E),d=Math.round(z/E);for(let i=c-9;i<=c+9;i++)for(let j=d-9;j<=d+9;j++)for(const h of p.V?.get(cl(i,j))||[])if(Math.abs(h-y)<2000)return true;return false}
  // el piso que se ve en ese punto con la altura elegida: primero al que se llega, despues el mas alto
  function piso(p,x,z,corte){const a=Math.round(x/p.P),b=Math.round(z/p.P);for(let r=0;r<2;r++){let m=null;for(let i=a-r;i<=a+r;i++)for(let j=b-r;j<=b+r;j++)for(const h of p.nodos.get(cl(i,j))||[]){if(h>corte)continue;const q=(llega(p,i,j,h)?1e7:0)+h-Math.hypot(i*p.P-x,j*p.P-z)*.2;if(!m||q>m[1])m=[h,q]}if(m)return m[0]}return null}
  function pintar(p,corte){
    const T=p.z.tri,an=p.x1-p.x0,la=p.z1-p.z0,e=Math.max(60,Math.max(an,la)/1500),W=Math.ceil(an/e),H=Math.ceil(la/e),A=new Float32Array(W*H).fill(-1e9),L=new Uint8Array(W*H),LU=new Float32Array(W*H),mu=[];
    // que celdas de 600 tienen piso al que se llega, para no buscarlo por cada punto
    const alt=new Map;for(const k of p.D.keys()){const[c,h]=k.split(':').map(Number);if(h<=corte)(alt.get(c)||alt.set(c,[]).get(c)).push(h)}
    const cer=(x,y,z)=>{const a=Math.round(x/p.P),b=Math.round(z/p.P);for(let i=a-1;i<=a+1;i++)for(let j=b-1;j<=b+1;j++){const l=alt.get(cl(i,j));if(l&&Math.hypot(i*p.P-x,j*p.P-z)<760)for(const h of l)if(Math.abs(h-y)<420)return true}return false};
    for(let t=0;t<T.length;t+=9){const x=[T[t],T[t+3],T[t+6]],y=[T[t+1],T[t+4],T[t+7]],z=[T[t+2],T[t+5],T[t+8]],u=[x[1]-x[0],y[1]-y[0],z[1]-z[0]],w=[x[2]-x[0],y[2]-y[0],z[2]-z[0]],n=[u[1]*w[2]-u[2]*w[1],u[2]*w[0]-u[0]*w[2],u[0]*w[1]-u[1]*w[0]],l=Math.hypot(...n);if(!l)continue;
      if(Math.abs(n[1])/l<=.6){if(Math.min(...y)<=corte+1200)mu.push(t);continue}if(Math.min(...y)>corte)continue;
      const X=x.map(v=>(v-p.x0)/e),Z=z.map(v=>(v-p.z0)/e),d=(Z[1]-Z[2])*(X[0]-X[2])+(X[2]-X[1])*(Z[0]-Z[2]);if(Math.abs(d)<1e-6)continue;if((Math.max(...x)-Math.min(...x))*(Math.max(...z)-Math.min(...z))>4e10)continue;
      const i0=Math.max(0,Math.floor(Math.min(...X))),i1=Math.min(W-1,Math.ceil(Math.max(...X))),j0=Math.max(0,Math.floor(Math.min(...Z))),j1=Math.min(H-1,Math.ceil(Math.max(...Z))),s=Math.sign(n[1])||1,luz=(n[0]*s*-.45+n[1]*s*.8+n[2]*s*-.4)/l;
      for(let j=j0;j<=j1;j++)for(let i=i0;i<=i1;i++){const a=((Z[1]-Z[2])*(i-X[2])+(X[2]-X[1])*(j-Z[2]))/d,b=((Z[2]-Z[0])*(i-X[2])+(X[0]-X[2])*(j-Z[2]))/d;if(a<-.001||b<-.001||a+b>1.001)continue;const h=a*y[0]+b*y[1]+(1-a-b)*y[2];if(h>corte)continue;const q=j*W+i;if(L[q]===2&&h<=A[q])continue;const r=cer(p.x0+i*e,h,p.z0+j*e)?2:1;if(r>L[q]||(r===L[q]&&h>A[q])){L[q]=r;A[q]=h;LU[q]=luz}}}
    // paredes y muebles a la altura del cuerpo
    const M=new Uint8Array(W*H);for(const t of mu){const m=Math.max(Math.hypot(T[t]-T[t+3],T[t+2]-T[t+5]),Math.hypot(T[t+3]-T[t+6],T[t+5]-T[t+8]),Math.hypot(T[t]-T[t+6],T[t+2]-T[t+8]),Math.abs(T[t+1]-T[t+4]),Math.abs(T[t+4]-T[t+7])),k=Math.min(260,Math.max(2,Math.ceil(m/(e*1.1))));for(let i=0;i<=k;i++)for(let j=0;j<=k-i;j++){const a=i/k,b=j/k,c=1-a-b,x=Math.round((T[t]*a+T[t+3]*b+T[t+6]*c-p.x0)/e),y=T[t+1]*a+T[t+4]*b+T[t+7]*c,z=Math.round((T[t+2]*a+T[t+5]*b+T[t+8]*c-p.z0)/e);if(x<0||z<0||x>=W||z>=H)continue;const q=z*W+x;if(L[q]&&y>A[q]+300&&y<A[q]+1700)M[q]=1;else if(!L[q])M[q]=2}}
    // un poco mas gruesas, para que se lean de lejos
    const F=M.slice();for(let q=W+1;q<W*H-W-1;q++)if(!M[q]&&(M[q-1]===1||M[q+1]===1||M[q-W]===1||M[q+W]===1))F[q]=L[q]?1:2;
    const c=document.createElement('canvas');c.width=W;c.height=H;const g=c.getContext('2d'),im=g.createImageData(W,H),d=im.data;let a0=1e9,a1=-1e9;for(let q=0;q<W*H;q++)if(L[q]===2){a0=Math.min(a0,A[q]);a1=Math.max(a1,A[q])}const ra=Math.max(1500,a1-a0);
    for(let q=0;q<W*H;q++){const o=4*q;let r=0,v=0,b=0,al=0;if(L[q]){const t=Math.max(0,Math.min(1,(A[q]-a0)/ra));let k=.62+.42*LU[q];const x=q%W,i=x?q-1:q,ar=q>=W?q-W:q;if(L[i]&&Math.abs(A[i]-A[q])>350||L[ar]&&Math.abs(A[ar]-A[q])>350)k*=.6;al=255;if(L[q]===2){r=(96+112*t)*k;v=(88+96*t)*k;b=(82+62*t)*k}else{r=42*k;v=26*k;b=29*k}}if(F[q]&&(L[q]||M[q])){al=255;const s=L[q]===2;r=s?30:18;v=s?17:10;b=s?19:12}d[o]=r;d[o+1]=v;d[o+2]=b;d[o+3]=al}
    g.putImageData(im,0,0);return{c,e}}
  return{abrir,cerca,llegar,llegaA,piso,pintar}})();
