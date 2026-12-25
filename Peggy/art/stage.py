# Paints Peggy's stage: a 1930s theatre title card, drawn as vectors and then aged like an old print.
# python art/stage.py   (needs cairosvg, fonttools, numpy, scipy, pillow)  ->  assets/stage.jpg
import io, math, os, sys
import cairosvg, numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
from fontTools.ttLib import TTFont
from fontTools.pens.svgPathPen import SVGPathPen
from fontTools.pens.boundsPen import BoundsPen
here=os.path.dirname(os.path.abspath(__file__)); assets=os.path.join(here,'..','assets')
I='#1d1512';CR='#eadcb8';BR='#9c3b2a';BD='#6a231c';TL='#3f6a66';TD='#1f3a3b';OC='#c4933c';SK='#efcfa8';GL='#f1e8d0';HR='#a5512a';HD='#6d2e18';HL='#cf8145'
font=TTFont(os.path.join(assets,'Limelight.ttf'));gs=font.getGlyphSet();cmap=font.getBestCmap()
def glyph(ch):
    g=gs[cmap[ord(ch)]];p=SVGPathPen(gs);g.draw(p);b=BoundsPen(gs);g.draw(b);return p.getCommands(),b.bounds,g.width
def word(t,x,y,size,fill,track=0,extra=''):
    k=size/font['head'].unitsPerEm;o=[]
    for ch in t:
        if ch!=' ':
            d,_,w=glyph(ch);o.append(f'<path transform="translate({x:.2f} {y}) scale({k:.5f} {-k:.5f})" d="{d}" fill="{fill}" {extra}/>')
        else:w=font['hmtx'][cmap[32]][0]
        x+=w*k+track
    return ''.join(o),x

def drape(x0,x1,y0,y1,folds,flip=1):
    s='';w=(x1-x0)/folds
    for i in range(folds):
        a=x0+i*w;s+=f'<path d="M{a:.1f} {y0}C{a+4*flip:.1f} {(y0+y1)/2} {a-3*flip:.1f} {y1-40} {a:.1f} {y1}H{a+w:.1f}C{a+w-3*flip:.1f} {y1-40} {a+w+4*flip:.1f} {(y0+y1)/2} {a+w:.1f} {y0}z" fill="url(#fold)"/>'
    return s
