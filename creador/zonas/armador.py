# Zonas del juego: archivos, suelo por donde se puede caminar y reparto de cosas
import struct,math,collections
from piso import Piso
class Zona:
    def __init__(z,d):
        z.d=d; z.s=[]; 
        for k in range(8):
            r=struct.unpack_from('<8I',d,0x20+0x20*k)
            if r[0]==0xffffffff: break
            z.s.append(r)
        o,s=z.s[0][3],z.s[0][1]; n=struct.unpack_from('<I',d,o)[0]; of=struct.unpack_from('<%dI'%n,d,o+16); b=sorted(set(of))+[s]; z.h=d[o+4:o+16]
        z.p=[[d[o+16+4*n+4*i:o+20+4*n+4*i],d[o+of[i]:o+b[b.index(of[i])+1]]] for i in range(n)]
    def i(z,e): return next(k for k,x in enumerate(z.p) if x[0][:3]==e)
    def __getitem__(z,e): return z.p[z.i(e)][1]
    def __setitem__(z,e,v): z.p[z.i(e)][1]=v
    def guardar(z,p):
        assert len(z.s)==2 and z.s[1][0]==4,'cabecera distinta'
        n=len(z.p); pos=(16+8*n+31)//32*32; of=[]; c=b''
        for e,b in z.p: of.append(pos+len(c)); c+=b+b'\0'*(-len(b)%32)
        t=struct.pack('<I',n)+z.h+struct.pack('<%dI'%n,*of)+b''.join(e for e,_ in z.p); t+=b'\0'*(pos-len(t))+c
        o0,o1=z.s[0][3],z.s[1][3]; cab=bytearray(z.d[:o0]); struct.pack_into('<I',cab,0x24,len(t)); struct.pack_into('<I',cab,0x4c,o0+len(t)); open(p,'wb').write(cab+t+z.d[o1:])
