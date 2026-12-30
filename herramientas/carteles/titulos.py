# titulo_0 a titulo_3: el titulo de la pantalla "comenzar el juego" en la Carrera, el Desafio, Debes morir y Competencia. Uso: titulos.py carpeta [en]
# Las letras estan dibujadas aca, con formas simples. Miden lo mismo que el titulo del juego: 1944 x 168, letra negra y borde blanco
import numpy as np,cv2
from PIL import Image
import sys
ES=['CARRERA ARMAMENTÍSTICA','MODO DESAFÍO','DEBES MORIR','COMPETENCIA']; EN=['WEAPON RACE','CHALLENGE MODE','YOU MUST DIE','COMPETITION']
W,H,A,B,Q=1944,168,156,6,6                              # alto de la letra, borde y cuantas veces mas grande se dibuja
MX,CW,CH=10,96,A+24                                    # cada letra se dibuja en su lienzo, con margen MX
class G:                                                 # una forma: puntos si o no, Q por unidad
    def __init__(g,m): g.m=m
    def difference(g,o): return G(g.m&~o.m)
def lleno(p): m=np.zeros((CH*Q,CW*Q),np.uint8); cv2.fillPoly(m,[np.round((np.array(p,float)+[MX,12])*Q*256).astype(np.int32)],1,cv2.LINE_8,8); return G(m>0)
P=lambda *p:lleno(p)
box=lambda x0,y0,x1,y1:lleno([(x0,y0),(x1,y0),(x1,y1),(x0,y1)])
def une(l):
    m=l[0].m
    for g in l[1:]: m=m|g.m
    return G(m)
def red(x0,y0,x1,y1,r,esq='abcd'):                       # rectangulo con esas esquinas redondas: a arriba izq, b arriba der, c abajo der, d abajo izq
    rx,ry=r,r*1.25; p=[]
    for e,cx,cy,x,y,t0 in (('a',x0+rx,y0+ry,x0,y0,180),('b',x1-rx,y0+ry,x1,y0,270),('c',x1-rx,y1-ry,x1,y1,0),('d',x0+rx,y1-ry,x0,y1,90)):
        p+=[(cx+rx*np.cos(np.radians(t0+k*3)),cy+ry*np.sin(np.radians(t0+k*3))) for k in range(31)] if e in esq else [(x,y)]
    return lleno(p)
crece=lambda m,r:cv2.distanceTransform((~m).astype(np.uint8),cv2.DIST_L2,5)<=r*Q
I_=box(0,0,24,A); hue=lambda y0,y1:red(24,y0,30,y1,2.8)
def ese():
    c=[(24,22),(30,22),(30,56),(60,56),(60,99)]+[(24+30*t,55+25*t+19*t**6) for t in np.linspace(1,0,40)]; return red(0,-1,54,A+1,20).difference(une([P(*c),P(*[(54-x,A-y) for x,y in c])]))
def letra(c):
    if c=='I': return I_
    if c=='S': return ese()
    if c=='Í': return une([box(0,29,24,A),P((4,18),(13,-1),(37,-1),(21,18))])
    if c=='T': return une([box(0,0,47,22),box(11.5,0,35.5,A)])
    if c=='H': return box(0,0,54,A).difference(une([box(24,-9,30,59),box(24,80,30,A+9)]))
    if c in 'EFL': return une([box(0,0,23.5,A)]+([] if c=='L' else [box(0,0,34,21),box(0,60,33,80)])+([] if c=='F' else [box(0,A-21,34,A)]))
    if c=='C': return red(0,-1,54,A+1,20).difference(une([hue(21,A-21),box(27,55,60,100)]))
    if c=='G': return une([red(0,-1,54,A+1,20).difference(une([hue(21,A-21),box(27,55,60,76)])),box(28,76,54,92)])
    if c=='O': return red(0,-1,54,A+1,20).difference(hue(21,A-21))
    if c=='U': return red(0,0,54,A+1,20,'cd').difference(box(24,-9,30,A-21))
    if c=='D': return red(0,0,54,A,20,'bc').difference(hue(21,A-21))
    if c=='P': return une([red(0,0,54,93,18,'bc').difference(hue(21,72)),box(0,0,24,A)])
    if c=='R': return une([red(0,0,54,82,17,'bc'),red(0,78,54,A,15,'b')]).difference(une([hue(21,68),box(24,88,30,A+9)]))
    if c=='B': return une([red(0,0,54,80,17,'bc'),red(0,76,54,A,17,'bc')]).difference(une([hue(21,65),hue(88,A-21)]))
    if c=='N': return box(0,0,54,A).difference(une([P((27,-1),(34,-1),(34,82)),P((20,A+1),(27,A+1),(20,74))]))
    if c=='M': return box(0,0,73,A).difference(une([P((29,-1),(44,-1),(36.5,74)),P((22,A+1),(31,A+1),(22,64)),P((51,A+1),(42,A+1),(51,64))]))
    if c=='W': return G(letra('M').m[::-1])
    if c=='A': return P((13,0),(46,0),(59,A),(35.5,A),(34.5,126),(24.5,126),(23.5,A),(0,A)).difference(P((29.5,30),(33.5,102),(25.5,102)))
    if c=='Y': return P((0,0),(24,0),(29,62),(34,0),(58,0),(41,94),(41,A),(17,A),(17,94))
    raise KeyError(c)
fino=lambda g:crece(~crece(~g.m,2.4),2.4)                # las puntas apenas gastadas
def titulo(t,sal):
    L=[None if c==' ' else fino(letra(c)) for c in t]; lim=[None if m is None else (np.flatnonzero(m.any(0))[[0,-1]]+[0,1])/Q for m in L]; an=sum(b-a for l in lim if l is not None for a,b in [l]); e=t.count(' '); n=len(L)-1-2*e
    s=min(78,(W-12-an)/(n+e*3.3)); x=(W-(an+s*(n+e*3.3)))/2; N=np.zeros((H*Q,W*Q),bool); antes=False      # entre letras, lo mismo que en el del juego; si no entra, mas juntas
    for m,l in zip(L,lim):
        if m is None: x+=s*3.3; antes=False; continue
        if antes: x+=s
        a,b=(l*Q).round().astype(int); X=round(x*Q); N[:,X:X+b-a]|=m[(12-B)*Q:(12-B+H)*Q,a:b]; x+=l[1]-l[0]; antes=True
    f=lambda m:cv2.resize(m.astype(np.uint8)*255,(W,H),interpolation=cv2.INTER_AREA); v=255-f(N); Image.fromarray(np.dstack([v,v,v,f(crece(N,B))])).save(sal,optimize=True); print(t,round(s))
if __name__=='__main__':
    for i,t in enumerate(EN if sys.argv[2:]==['en'] else ES): titulo(t,f'{sys.argv[1]}/titulo_{i}.png')