def scene():
    s=['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1000 650" width="1000" height="650"><defs>',
    f'<linearGradient id="fold"><stop offset="0" stop-color="#3d1411"/><stop offset=".35" stop-color="{BR}"/><stop offset=".6" stop-color="#b2523b"/><stop offset="1" stop-color="#3d1411"/></linearGradient>',
    f'<linearGradient id="swag" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#4a1814"/><stop offset=".55" stop-color="{BR}"/><stop offset="1" stop-color="#58201a"/></linearGradient>',
    f'<radialGradient id="back" cx=".5" cy=".9" r=".9"><stop offset="0" stop-color="#5f8a80"/><stop offset="1" stop-color="{TD}"/></radialGradient>',
    f'<radialGradient id="pool"><stop offset="0" stop-color="#f3e3b4" stop-opacity=".62"/><stop offset=".55" stop-color="#e3c98b" stop-opacity=".28"/><stop offset="1" stop-color="#e3c98b" stop-opacity="0"/></radialGradient>',
    f'<linearGradient id="floor" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#5d3a20"/><stop offset="1" stop-color="#a87440"/></linearGradient>',
    f'<linearGradient id="wood" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#7a4a26"/><stop offset=".5" stop-color="#4d2b16"/><stop offset="1" stop-color="#2c170d"/></linearGradient>',
    f'<linearGradient id="ivory" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#f2e6c6"/><stop offset="1" stop-color="#d9c496"/></linearGradient></defs>']
    s.append('<rect width="1000" height="650" fill="#1a1210"/><rect width="1000" height="236" fill="url(#back)"/>')
    for i in range(-16,17):                                                 # Deco sunburst on the backcloth
        a=math.radians(i*7);b=math.radians(i*7+3.5);s.append(f'<path d="M500 236L{500+1100*math.sin(a):.0f} {236-1100*math.cos(a):.0f}L{500+1100*math.sin(b):.0f} {236-1100*math.cos(b):.0f}z" fill="#f0e0b0" opacity=".085"/>')
    s.append(f'<rect y="206" width="1000" height="46" fill="url(#floor)"/><path d="M0 206H1000" stroke="{I}" stroke-width="2.500"/>')
    for i in range(-14,15):s.append(f'<path d="M{500+i*52} 206L{500+i*74} 252" stroke="{I}" stroke-width="1.400" opacity=".6"/>')
    s.append(f'<ellipse cx="500" cy="150" rx="440" ry="150" fill="url(#pool)"/><path d="M-10 -10L60 -10L330 206L170 206zM1010 -10L940 -10L670 206L830 206z" fill="#f3e3b4" opacity=".10"/><ellipse cx="500" cy="229" rx="360" ry="16" fill="#f0d79a" opacity=".16"/>')
    s.append(drape(-6,58,0,247,4)+f'<path d="M58 0C61 90 57 170 58 247" stroke="{I}" stroke-width="3" fill="none"/>'+drape(956,1006,0,247,3,-1)+f'<path d="M956 0C952 90 958 170 956 247" stroke="{I}" stroke-width="3" fill="none"/>')
    for i in range(5):                                                      # the valance and its fringe
        a=i*200;s.append(f'<path d="M{a} -4H{a+200}C{a+186} 44 {a+146} 58 {a+100} 58C{a+54} 58 {a+14} 44 {a} -4z" fill="url(#swag)" stroke="{I}" stroke-width="2.500"/>')
        for k in range(3):s.append(f'<path d="M{a+6+k*5} {4+k*3}C{a+34+k*7} {40-k*9} {a+70} {47-k*12} {a+100} {47-k*12}C{a+130} {47-k*12} {a+166-k*7} {40-k*9} {a+194-k*5} {4+k*3}" fill="none" stroke="#2f0f0d" stroke-width="2" opacity=".7"/>')
        for k in range(33):
            t=(k+.5)/33;u=1-t;x=a+200*u**3*0+3*u*u*t*14+3*u*t*t*54+t**3*100 if 0 else None
            q=abs(2*t-1);x=a+200*t;y=58-62*q**3.1;s.append(f'<path d="M{x:.1f} {y:.1f}v8" stroke="{I}" stroke-width="5"/><path d="M{x:.1f} {y:.1f}v7" stroke="{OC}" stroke-width="3"/>')
    # her name, lettered for the marquee
    W=[glyph(c) for c in'PEGGY'];k=182/font['head'].unitsPerEm;x=132;let=[]
    span=sum(w for _,_,w in W)*k;stretch=728/span
    for i,(d,b,w) in enumerate(W):
        cx=x+w*k*stretch/2;t=(cx-496)/364;y=196+10*t*t-10;let.append(f'translate({x:.1f} {y:.1f}) rotate({[-3,2,-2,2.5,3][i]} {w*k*stretch/2:.1f} -60) scale({k*stretch:.5f} {-k:.5f})');x+=w*k*stretch
    inv=1/k
    for dx,dy in[(j*.8,j) for j in range(9,0,-1)]:
        for (d,_,_),m in zip(W,let):s.append(f'<g transform="translate({dx} {dy})"><path transform="{m}" d="{d}" fill="{BR if dy<8 else I}" stroke="{I if dy>8 else BR}" stroke-width="{(9 if dy>8 else 2)*inv}" stroke-linejoin="round"/></g>')
    for (d,_,_),m in zip(W,let):s.append(f'<path transform="{m}" d="{d}" fill="{I}" stroke="{I}" stroke-width="{7*inv}" stroke-linejoin="round"/>')
    for (d,_,_),m in zip(W,let):s.append(f'<path transform="{m}" d="{d}" fill="{CR}"/>')
    t,_=word('IN THREE ACTS',0,0,19,CR,3.2);_,e=word('IN THREE ACTS',0,0,19,CR,3.2);x0=500-e/2
    s.append(f'<g transform="translate({x0:.1f} 233)">{word("IN THREE ACTS",0,0,19,I,3.2,"stroke=%r stroke-width=%r"%(I,"380"))[0]}{t}</g>')
    for a,b in((x0-150,x0-16),(x0+e+12,x0+e+146)):s.append(f'<path d="M{a} 224H{b}M{a+(26 if a<500 else 0)} 229.500H{b-(0 if a<500 else 26)}" stroke="{I}" stroke-width="5"/><path d="M{a} 224H{b}M{a+(26 if a<500 else 0)} 229.500H{b-(0 if a<500 else 26)}" stroke="{OC}" stroke-width="2.200"/>')
    # the front of the stage: a walnut cabinet with an ivory face, stepped like a 1930s radio
    s.append(f'<rect y="250" width="1000" height="400" fill="#241510"/>')
    for i in range(50):s.append(f'<path d="M{i*20+10} 250V650" stroke="#0f0806" stroke-width="7" opacity=".45"/><path d="M{i*20+15} 250V650" stroke="#5a3722" stroke-width="2" opacity=".5"/>')
    s.append(f'<rect y="248" width="1000" height="7" fill="{OC}" stroke="{I}" stroke-width="2"/>')
    s.append(f'<rect x="18" y="268" width="964" height="204" rx="34" fill="{I}"/><rect x="22" y="271" width="956" height="197" rx="31" fill="url(#wood)"/><rect x="36" y="279" width="928" height="181" rx="24" fill="{OC}" stroke="{I}" stroke-width="2.500"/><rect x="41" y="284" width="918" height="171" rx="20" fill="url(#ivory)" stroke="{I}" stroke-width="2.200"/>')
    for y in(290,295,300):s.append(f'<path d="M{64+(y-290)} {y}H{936-(y-290)}" stroke="{BR}" stroke-width="{2.6-(y-290)*.14}" opacity=".0"/>')
    for x in(198,664):
        for d,w in((-6,1.4),(0,3.2),(6,1.4)):s.append(f'<path d="M{x+d} 296V443" stroke="{BR}" stroke-width="{w}"/>')
        for y in(296,443):s.append(f'<path d="M{x-12} {y}H{x+12}" stroke="{I}" stroke-width="2.500"/>')
    s.append('</svg>');return ''.join(s)

