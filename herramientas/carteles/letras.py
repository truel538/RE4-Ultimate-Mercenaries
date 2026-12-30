# letras.bin: las letras con las que el Modo Desafio escribe en plena partida (Inter SemiBold, licencia libre OFL), en tres tamanos.
# Cada letra son dos dibujos en gris: el relleno y el borde. Uso: letras.py carpeta
from PIL import Image,ImageDraw,ImageFont
import sys,struct
F='/usr/share/fonts/opentype/inter/InterDisplay-SemiBold.otf'; B=3
def main(d):
    cab=[]; dat=b''; tam=(32,24,40); base=8+len(tam)*(4+224*6)
    for al in tam:
        q=4; f=ImageFont.truetype(F,al*q); H=round(al*1.22)+2*B; t=struct.pack('<4B',H,B,0,0)
        for c in range(32,256):
            s=bytes([c]).decode('latin1'); an=f.getlength(s)*1.06/q if c<127 or c>=161 else 0; w=round(an)+2*B if an else 0; t+=struct.pack('<HI',w,base+len(dat))
            if not w: continue
            P=[]
            for borde in (0,B-.6):
                I=Image.new('L',(round(w*q/1.06)+1,H*q)); ImageDraw.Draw(I).text((B*q/1.06,(B+al*.96)*q),s,font=f,fill=255,anchor='ls',stroke_width=round(borde*q)); P.append(I.resize((w,H),Image.LANCZOS).tobytes())
            dat+=P[0]+P[1]
        cab.append(t)
    r=b'LET1'+struct.pack('<I',len(tam))+b''.join(cab); assert len(r)==base; open(d+'/letras.bin','wb').write(r+dat); print(len(r+dat))
if __name__=='__main__': main(sys.argv[1])
