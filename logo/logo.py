import sys
from playwright.sync_api import sync_playwright
from PIL import Image,ImageDraw,ImageFont
import io
U='M20,150 L392,150 C322,166 304,190 304,246 L304,556 C304,664 340,706 402,706 C458,706 492,664 492,556 L492,246 C492,190 474,166 404,150 L692,150 C622,166 600,190 600,246 L600,556 C600,730 520,806 372,806 C206,806 112,730 112,556 L112,246 C112,190 92,166 20,150 Z'
# la M arranca en punta, como en el logo original, y termina en patas afiladas
M='M596,300 L798,690 L892,400 L1068,400 C1002,418 984,440 984,494 L984,806 C984,862 1004,884 1074,900 L754,900 C824,884 842,862 842,806 L842,640 L772,868 L756,868 L650,640 L650,806 C650,862 670,884 736,900 L494,900 C560,884 578,862 578,806 L578,620 L596,590 Z'
import math
def anillo(c,r=440,w=17):
    P=lambda a,R:(512+R*math.sin(math.radians(a)),512-R*math.cos(math.radians(a))); g=''
    for k in range(4): a,b=P(90*k+9,r),P(90*k+81,r); g+=f'<path d="M{a[0]:.1f},{a[1]:.1f} A{r},{r} 0 0 1 {b[0]:.1f},{b[1]:.1f}" fill="none" stroke="{c}" stroke-width="{w}" stroke-linecap="round"/><path d="M512,{512-r-46} L528,{512-r} L512,{512-r+92} L496,{512-r} Z" fill="{c}" transform="rotate({90*k} 512 512)"/>'
    return g
def svg(fondo,letU,letM,hueco,extra='',tajo='',k=.86,dx=0,dy=0,rx=190,defs='',gap=30):
    return f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024"><defs>
<linearGradient id="rojo" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#b3141f"/><stop offset="1" stop-color="#4d060c"/></linearGradient>
<linearGradient id="noche" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#2b2628"/><stop offset="1" stop-color="#0d0a0b"/></linearGradient>
<linearGradient id="hueso" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ffffff"/><stop offset="1" stop-color="#cfc6c0"/></linearGradient>
<linearGradient id="sangre" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ff3b46"/><stop offset="1" stop-color="#b80f1c"/></linearGradient>
<clipPath id="caja"><rect x="24" y="24" width="976" height="976" rx="{rx}"/></clipPath><clipPath id="arriba"><path d="M-200,-200 L1400,-200 L1400,-480 L690,440 L214,1010 L-200,1010 Z"/></clipPath><mask id="corte" maskUnits="userSpaceOnUse" x="-300" y="-300" width="1800" height="1800"><rect x="-300" y="-300" width="1800" height="1800" fill="#fff"/><path d="{M}" fill="#000" stroke="#000" stroke-width="{gap}" stroke-linejoin="round"/></mask>{defs}</defs>
<g clip-path="url(#caja)"><rect width="1024" height="1024" fill="{fondo}"/>{extra}
<g transform="translate({512+dx} {512+dy}) scale({k}) translate(-547 -540)"><g mask="url(#corte)"><path d="{U}" fill="{letU}" clip-path="url(#arriba)"/></g><path d="{M}" fill="{letM}"/>{tajo}</g></g></svg>'''
T=lambda c:f'<path d="M196,1010 L560,628 L560,676 Z" fill="{c}"/>'
OP={
'A rojo':(svg('url(#rojo)','url(#hueso)','url(#hueso)','#7d0c15',tajo=T('#ffffff'),k=.80),svg('#a8121c','#ffffff','#ffffff','#a8121c',k=.87,rx=150,gap=62)),
'B mira':(svg('url(#noche)','url(#hueso)','url(#hueso)','#1a1617',extra=anillo('#e02430'),tajo=T('#e02430'),k=.60),svg('#161213','#ffffff','#ffffff','#161213',extra='<rect x="24" y="24" width="976" height="976" rx="150" fill="none" stroke="#e02430" stroke-width="84"/>',k=.79,rx=150,gap=62)),
'C sangre':(svg('url(#noche)','url(#hueso)','url(#sangre)','#1a1617',tajo=T('#ff3b46'),k=.80),svg('#161213','#ffffff','#ff3340','#161213',k=.87,rx=150,gap=62)),
}
if __name__=='__main__':
    R={}
    with sync_playwright() as p:
        b=p.chromium.launch(); g=b.new_page(viewport={'width':1024,'height':1024})
        for n,(a,c) in OP.items():
            for q,s in (('g',a),('c',c)): g.set_content('<style>*{margin:0}</style>'+s); R[n,q]=Image.open(io.BytesIO(g.screenshot(omit_background=True))).convert('RGBA'); open(f"{n[0]}_{q}.svg",'w').write(s)
        b.close()
    F=lambda n:ImageFont.truetype('/usr/share/fonts/opentype/inter/Inter-Medium.otf',n); W=Image.new('RGB',(1500,1010),(24,22,23)); d=ImageDraw.Draw(W); TX={'A':'Rojo','B':'Mira','C':'Blanco y rojo'}
    for r,n in enumerate(OP):
        k=n[0]; x=40+r*490; d.text((x,26),f'{k}. {TX[k]}',font=F(28),fill=(255,255,255)); q=R[n,'g'].resize((400,400),Image.LANCZOS); W.paste(q,(x,76),q)
        for f,(col,y) in enumerate((((38,38,42),510),((236,236,238),650))):
            d.rounded_rectangle((x,y,x+400,y+120),14,fill=col); a=x+22
            for t in (64,48,32,24,16): q=R[n,'g' if t>=48 else 'c'].resize((t,t),Image.LANCZOS); W.paste(q,(a,y+60-t//2),q); a+=t+38
        d.text((x,786),'En la barra del launcher:',font=F(18),fill=(170,160,162)); d.rounded_rectangle((x,816,x+400,816+46),8,fill=(30,8,11)); q=R[n,'c'].resize((26,26),Image.LANCZOS); W.paste(q,(x+12,826),q); d.text((x+50,828),'RE4 Ultimate Mercenaries',font=F(18),fill=(216,204,204))
        d.text((x,882),'16 px ampliado:',font=F(18),fill=(170,160,162)); q=R[n,'c'].resize((16,16),Image.LANCZOS).resize((96,96),Image.NEAREST); W.paste(q,(x+180,880),q); R[n,'g'].save(f'{k}.png')
    W.save('/mnt/user-data/outputs/v90/opciones_icono.png')
