# el fondo del launcher y de los creadores: un pueblo de noche, dibujado aca con formas simples. hornear.py lo usa. Uso: dibujo_fondo.py vista.png
import numpy as np,sys
from PIL import Image,ImageDraw,ImageFilter
def nubes(w,h,sem,oct=6):
    r=np.random.default_rng(sem); a=np.zeros((h,w))
    for o in range(oct): n=2**(o+1); m=Image.fromarray((r.random((n+1,2*n+2))*255).astype('uint8')).resize((w,h),Image.BICUBIC); a+=np.asarray(m).astype(float)/255/1.75**o
    a-=a.min(); return a/a.max()
def fondo(w=300,h=294,k=6):
    W,H=w*k,h*k; u=lambda *p:[(x*W,y*H) for x,y in p]; Y=np.linspace(0,1,H)[:,None]; X=np.linspace(0,1,W)[None]
    cielo=(.92-.62*Y)*(.62+.5*nubes(W,H,7))*(1-.35*np.abs(X-.42)); luna=np.exp(-(((X-.33)/.1)**2+((Y-.17)/.1)**2)); im=cielo+.35*luna
    def capa(forma,tono,seed,borr=1.2):
        nonlocal im; m=Image.new('L',(W,H)); forma(ImageDraw.Draw(m)); a=np.asarray(m.filter(ImageFilter.GaussianBlur(borr*k/3))).astype(float)/255; im=im*(1-a)+a*tono*(.65+.7*nubes(W,H,seed,7))
    r=np.random.default_rng(3)
    def cerros(d): d.polygon(u((0,1),(0,.50),(.12,.44),(.26,.49),(.40,.42),(.55,.47),(.72,.40),(.86,.46),(1,.41),(1,1)),fill=255)
    def arbol(d,x,y,l,a,n):
        if n==0: return
        X2,Y2=x+l*np.sin(a),y-l*np.cos(a); d.line(u((x,y),(X2,Y2)),fill=255,width=max(1,int(n*n*k*.22)))
        for q in range(3 if n>3 else 2): arbol(d,X2,Y2,l*r.uniform(.62,.82),a+r.uniform(-.75,.75),n-1)
    def bosque(d):
        for x,y,l in((.07,.66,.10),(.18,.62,.07),(.93,.64,.11)): arbol(d,x,y,l,r.uniform(-.1,.1),7)
    def capilla(d):                                        # la torre con su aguja y la nave atras
        d.polygon(u((.70,1),(.70,.33),(.685,.33),(.685,.31),(.70,.31),(.765,.05),(.83,.31),(.845,.31),(.845,.33),(.83,.33),(.83,1)),fill=255); d.line(u((.765,.055),(.765,-.0)),fill=255,width=k); d.line(u((.75,.022),(.78,.022)),fill=255,width=k); d.polygon(u((.83,1),(.83,.47),(.90,.40),(1,.40),(1,1)),fill=255)
    def casas(d):
        d.polygon(u((.30,1),(.30,.52),(.27,.52),(.42,.36),(.60,.36),(.67,.52),(.64,.52),(.64,1)),fill=255); d.rectangle(u((.355,.34),(.385,.46)),fill=255); d.polygon(u((0,1),(0,.60),(.10,.51),(.23,.61),(.23,1)),fill=255)
    def suelo(d):
        d.polygon(u((0,1),(0,.80),(.2,.77),(.45,.80),(.7,.76),(1,.80),(1,1)),fill=255)
        for i in range(17): x=i/16; d.rectangle(u((x-.004,.71+.012*np.sin(9*x)),(x+.004,.82)),fill=255)
        d.line(u(*[(i/16,.735+.012*np.sin(9*i/16)) for i in range(17)]),fill=255,width=k); d.line(u(*[(i/16,.775+.012*np.sin(9*i/16)) for i in range(17)]),fill=255,width=k)
        for x,t in((.12,.05),(.36,.04),(.55,.055),(.88,.05)): d.rectangle(u((x-.006,.79-t*1.7),(x+.006,.82)),fill=255); d.rectangle(u((x-t*.45,.79-t*1.25),(x+t*.45,.79-t)),fill=255)
    capa(cerros,.30,11,3); capa(bosque,.20,12,1); capa(capilla,.17,13); capa(casas,.13,14); L=Image.new('L',(W,H)); d=ImageDraw.Draw(L)
    for x,y,a,b in((.40,.56,.028,.05),(.52,.56,.028,.05),(.46,.66,.03,.07),(.765,.40,.018,.06),(.09,.68,.024,.04),(.765,.56,.016,.045)): d.rectangle(u((x-a/2,y),(x+a/2,y+b)),fill=255); d.line(u((x,y),(x,y+b)),fill=90,width=k//2); d.line(u((x-a/2,y+b/2),(x+a/2,y+b/2)),fill=90,width=k//2)
    l=np.asarray(L.filter(ImageFilter.GaussianBlur(k*.5))).astype(float)/255; g=np.asarray(L.filter(ImageFilter.GaussianBlur(k*5))).astype(float)/255; im=im+.30*l+.55*g; capa(suelo,.07,15,.8)
    im=np.clip(im,0,1)**1.05; im=np.asarray(Image.fromarray((im*255).astype('uint8')).resize((w,h),Image.LANCZOS)).astype(float); im=(im-im.min())/(im.max()-im.min())*255; return im.round().astype(int)
if __name__=='__main__': Image.fromarray(fondo().astype('uint8')).resize((900,882),Image.BICUBIC).save(sys.argv[1])
