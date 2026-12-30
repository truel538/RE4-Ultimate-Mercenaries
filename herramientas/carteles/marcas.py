# marcas.bin: las letras de la pantalla Marcadores (lienzo de 1920 x 1080). Inter (OFL) en 34 y 26, Utopia (libre) en 64 y 34.
# Igual que letras.bin, mas unos dibujos propios en 0x80: estrella llena, estrella vacia y las cuatro flechas. Uso: marcas.py carpeta
from PIL import Image,ImageDraw,ImageFont
import sys,struct,math
I='/usr/share/fonts/opentype/inter/InterDisplay-SemiBold.otf'; U='/usr/share/fonts/type1/texlive-fonts-recommended/putb8a.pfb'; B=2
def estrella(d,cx,cy,r,col):
    d.polygon([(cx+math.sin(i*math.pi/5)*(r if i%2==0 else r*.45),cy-math.cos(i*math.pi/5)*(r if i%2==0 else r*.45)) for i in range(10)],fill=col)
def main(d):
    cab=[]; dat=b''; tam=((I,34),(I,26),(U,64),(U,34)); base=8+len(tam)*(4+224*6)
    for F,al in tam:
        q=4; f=ImageFont.truetype(F,al*q); H=round(al*1.28)+2*B; t=struct.pack('<4B',H,B,0,0)
        for c in range(32,256):
            s=bytes([c]).decode('latin1'); dib=0x80<=c<=0x85
            if dib and c>=0x82: s='←→↑↓'[c-0x82]; fu=ImageFont.truetype(I,al*q)
            else: fu=f
            an=(al*1.08 if c<0x82 else fu.getlength(s)/q) if dib else fu.getlength(s)/q if c<127 or c>=161 else 0; w=round(an)+2*B if an else 0; t+=struct.pack('<HI',w,base+len(dat))
            if not w: continue
            P=[]
            for borde in (0,1.2):
                g=Image.new('L',(w*q,H*q)); D=ImageDraw.Draw(g)
                if dib and c<0x82:
                    r=al*.5*q+borde*q; cx,cy=w*q/2,(B+al*.64)*q; estrella(D,cx,cy,r,255)
                    if c==0x81 and not borde: estrella(D,cx,cy+al*.01*q,r*.72,0)
                else: D.text((B*q,(B+al*.98)*q),s,font=fu,fill=255,anchor='ls',stroke_width=round(borde*q))
                P.append(g.resize((w,H),Image.LANCZOS).tobytes())
            dat+=P[0]+P[1]
        cab.append(t)
    r=b'LET1'+struct.pack('<I',len(tam))+b''.join(cab); assert len(r)==base; open(d+'/marcas.bin','wb').write(r+dat); print(len(r+dat))
if __name__=='__main__': main(sys.argv[1])
