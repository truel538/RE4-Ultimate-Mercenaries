# pasa las letras a contornos simples y prepara el fondo y el icono
import struct,numpy as np,sys
from fontTools.ttLib import TTFont; from fontTools.pens.basePen import BasePen
from PIL import Image,ImageFilter,ImageDraw
I='/usr/share/fonts/opentype/inter/Inter-%s.otf'; G='/usr/share/fonts/truetype/google-fonts/ofl/'
CS=[*range(32,127),*range(0xA0,0x100),0x2014,0x2013,0x2018,0x2019,0x201C,0x201D,0x2026,0x2022]
SY=[0x2605,0x2699,0x25B6,0x21BA,0x2713,0x2715,0x2192]
FA=[('Regular',I%'Regular',CS),('Medium',I%'Medium',CS),('Titulo',G+'cardo/Cardo-Regular.ttf',CS),('Mono',G+'anonymouspro/AnonymousPro-Regular.ttf',CS),('Cifras','/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',list(range(48,58))+[43,32]),('Signos','/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',SY)]
class P(BasePen):
    def __init__(s,g,k): super().__init__(g); s.c=[]; s.k=k
    def _moveTo(s,p): s.c.append([p])
    def _lineTo(s,p): s.c[-1].append(p)
    def _curveToOne(s,a,b,c):
        p=s.c[-1][-1]; n=5
        for i in range(1,n+1): t=i/n; u=1-t; s.c[-1].append(tuple(u*u*u*p[q]+3*u*u*t*a[q]+3*u*t*t*b[q]+t*t*t*c[q] for q in(0,1)))
    def _closePath(s): pass
    def _endPath(s): pass
o=open('datos.h','w'); o.write('// generado por hornear.py\n'); tot=0
for nm,f,cs in FA:
    t=TTFont(f); gs=t.getGlyphSet(); cm=t.getBestCmap(); em=t['head'].unitsPerEm; k=2048/em; pts=[]; con=[]; gl=[]
    for c in cs:
        if c not in cm: print(nm,'falta',hex(c)); continue
        g=gs[cm[c]]; p=P(gs,k); g.draw(p); c0=len(con)
        for q in p.c:
            q=[(round(x*k),round(y*k)) for x,y in q]; q=[a for i,a in enumerate(q) if a!=q[i-1]]
            if len(q)>2: con.append((len(pts),len(q))); pts+=q
        gl.append((c,round(g.width*k),c0,len(con)-c0))
    h=t['hhea']; o.write('static const short %s_p[]={%s};\n'%(nm,','.join('%d,%d'%p for p in pts))); o.write('static const unsigned short %s_c[]={%s};\n'%(nm,','.join('%d,%d'%c for c in con))); o.write('static const unsigned short %s_g[]={%s};\n'%(nm,','.join('%d,%d,%d,%d'%g for g in gl))); o.write('#define %s_n %d\n'%(nm,len(gl))); tot+=len(pts)*4; assert len(pts)<65536
from dibujo_fondo import fondo; a=fondo(); o.write('#define FONDO_W 300\n#define FONDO_H 294\nstatic const unsigned char Fondo[]={%s};\n'%','.join(map(str,a.ravel()))); o.close(); print('puntos',tot)
# el icono lo hace logo/icono.py
