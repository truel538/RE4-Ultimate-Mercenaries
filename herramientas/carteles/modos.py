# carteles del menu principal (menu_0 a menu_5) y del arma y las muertes de la carrera (cNN_K). Uso: modos.py carpeta
from PIL import Image,ImageDraw,ImageFont
import sys,os
F='/usr/share/fonts/type1/texlive-fonts-recommended/putb8a.pfb'
MENU=['LOS MERCENARIOS','CARRERA ARMAMENTÍSTICA','MODO DESAFÍO','DEBES MORIR','OPCIONES','SALIR']      # el renglon de Marcadores es menu_8 (6 y 7 son los de mision terminada)
DIF=[('FÁCIL','7 s por muerte  ·  40 s por arma  ·  enemigos con menos vida'),('NORMAL','4 s por muerte  ·  20 s por arma'),('DIFÍCIL','0 s por muerte  ·  15 s por arma  ·  enemigos con más vida'),('VOLVER',''),('DIFICULTAD','')]
RET=[('FÁCIL','10 retos  ·  un arma cada 2  ·  enemigos con menos vida'),('NORMAL','20 retos  ·  un arma cada 3'),('DIFÍCIL','30 retos  ·  un arma cada 5  ·  enemigos con más vida'),('VOLVER',''),('DIFICULTAD','')]
TIPO=[('CLÁSICA','de la peor arma a la mejor'),('ALEATORIA','las mismas 25 armas, en cualquier orden'),('VOLVER',''),('CARRERA ARMAMENTÍSTICA','')]
MOR=[('FÁCIL','5 minutos  ·  muchos enemigos y algún jefe'),('NORMAL','7 minutos  ·  un jefe cada 5 enemigos'),('DIFÍCIL','10 minutos  ·  todos jefes'),('VOLVER',''),('DIFICULTAD','')]
MER=[('NORMAL','tus personajes, tus mapas y tus opciones'),('COMPETENCIA','iguales condiciones para todos'),('VOLVER',''),('LOS MERCENARIOS','')]
CMP=[('FÁCIL','los enemigos del juego original'),('NORMAL','hasta 12 enemigos a la vez  ·  un jefe cada 20 muertes'),('EXTREMO','hasta 20 enemigos a la vez  ·  un jefe cada 10 muertes'),('VOLVER',''),('COMPETENCIA','')]
MARCAS='MARCADORES'
FINAL=['MISIÓN COMPLETADA','MISIÓN FALLIDA']
ARMAS=['CUCHILLO','GRANADA INCENDIARIA','GRANADA EXPLOSIVA','PISTOLA','PUNISHER','RED9','BLACKTAIL','MATILDA','TMP','TMP DE HUNK','ESCOPETA','ESCOPETA DE ADA','RIFLE','ANTIDISTURBIOS','RIFLE SEMI','STRIKER','ARCO','BROKEN BUTTERFLY','KILLER7','HANDCANNON','CHICAGO','BALLESTA','LANZAMINAS','LANZACOHETES','P.R.L. 412']
EN=dict(MENU=['THE MERCENARIES','WEAPON RACE','CHALLENGE MODE','YOU MUST DIE','OPTIONS','EXIT'],
 DIF=[('EASY','7 s per kill  ·  40 s per weapon  ·  enemies have less health'),('NORMAL','4 s per kill  ·  20 s per weapon'),('HARD','0 s per kill  ·  15 s per weapon  ·  enemies have more health'),('BACK',''),('DIFFICULTY','')],
 RET=[('EASY','10 challenges  ·  a weapon every 2  ·  enemies have less health'),('NORMAL','20 challenges  ·  a weapon every 3'),('HARD','30 challenges  ·  a weapon every 5  ·  enemies have more health'),('BACK',''),('DIFFICULTY','')],
 TIPO=[('CLASSIC','from the worst weapon to the best'),('RANDOM','the same 25 weapons, in any order'),('BACK',''),('WEAPON RACE','')],
 MOR=[('EASY','5 minutes  ·  lots of enemies and a few bosses'),('NORMAL','7 minutes  ·  a boss every 5 enemies'),('HARD','10 minutes  ·  bosses only'),('BACK',''),('DIFFICULTY','')],
 MER=[('NORMAL','your characters, your maps and your settings'),('COMPETITION','same rules for everyone'),('BACK',''),('THE MERCENARIES','')],
 CMP=[('EASY','enemies from the original game'),('NORMAL','up to 12 enemies at once  ·  a boss every 20 kills'),('EXTREME','up to 20 enemies at once  ·  a boss every 10 kills'),('BACK',''),('COMPETITION','')],
 MARCAS='RECORDS',FINAL=['MISSION COMPLETE','MISSION FAILED'],ARMAS=[])
