# resultado_textos.png: lo que va encima de la foto en la pantalla de resultados. Se dibuja entero aca. Uso: resultado.py salida.png [en]
import sys,numpy as np
from PIL import Image,ImageDraw,ImageFont,ImageFilter
F='/usr/share/fonts/truetype/liberation/LiberationSerif-Italic.ttf'; W,H=1280,720
ES=[('Resultado',1244,265,'r'),('Enemigos eliminados :',1048,312,'r'),('Puntuación :',1048,361,'r'),('Máximo de blancos seguidos :',1048,409,'r'),('Rango :',1000,457,'r'),('Mejor puntuación',788,589,'l')]
EN=[('Result',1244,265,'r'),('Enemies killed :',1048,312,'r'),('Score :',1048,361,'r'),('Best combo :',1048,409,'r'),('Rank :',1000,457,'r'),('Best score',788,589,'l')]
x=np.arange(W,dtype=float); y=np.arange(H,dtype=float); s=lambda v:np.clip(v,0,1)**2*(3-2*np.clip(v,0,1)); rampa=lambda v,a,b:np.clip((v-a)/(b-a),0,1)
lado=127*s(rampa(x,720,1220)); banda=229*s(rampa(x,550,960)); k=rampa(y,220,225.5)*(1-rampa(y,668.5,674)); A=np.maximum(lado[None],0)*(1-k[:,None])+np.maximum(lado,banda)[None]*k[:,None]
V=np.zeros((H,W)); linea=lambda y0,a,b,m=255:[V.__setitem__((y0+d,slice(None)),np.maximum(V[y0+d],m*f*rampa(x,a,b))) for d,f in((-2,.62),(-1,.82),(0,1),(1,.84),(2,.64))]
linea(277,775,1235); linea(322,680,1300); linea(370,720,1340,248); linea(420,540,1300,240); linea(466,770,1330,240)
for d,f in((-1,.8),(0,1),(1,.8)): V[601+d,778:]=np.maximum(V[601+d,778:],f*200*(1-rampa(x[778:],778,1180))); V[651+d,778:]=np.maximum(V[651+d,778:],f*255*(1-rampa(x[778:],840,1420)))
A[474:654,630:778]=90
for a,b,c,d in((474,476,630,778),(652,654,630,778),(474,654,630,632),(474,654,776,778)): V[a:b,c:d]=255
a=np.maximum(A,V); S=Image.fromarray(np.dstack([np.where(a>0,V/np.maximum(a,1)*255,0)]*3+[a]).clip(0,255).round().astype(np.uint8))
for t,px,py,al in EN if sys.argv[2:]==['en'] else ES:
    q=3; f=ImageFont.truetype(F,36*q); w=int(f.getlength(t))+60*q; h=80*q; L=[]
    for st in (0,int(2.2*q)): m=Image.new('L',(w,h)); ImageDraw.Draw(m).text((30*q,50*q),t,font=f,fill=255,anchor='ls',stroke_width=st); L.append(m.resize((round(w/q*1.16),h//q),Image.LANCZOS))
    p=(round(px-30*1.16 if al=='l' else px-L[0].width+30*1.16),py-50); b=L[1].filter(ImageFilter.GaussianBlur(1.6)).point(lambda v:min(255,int(v*1.3)))
    for m,c in((b,(4,4,4)),(L[0],(206,206,200))): n=Image.new('RGBA',S.size); z=Image.new('RGBA',m.size,c+(255,)); z.putalpha(m); n.paste(z,p); S=Image.alpha_composite(S,n)
S.save(sys.argv[1],optimize=True)
