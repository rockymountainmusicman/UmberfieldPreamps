# Paints the Classic Petaluma panel: the front of a 1940s jukebox, walnut and glowing plastic, drawn as vectors and then lit from inside.
# python art/jukebox.py   (needs cairosvg, fonttools, numpy, scipy, pillow)  ->  assets/jukebox.jpg
import io, math, os
import cairosvg, numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
from fontTools.ttLib import TTFont
from fontTools.pens.svgPathPen import SVGPathPen
assets=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','assets')
W,H,K=1000,720,2.4
def fnt(f):
    t=TTFont(os.path.join(assets,f));return t.getGlyphSet(),t.getBestCmap(),t['head'].unitsPerEm
def text(t,f,x,y,size,extra=0):                                             # centred on x
    gs,cm,u=f;k=size/u;w=sum(gs[cm[ord(c)]].width*k+extra for c in t)-extra;X=x-w/2;o=''
    for c in t:
        g=gs[cm[ord(c)]];p=SVGPathPen(gs);g.draw(p);o+=f'<path transform="translate({X:.1f} {y}) scale({k:.5f} {-k:.5f})" d="{p.getCommands()}"/>';X+=g.width*k+extra
    return o
neon=fnt('Monoton.ttf');script=fnt('Yellowtail.ttf')
defs=('<defs><linearGradient id="chrome" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#f6f4ee"/><stop offset=".35" stop-color="#a9adb0"/><stop offset=".5" stop-color="#4d5256"/><stop offset=".62" stop-color="#d8d9d6"/><stop offset="1" stop-color="#83888b"/></linearGradient>'
 '<linearGradient id="chromeV" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#6d7276"/><stop offset=".3" stop-color="#f6f4ee"/><stop offset=".55" stop-color="#8d9295"/><stop offset="1" stop-color="#43484b"/></linearGradient>'
 '<linearGradient id="plastic" gradientUnits="userSpaceOnUse" x1="0" y1="0" x2="0" y2="720"><stop offset="0" stop-color="#ffcf55"/><stop offset=".22" stop-color="#ff8a2a"/><stop offset=".45" stop-color="#e23a24"/><stop offset=".7" stop-color="#ff8a2a"/><stop offset="1" stop-color="#ffcf55"/></linearGradient>'
 '<linearGradient id="plastic2" gradientUnits="userSpaceOnUse" x1="0" y1="0" x2="0" y2="720"><stop offset="0" stop-color="#7fd08a"/><stop offset=".4" stop-color="#2f9c74"/><stop offset="1" stop-color="#7fd08a"/></linearGradient>'
 '<radialGradient id="dome" gradientUnits="userSpaceOnUse" cx="500" cy="236" r="430"><stop offset="0" stop-color="#7a2a1a"/><stop offset=".5" stop-color="#431318"/><stop offset="1" stop-color="#1b0a12"/></radialGradient>'
 '<linearGradient id="panel" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#2c1a16"/><stop offset="1" stop-color="#190f0e"/></linearGradient></defs>')