def letra(t,al,sep,borde,color,ancho=1.2,q=3):
    f=ImageFont.truetype(F,al*q); W=int(sum(f.getlength(c)+sep*q for c in t))+4*borde*q; H=int(al*1.6*q); M=[Image.new('L',(W,H)),Image.new('L',(W,H))]
    for k in (0,1):
        d=ImageDraw.Draw(M[k]); x=2*borde*q
        for c in t: d.text((x,H*.8),c,font=f,fill=255,anchor='ls',stroke_width=0 if k else borde*q); x+=f.getlength(c)+sep*q
    z=(round(W/q*ancho),round(H/q)); M=[m.resize(z,Image.LANCZOS) for m in M]; S=Image.new('RGBA',z); S.paste((0,0,0,255),(0,0),M[0]); T=Image.new('RGBA',z); T.paste(color+(255,),(0,0),M[1]); S.alpha_composite(T); return S.crop(M[0].getbbox())
def entra(S,w,h):
    k=min(1,w/S.width,h/S.height); return S if k==1 else S.resize((round(S.width*k),round(S.height*k)),Image.LANCZOS)
def main(d):
    for i,t in enumerate(MENU):
        S=letra(t,50,6,5,(255,255,255)); base=letra('H',50,6,5,(255,255,255)).height; C=Image.new('RGBA',(1200,64))
        if S.width>1190: S=S.resize((1190,S.height),Image.LANCZOS)
        S=S.crop((0,max(0,S.height-62),S.width,S.height)); C.alpha_composite(S,(2,62-S.height)); C.save(f'{d}/menu_{i}.png',optimize=True)
    S=letra(MARCAS,50,6,5,(255,255,255)); C=Image.new('RGBA',(1200,64)); S=S.crop((0,max(0,S.height-62),S.width,S.height)); C.alpha_composite(S,(2,62-S.height)); C.save(f'{d}/menu_8.png',optimize=True)
    for f,i,(t,n) in [('dif',i,x) for i,x in enumerate(DIF)]+[('des',i,x) for i,x in enumerate(RET)]+[('car',i,x) for i,x in enumerate(TIPO)]+[('mor',i,x) for i,x in enumerate(MOR)]+[('mer',i,x) for i,x in enumerate(MER)]+[('cmp',i,x) for i,x in enumerate(CMP)]:      # la 4 es el titulo de la pantalla; en car, la 3
        S=letra(t,50,6,5,(255,176,70) if i==4 or (f,i) in (('car',3),('mer',3)) else (255,255,255)); C=Image.new('RGBA',(1200,64)); S=S.crop((0,max(0,S.height-62),S.width,S.height)); C.alpha_composite(S,(2,62-S.height))
        if n: x=560 if f=='mer' else 440 if f=='car' else 390 if f=='cmp' else 330; N=entra(letra(n,31,1,4,(225,225,225),1.05),1196-x,50); C.alpha_composite(N,(x,60-N.height))
        C.save(f'{d}/{f}_{i}.png',optimize=True)
    for i,t in enumerate(FINAL):                       # reemplaza al cartel de mision terminada, de 301 x 32
        S=entra(letra(t,96,14,8,(255,255,255)),1196,126); C=Image.new('RGBA',(1204,128)); C.alpha_composite(S,((1204-S.width)//2,(128-S.height)//2)); C.save(f'{d}/menu_{6+i}.png',optimize=True)
    for i,t in enumerate(ARMAS):
        A=entra(letra(t,54,3,5,(255,255,255),1.1),506,64)
        for k in range(6):
            C=Image.new('RGBA',(512,128)); C.alpha_composite(A,(508-A.width,62-A.height)); n=letra(f'{k} / 5',50,3,5,(255,176,70),1.1); C.alpha_composite(n,(508-n.width,126-n.height)); C.save(f'{d}/c{i:02d}_{k}.png',optimize=True)
if __name__=='__main__':
    if sys.argv[2:]==['en']: globals().update(EN)              # modos.py carpeta en: los mismos carteles en ingles, sin los de las armas
    main(sys.argv[1])
