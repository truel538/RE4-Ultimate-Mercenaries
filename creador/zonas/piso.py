# piso y paredes de una zona (SAT), para saber donde se puede pararse
import struct
class Piso:
    def __init__(s,b,capa=0):
        # 0x80, cantidad de capas y donde empieza cada una; la primera es la zona fija y las demas, cosas que se mueven (puertas, plataformas)
        s.capas=b[1] if b[0]==0x80 else 1; p=struct.unpack_from('<I',b,4+4*capa)[0] if b[0]==0x80 else 0
        w=struct.unpack_from('<10H',b,p); nv,nn,nf=w[1],w[2],w[5]; q=p+0x14; f=None
        s.v=[struct.unpack_from('<3f',b,q+12*i) for i in range(nv)]; prueba=sorted({0,1,2,3,4,5,nf//2,nf-1}&set(range(nf)))
        for o in range(q+12*nv,len(b)-20*nf+1,2):
            if all(max(a[:3])<nv and a[3]<nn and len(set(a[:3]))==3 for a in (struct.unpack_from('<4H',b,o+20*k) for k in prueba)) and all(max(struct.unpack_from('<3H',b,o+20*k))<nv for k in range(nf)): f=o; break
        if f is None: raise ValueError('no encontre las caras')
        s.f=f; s.nf=nf
        s.c=[struct.unpack_from('<3H',b,f+20*k) for k in range(nf)]; s.t=[tuple(s.v[i] for i in c) for c in s.c]
    def pisos(s,x,z):
        r=[]
        for a,b,c in s.t:
            if x<min(a[0],b[0],c[0]) or x>max(a[0],b[0],c[0]) or z<min(a[2],b[2],c[2]) or z>max(a[2],b[2],c[2]): continue
            d=(b[2]-c[2])*(a[0]-c[0])+(c[0]-b[0])*(a[2]-c[2])
            if abs(d)<1: continue
            u=((b[2]-c[2])*(x-c[0])+(c[0]-b[0])*(z-c[2]))/d; w=((c[2]-a[2])*(x-c[0])+(a[0]-c[0])*(z-c[2]))/d
            if u>=-1e-6 and w>=-1e-6 and u+w<=1+1e-6: r.append(u*a[1]+w*b[1]+(1-u-w)*c[1])
        return sorted(set(round(y) for y in r))
    def libre(s,x,z,y,radio):
        # nada entre las rodillas y la cabeza a menos de radio
        for t in s.t:
            if max(p[1] for p in t)<y+150 or min(p[1] for p in t)>y+1700: continue
            if min(p[0] for p in t)>x+radio or max(p[0] for p in t)<x-radio or min(p[2] for p in t)>z+radio or max(p[2] for p in t)<z-radio: continue
            n=12
            for i in range(n+1):
                for j in range(n+1-i):
                    u,w=i/n,j/n; q=[t[0][k]*u+t[1][k]*w+t[2][k]*(1-u-w) for k in range(3)]
                    if y+150<=q[1]<=y+1700 and (q[0]-x)**2+(q[2]-z)**2<radio*radio: return False
        return True