def svg(body):return np.asarray(Image.open(io.BytesIO(cairosvg.svg2png((f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}">'+defs+body+'</svg>').encode(),output_width=int(W*K),output_height=int(H*K)))).convert('RGBA')).astype(np.float32)/255
def arch(i,close=True):                                                     # the cabinet's outline, i steps in from the edge
    return f'M{i} {H+20}V{214}C{i} {70+i*.6:.0f} {250+i*.55:.0f} {i*.9:.0f} 500 {i*.9:.0f}S{W-i} {70+i*.6:.0f} {W-i} 214V{H+20}'+('z' if close else '')
def band(a,b):return arch(a)+' '+arch(b)                                    # evenodd ring between two outlines
# wood
rng=np.random.default_rng(1946);h,w=int(H*K),int(W*K);yy,xx=np.mgrid[0:h,0:w].astype(np.float32)
n=lambda s:(lambda v:v/np.abs(v).max())(gaussian_filter(rng.standard_normal((h,w)).astype(np.float32),s))
grain=np.sin((xx*.045+n((90,30))*16+n((40,8))*3))*.5+.5;wood=np.stack([.30+.16*grain,.145+.09*grain,.075+.05*grain],-1)*(1+.18*n((40,.8)))[...,None]*.9
A=wood.copy()
def over(L):
    a=L[...,3:];A[...]=L[...,:3]*a+A*(1-a)
over(svg(f'<path d="{arch(6)}" fill="none" stroke="#0c0708" stroke-width="7" opacity=".8"/>'))
glow=svg(f'<path fill-rule="evenodd" d="{band(12,34)}" fill="url(#plastic)"/><path fill-rule="evenodd" d="{band(42,52)}" fill="url(#plastic2)"/>')
ribs=''.join(f'<path d="M13 {y}H33M967 {y}H987" stroke="#fff3c8" stroke-width="1.200" opacity=".35"/>' for y in range(250,720,13))
over(glow);over(svg(ribs+f'<path d="{arch(17,False)}" fill="none" stroke="#fff6d2" stroke-width="4" opacity=".55"/><path d="{arch(45,False)}" fill="none" stroke="#f0ffe8" stroke-width="2" opacity=".6"/>'))
over(svg(''.join(f'<path d="{arch(i,False)}" fill="none" stroke="#17100f" stroke-width="7"/><path d="{arch(i,False)}" fill="none" stroke="url(#chromeV)" stroke-width="4.500"/>' for i in(11,38,56))))
# the window in the dome, with the record rising behind the glass
fan=''.join(f'<path d="M500 240L{500+700*math.cos(a):.0f} {240-700*math.sin(a):.0f}L{500+700*math.cos(a+.065):.0f} {240-700*math.sin(a+.065):.0f}z" fill="#ffb45a" opacity=".10"/>' for a in [i*math.pi/24 for i in range(24)])
over(svg(f'<clipPath id="d"><path d="{arch(59)}"/></clipPath><g clip-path="url(#d)"><rect width="1000" height="240" fill="url(#dome)"/>{fan}<rect y="240" width="1000" height="360" fill="url(#panel)"/><rect y="600" width="1000" height="130" fill="#1a0d0a" opacity=".45"/></g>'))
rec='<clipPath id="r"><rect width="1000" height="238"/></clipPath><g clip-path="url(#r)"><circle cx="500" cy="250" r="176" fill="#0b090a"/>'+''.join(f'<circle cx="500" cy="250" r="{r}" fill="none" stroke="#3d3534" stroke-width=".8" opacity="{.9 if r%16 else .3}"/>' for r in range(66,174,4))+'</g>'
over(svg(rec))
title=text('PETALUMA',neon,500,193,84,6);small=text('Classic',script,500,96,47)
halo=svg(f'<g fill="#ff6a2a">{title}</g><g fill="#46e0b0">{small}</g>');tube=svg(f'<g fill="#ffe3b0">{title}</g><g fill="#d6fff0">{small}</g>')
over(svg(f'<g transform="translate(3 4)" fill="#080405" opacity=".8">{title}{small}</g>'))
# chrome mouldings and the wells for the controls
def well(x,y,w,h,r=10):return f'<rect x="{x-4}" y="{y-4}" width="{w+8}" height="{h+8}" rx="{r+4}" fill="#0a0606"/><rect x="{x-3}" y="{y-3}" width="{w+6}" height="{h+6}" rx="{r+3}" fill="url(#chrome)"/><rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="#160c0c"/>'
bars=''.join(f'<rect x="60" y="{y}" width="880" height="7" fill="url(#chrome)" stroke="#0a0606" stroke-width="1"/>' for y in(238,392,594))
weave='<defs><pattern id="g" width="14" height="14" patternUnits="userSpaceOnUse"><path d="M0 7L7 0L14 7L7 14z" fill="none" stroke="#6b4527" stroke-width="1.100"/></pattern></defs>'
over(svg(weave+f'<rect x="60" y="399" width="880" height="195" fill="url(#g)" opacity=".42"/>{bars}{well(70,254,498,130)}{well(582,254,348,130)}{well(706,410,224,174)}'))
# light: everything that glows spills onto what is round it
light=np.zeros_like(A)
for L,s,k in((glow,26,.42),(halo,7,1.0),(halo,24,.8)):
    m=L[...,:3]*L[...,3:]
    for c in range(3):light[...,c]+=gaussian_filter(m[...,c],s*K/2)*k
A=1-(1-np.clip(A,0,1))*(1-np.clip(light,0,1));over(tube)
A*=(1+.012*rng.standard_normal((h,w)).astype(np.float32))[...,None]
Image.fromarray((np.clip(A,0,1)*255).astype(np.uint8)).save(os.path.join(assets,'jukebox.jpg'),quality=90)
