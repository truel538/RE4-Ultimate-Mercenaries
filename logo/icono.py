# el icono elegido (A): hace launcher/icono.ico, launcher/icono.h (la barra del launcher) y creador/web/img/icono.png
import io,numpy as np,os
from playwright.sync_api import sync_playwright
from PIL import Image
import logo
W=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); g_,c_=logo.OP['A rojo']; R=[]
with sync_playwright() as p:
    b=p.chromium.launch(); g=b.new_page(viewport={'width':1024,'height':1024})
    for s in (g_,c_): g.set_content('<style>*{margin:0}</style>'+s); R.append(Image.open(io.BytesIO(g.screenshot(omit_background=True))).convert('RGBA'))
    b.close()
def t(n):                                                     # sin bordes oscuros: se achica con el color multiplicado por la transparencia
    a=np.asarray((R[0] if n>=48 else R[1]).crop((24,24,1000,1000))).astype(np.float32); a[...,:3]*=a[...,3:]/255; q=np.dstack([np.asarray(Image.fromarray(a[...,i]).resize((n,n),Image.LANCZOS)) for i in range(4)]); al=np.clip(q[...,3:],0,255); return Image.fromarray(np.dstack([np.clip(q[...,:3]*255/np.maximum(al,1),0,255),al]).round().astype(np.uint8),'RGBA')
S=(256,128,64,48,40,32,24,20,16); I=[t(n) for n in S]; I[0].save(W+'/launcher/icono.ico',sizes=[(n,n) for n in S],append_images=I[1:],bitmap_format='bmp')
t(256).save(W+'/creador/web/img/icono.png'); N=68; R[0]=R[1]; a=np.asarray(t(N)); v=(a[...,3].astype(np.uint32)<<24|a[...,0].astype(np.uint32)<<16|a[...,1].astype(np.uint32)<<8|a[...,2]).ravel()
open(W+'/launcher/icono.h','w').write('// generado por logo/icono.py: el icono de la barra\n#define ICN %d\nstatic const u32 ICONO[]={%s};\n'%(N,','.join('0x%X'%x for x in v)))
I[0].save(W+'/logo/ultimate_mercenaries_icono.png')