S=2.4;w,h=int(1000*S),int(650*S)
im=Image.open(io.BytesIO(cairosvg.svg2png(scene().encode(),output_width=w,output_height=h))).convert('RGB');A=np.asarray(im).astype(np.float32)
r=np.random.default_rng(1934);n=lambda s:(lambda q:q/q.std())(gaussian_filter(r.standard_normal((h,w)).astype(np.float32),s))
for c,(dx) in enumerate((0,1,0)):A[...,c]=np.roll(A[...,c],dx,1)                     # inks never lined up perfectly
A=np.stack([gaussian_filter(A[...,c],.75) for c in range(3)],-1);lum=A.mean(-1,keepdims=True);glow=np.stack([gaussian_filter(A[...,c],14) for c in range(3)],-1);A=A*.9+glow*.1
yy,xx=np.mgrid[0:h,0:w].astype(np.float32);v=1-.20*np.clip((((xx/w-.5)*1.7)**2+((yy/h-.5)*1.5)**2),0,1)
A=A*v[...,None]*(1+.022*n(1.0)+.018*n(5)+.014*n(40))[...,None]
A=A*np.array([1.0,.975,.90])+np.array([10,8,5])
Image.fromarray(np.clip(A,0,255).astype(np.uint8)).save(os.path.join(assets,'stage.jpg'),quality=88)
