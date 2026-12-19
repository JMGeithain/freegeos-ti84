#!/usr/bin/env python3
"""Programmsymbol von Ti84: dunkler Grafikrechner mit hellem
Display (Parabel), blauer 2nd- und gruener ALPHA-Taste und
Tastenfeld, Punkt fuer Punkt in den 16 GEOS-Farben.
Erzeugt Ti84/ticon.goh (gross 64x40, normal 48x30, klein
32x20, Mini 15x15), Ti84/tlogo.goh (72x72 fuer Info),
icon/ti84-64x40.pcx und icon/vorschau.png.
Aufruf: python3 make_icon.py"""
import os
from PIL import Image
here = os.path.dirname(os.path.abspath(__file__))
GEOS = [(0,0,0),(0,0,170),(0,170,0),(0,170,170),(170,0,0),(170,0,170),(170,85,0),
        (170,170,170),(85,85,85),(85,85,255),(85,255,85),(85,255,255),(255,85,85),
        (255,85,255),(255,255,85),(255,255,255)]
T=-1
BLACK,BLUE,GREEN,CYAN,RED,BROWN,LGRAY,DGRAY,LBLUE,LGREEN,WHITE=0,1,2,3,4,6,7,8,9,10,15

def rect(img,x0,y0,x1,y1,c):
    H,W=len(img),len(img[0])
    for y in range(max(0,int(y0)),min(H,int(y1)+1)):
        for x in range(max(0,int(x0)),min(W,int(x1)+1)):
            img[y][x]=c

def icon(W,H):
    img=[[T]*W for _ in range(H)]
    # Gehaeuse mittig, hochkant wie das Original
    bw=W*0.52; bh=H*0.94
    x0=(W-bw)/2; y0=(H-bh)/2; x1=x0+bw; y1=y0+bh
    rect(img,x0,y0,x1,y1,BLACK)
    rect(img,x0+1,y0+1,x1-1,y1-1,DGRAY)
    rect(img,x0+2,y0+2,x1-2,y1-2,BLACK)
    # Display hell mit Parabel
    dx0=x0+bw*0.10; dx1=x1-bw*0.10; dy0=y0+bh*0.07; dy1=y0+bh*0.34
    rect(img,dx0,dy0,dx1,dy1,WHITE)
    if W>=20:
        for i in range(int(dx1-dx0)):
            t=i/max(1,(dx1-dx0)-1)*2-1
            yy=dy1-2-(t*t)*(dy1-dy0-4)
            rect(img,dx0+i,yy,dx0+i,yy,BLUE)
        # Achsen
        rect(img,(dx0+dx1)/2,dy0+1,(dx0+dx1)/2,dy1-1,LGRAY)
    # Tastenfeld: Reihen, 2nd blau, ALPHA gruen, Zahlen hell
    rows=6 if H>=30 else 4
    cols=5
    ky0=y0+bh*0.42; ky1=y1-bh*0.05
    for r in range(rows):
        for c in range(cols):
            kx0=x0+bw*0.08+c*bw*0.84/cols
            kx1=x0+bw*0.08+(c+1)*bw*0.84/cols-1
            kyy0=ky0+r*(ky1-ky0)/rows
            kyy1=ky0+(r+1)*(ky1-ky0)/rows-1
            col=LGRAY
            if r==0 and c==0: col=LBLUE
            elif r==1 and c==0: col=LGREEN
            elif r>=rows-2 and 1<=c<=3: col=WHITE
            elif r==rows-1 and c==4: col=CYAN
            rect(img,kx0,kyy0,kx1,kyy1,col)
    return img

SIZES=[('GLargeIconMoniker','large','icon',64,40),
       ('GSmallIconMoniker','standard','icon',48,30),
       ('GTinyIconMoniker','tiny','icon',32,20),
       ('GMiniIconMoniker','tiny','tool',15,15)]

def bitmap(img):
    W=len(img[0]); out=[]
    for row in img:
        for x in range(0,W,8):
            b=0
            for k in range(8):
                if x+k<W and row[x+k]!=T: b|=0x80>>k
            out.append(b)
        for x in range(0,W,2):
            a=max(row[x],0); b=max(row[x+1],0) if x+1<W else 0
            out.append((a<<4)|b)
    return out

def fmt(d):
    return ',\n'.join('\t\t'+', '.join('0x%02x'%v for v in d[i:i+16]) for i in range(0,len(d),16))

def to_image(img,bg):
    W,H=len(img[0]),len(img)
    im=Image.new('RGB',(W,H),bg)
    for y in range(H):
        for x in range(W):
            if img[y][x]!=T: im.putpixel((x,y),GEOS[img[y][x]])
    return im

parts=['/* Erzeugt von tools/make_icon.py - Ti84-Symbol (Grafikrechner, durchsichtig) */\n\n']
imgs=[]
for name,size,style,W,H in SIZES:
    img=icon(W,H); imgs.append(img); d=bitmap(img)
    parts.append('@visMoniker %s = {\n    size = %s;\n    style = %s;\n    aspectRatio = normal;\n'
                 '    color = color4;\n    cachedSize = %d, %d;\n    gstring {\n'
                 '\tGSDrawBitmapAtCP(%d),\n\tBitmap(%d, %d, BMC_UNCOMPACTED, (BMF_4BIT | BMT_MASK)),\n'
                 '%s,\n\tGSEndString()\n    }\n}\n\n'%(name,size,style,W,H,len(d)+6,W,H,fmt(d)))
open(os.path.join(here,'..','Ti84','ticon.goh'),'w').write(''.join(parts))

# Logo 72x72 fuer das Info-Fenster, gleiches Motiv groesser
img=icon(72,72); d=bitmap(img)
logo=('/* Erzeugt von tools/make_icon.py - Ti84-Logo fuer Info */\n\n'
      '@visMoniker GAboutLogo = {\n    size = standard;\n    style = icon;\n'
      '    color = color8;\n    aspectRatio = normal;\n    cachedSize = 72, 72;\n'
      '    gstring {\n        GSDrawBitmapAtCP (%d),\n'
      '        Bitmap (72, 72, BMC_UNCOMPACTED, (BMF_4BIT | BMT_MASK)),\n'
      '%s,\n        GSEndString()\n    }\n}\n'%(len(d)+6,fmt(d)))
open(os.path.join(here,'..','Ti84','tlogo.goh'),'w').write(logo)

pal=Image.new('P',(64,40)); flat=[]
for c in GEOS: flat+=list(c)
pal.putpalette(flat+[0]*(768-len(flat)))
pal.putdata([15 if v==T else v for row in imgs[0] for v in row])
pal.save(os.path.join(here,'..','icon','ti84-64x40.pcx'))
row=[]
for bg in ((255,255,255),(170,170,170)):
    ims=[to_image(i,bg).resize((len(i[0])*4,len(i)*4),Image.NEAREST) for i in imgs]
    w=sum(i.width for i in ims)+20*len(ims)
    canvas=Image.new('RGB',(w,170),bg); x=10
    for i in ims:
        canvas.paste(i,(x,5)); x+=i.width+20
    row.append(canvas)
prev=Image.new('RGB',(row[0].width,340))
prev.paste(row[0],(0,0)); prev.paste(row[1],(0,170))
prev.save(os.path.join(here,'..','icon','vorschau.png'))
print('ticon.goh, tlogo.goh, ti84-64x40.pcx und vorschau.png geschrieben')