# ---------- por donde se puede caminar ----------
PASO=600
class Suelo:
    def __init__(s,sat,muros=(),extra=(),pasos=()):                      # muros: paredes invisibles (evento 0xB) que quedan puestas
        s.ps=Piso(sat); s.ps.t=s.ps.t+list(extra); s.pisos=collections.defaultdict(list); s.pared=collections.defaultdict(list)
        for t in s.ps.t:
            u=[t[1][k]-t[0][k] for k in range(3)]; w=[t[2][k]-t[0][k] for k in range(3)]; n=(u[1]*w[2]-u[2]*w[1],u[2]*w[0]-u[0]*w[2],u[0]*w[1]-u[1]*w[0]); l=math.sqrt(sum(x*x for x in n))
            if not l: continue
            if abs(n[1])/l>.6:                         # piso (o techo, da igual: despues se mira si hay lugar)
                x0,x1=min(q[0] for q in t),max(q[0] for q in t); z0,z1=min(q[2] for q in t),max(q[2] for q in t); a,b,c=t; d=(b[2]-c[2])*(a[0]-c[0])+(c[0]-b[0])*(a[2]-c[2])
                if abs(d)<1 or (x1-x0)*(z1-z0)>4e10: continue
                for i in range(math.ceil(x0/PASO),math.floor(x1/PASO)+1):
                    for j in range(math.ceil(z0/PASO),math.floor(z1/PASO)+1):
                        x,z=i*PASO,j*PASO; p=((b[2]-c[2])*(x-c[0])+(c[0]-b[0])*(z-c[2]))/d; q=((c[2]-a[2])*(x-c[0])+(a[0]-c[0])*(z-c[2]))/d
                        if p>=-1e-6 and q>=-1e-6 and p+q<=1+1e-6: s.pisos[i,j].append(p*a[1]+q*b[1]+(1-p-q)*c[1])
            m=max(math.dist(t[0],t[1]),math.dist(t[1],t[2]),math.dist(t[0],t[2])); k=min(120,max(2,int(m/200)+1))   # paredes y muebles
            for i in range(k+1):
                for j in range(k+1-i):
                    q=[t[0][e]*i/k+t[1][e]*j/k+t[2][e]*(k-i-j)/k for e in range(3)]; s.pared[round(q[0]/300),round(q[2]/300)].append(q[1])
        for c in s.pared: s.pared[c]=sorted({round(y,-1) for y in s.pared[c]})
        for y,h,q in muros:                                # se rellenan enteras
            xs,zs=[p[0] for p in q],[p[1] for p in q]
            for i in range(round(min(xs)/300)-1,round(max(xs)/300)+2):
                for j in range(round(min(zs)/300)-1,round(max(zs)/300)+2):
                    x,w=i*300,j*300; g=[(q[(k+1)%4][0]-q[k][0])*(w-q[k][1])-(q[(k+1)%4][1]-q[k][1])*(x-q[k][0]) for k in range(4)]; l=[math.dist(q[k],q[(k+1)%4]) or 1 for k in range(4)]
                    if all(v/m>-250 for v,m in zip(g,l)) or all(v/m<250 for v,m in zip(g,l)): s.pared[i,j].extend(range(round(y),round(y+max(h,1500)),200))
        for x0,z0,x1,z1 in pasos:                          # puertas angostas por las que se pasa, aunque en la cuadricula no entren
            for c in [c for c in s.pared if x0<=c[0]*300<=x1 and z0<=c[1]*300<=z1]: del s.pared[c]
        s.nodo={}
        for (i,j),ys in s.pisos.items():
            r=[]
            for y in sorted(ys):
                if r and y-r[-1]<150: r[-1]=max(y,r[-1]); continue
                r.append(y)
            for y in r:
                if s.libre(i*PASO,j*PASO,y,1): s.nodo.setdefault((i,j),[]).append(y)
    def libre(s,x,z,y,r):
        a,b=round(x/300),round(z/300)
        return not any(y+300<w<y+1700 for i in range(a-r,a+r+1) for j in range(b-r,b+r+1) for w in s.pared.get((i,j),()))
    def cerca(s,x,y,z,dist=2500):
        m=None; k=int(dist/PASO)+1
        for i in range(round(x/PASO)-k,round(x/PASO)+k+1):
            for j in range(round(z/PASO)-k,round(z/PASO)+k+1):
                for h in s.nodo.get((i,j),()):
                    d=(i*PASO-x)**2+(j*PASO-z)**2+(4*(h-y))**2
                    if d<=dist*dist and (m is None or d<m[0]): m=(d,(i,j,h))
        return m and m[1]
    def llega(s,ini):
        D={ini:0}; q=collections.deque([ini])
        while q:
            n=q.popleft(); i,j,y=n
            for a,b in((1,0),(-1,0),(0,1),(0,-1)):
                for h in s.nodo.get((i+a,j+b),()):
                    if abs(h-y)<500 and (i+a,j+b,h) not in D: D[i+a,j+b,h]=D[n]+PASO; q.append((i+a,j+b,h))
        return D
def repartir(ps,n,ya=()):                                # cada punto, lo mas lejos posible de los demas
    r=[]; ya=list(ya); ps=list(ps); d={p:min([math.dist((p[0]*PASO,p[2]*2,p[1]*PASO),(q[0]*PASO,q[2]*2,q[1]*PASO)) for q in ya] or [1e9]) for p in ps}
    while ps and len(r)<n:
        p=max(d,key=d.get)
        if d[p]<2000: break
        r.append(p)
        for q in d: d[q]=min(d[q],math.dist((p[0]*PASO,p[2]*2,p[1]*PASO),(q[0]*PASO,q[2]*2,q[1]*PASO)))
    return r
def sin_saltos(sat):                                     # los bordes por donde se salta para abajo pasan a ser pared comun
    b=bytearray(sat); p=Piso(sat); n=0
    for k in range(p.nf):
        o=p.f+20*k+16
        if b[o]&4: b[o]&=~4; n+=1
    return bytes(b),n
