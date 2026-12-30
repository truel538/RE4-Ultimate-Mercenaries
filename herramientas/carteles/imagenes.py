# foto.png y nombre.png de un mapa, y los carteles de pagina, para el menu de Mercenarios
from PIL import Image,ImageDraw,ImageFont,ImageFilter,ImageOps
import sys,os
F=['/usr/share/fonts/truetype/liberation/LiberationMono-BoldItalic.ttf','C:/Windows/Fonts/courbi.ttf','C:/Windows/Fonts/consolaz.ttf']
def fuente(t):
    for f in F:
        if os.path.exists(f): return ImageFont.truetype(f,t)
    return ImageFont.load_default()
def letra(txt,w,h,tam,color=(226,224,214),sep=0):
    while True:
        f=fuente(tam); b=f.getbbox(txt); 
        if b[2]-b[0]<=w-24 or tam<14: break
        tam-=2
    S=Image.new('RGBA',(w,h)); y=(h-(f.getmetrics()[0]))//2-2; x=(w-(b[2]-b[0]))//2-b[0]
    M=Image.new('L',(w,h)); ImageDraw.Draw(M).text((x,y),txt,font=f,fill=255,stroke_width=max(3,tam//11)); s=M.filter(ImageFilter.GaussianBlur(1.2)); S.paste((8,8,6),(0,0),s)
    G=Image.new('L',(w,h)); ImageDraw.Draw(G).text((x,y),txt,font=f,fill=255); gr=Image.new('RGBA',(w,h),color+(255,)); px=Image.linear_gradient('L').resize((w,h)); gr=Image.composite(Image.new('RGBA',(w,h),tuple(int(c*.78) for c in color)+(255,)),gr,px); S.paste(gr,(0,0),G); return S
def foto(ori,sal): ImageOps.fit(Image.open(ori).convert('RGB'),(768,432),Image.LANCZOS).convert('RGBA').save(sal)
def nombre(txt,sal): letra(txt,720,64,46).save(sal)
def cartel(arriba,abajo,l1,l2,sal):
    w,h=128,440; S=Image.new('RGBA',(w,h)); 
    def flecha(cy,d,on):
        T=Image.new('L',(w*4,120*4)); D=ImageDraw.Draw(T); c=w*2; p=[(c-42*4,60*4-d*22*4),(c+42*4,60*4-d*22*4),(c,60*4+d*26*4)]; D.polygon(p,fill=255); T=T.resize((w,120),Image.LANCZOS)
        a=T.filter(ImageFilter.GaussianBlur(9)).point(lambda v:min(255,int(v*1.1))); b=T.filter(ImageFilter.MaxFilter(7))
        if on: S.paste((255,120,20),(0,cy-60),a)
        k=Image.new('RGBA',(w,120)); k.paste((20,10,4),(0,0),b); g=Image.composite(Image.new('RGB',(w,120),(196,96,22)),Image.new('RGB',(w,120),(255,208,120)),Image.linear_gradient('L').resize((w,120))); k.paste(g if on else (70,66,60),(0,0),T); S.alpha_composite(k,(0,cy-60))
    flecha(74,-1,arriba); flecha(h-74,1,abajo)
    for t,y in((l1,h//2-40),(l2,h//2)): S.alpha_composite(letra(t,w+14,42,34).crop((7,0,w+7,42)),(0,y))
    S.save(sal)
if __name__=='__main__':
    if len(sys.argv)>3: foto(sys.argv[1],sys.argv[3]+'/foto.png'); nombre(sys.argv[2],sys.argv[3]+'/nombre.png')
