# Paints the Classic Inglewood panel: a 1930s "large letter" linen postcard, drawn as vectors and then printed badly on purpose.
# python art/postcard.py   (needs cairosvg, fonttools, numpy, scipy, pillow)  ->  assets/postcard.jpg
import io, math, os
import cairosvg, numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
from fontTools.ttLib import TTFont
from fontTools.pens.svgPathPen import SVGPathPen
from fontTools.pens.boundsPen import BoundsPen
assets=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','assets')
INK='#1c2733';SEA='#2c7c84';CORAL='#cf5b3e';SAND='#f1e2bd';GOLD='#e9b04a';NAVY='#1f4460'
def fnt(f):
    t=TTFont(os.path.join(assets,f));return t,t.getGlyphSet(),t.getBestCmap(),t['head'].unitsPerEm
def path(f,ch):
    t,gs,cm,_=f;g=gs[cm[ord(ch)]];p=SVGPathPen(gs);g.draw(p);b=BoundsPen(gs);g.draw(b);return p.getCommands(),b.bounds,g.width
big=fnt('LeagueGothic.ttf');script=fnt('Yellowtail.ttf')
s=['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1000 650"><defs>'
 '<linearGradient id="sky" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#3f93a6"/><stop offset=".45" stop-color="#8cc2b4"/><stop offset=".78" stop-color="#f3d79a"/><stop offset="1" stop-color="#ee9d6c"/></linearGradient>'
 '<linearGradient id="in" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#f7c04f"/><stop offset=".5" stop-color="#f08a4e"/><stop offset="1" stop-color="#d9583f"/></linearGradient>'
 '<linearGradient id="card" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#f4e8c8"/><stop offset="1" stop-color="#e6d2a1"/></linearGradient>']
word='INGLEWOOD';W=[path(big,c) for c in word];x0,x1,base,cap=128,872,232,138
capH=path(big,'I')[1][3];kx=(x1-x0)/sum(w for *_,w in W);ky=cap/capH;x=x0;T=[]
for (d,b,w) in W:T.append(f'<path transform="translate({x:.1f} {base}) scale({kx:.5f} {-ky:.5f})" d="{d}"/>');x+=w*kx
s.append('<clipPath id="let">'+''.join(T)+'</clipPath></defs>')
s.append('<rect width="1000" height="262" fill="url(#sky)"/>')
for i in range(-20,21):                                                     # rays behind the word
    a,b=math.radians(i*4.6),math.radians(i*4.6+2.3);s.append(f'<path d="M500 262L{500+1200*math.sin(a):.0f} {262-1200*math.cos(a):.0f}L{500+1200*math.sin(b):.0f} {262-1200*math.cos(b):.0f}z" fill="#fff3cf" opacity=".16"/>')
def cloud(x,y,k):return f'<g transform="translate({x} {y}) scale({k})"><path d="M-60 0C-62 -18 -40 -24 -32 -16C-26 -36 4 -36 8 -20C22 -32 46 -20 40 -8C58 -10 62 0 56 0z" fill="#fbeecb" stroke="{INK}" stroke-width="{1.6/k:.1f}" opacity=".92"/></g>'
s+=[cloud(250,44,.7),cloud(770,40,.8),cloud(905,96,.55)]
s.append(f'<path d="M0 214C60 188 120 206 190 192C260 178 300 204 380 196H640C720 184 760 200 830 186C900 176 950 200 1000 190V262H0z" fill="#6f8f8c" stroke="{INK}" stroke-width="2"/><rect y="222" width="1000" height="40" fill="{SEA}"/>')
for r in range(4):                                                          # surf
    s.append('<path d="'+''.join(f'M{x+(r%2)*22} {229+r*9}q11 -7 22 0' for x in range(-20,1010,44))+f'" fill="none" stroke="#cfe5d3" stroke-width="{1.4+r*.35}" opacity=".75"/>')
s.append('<rect y="258" width="1000" height="4" fill="#1c2733"/>')
# the big letters: a deep side, a cream edge, and inside them the whole coast
for i in range(16,0,-1):s.append(f'<g transform="translate({i*.75} {i*.8})" fill="{NAVY if i<15 else INK}" stroke="{NAVY if i<15 else INK}" stroke-width="{70 if i<15 else 100}" stroke-linejoin="round">{"".join(T)}</g>')
s.append(f'<g fill="{INK}" stroke="{INK}" stroke-width="112" stroke-linejoin="round">{"".join(T)}</g><g fill="{SAND}" stroke="{SAND}" stroke-width="76" stroke-linejoin="round">{"".join(T)}</g><g fill="{INK}" stroke="{INK}" stroke-width="16">{"".join(T)}</g>')
s.append('<g clip-path="url(#let)"><rect y="80" width="1000" height="180" fill="url(#in)"/>')
for i in range(30):
    a,b=math.radians(i*12),math.radians(i*12+6);s.append(f'<path d="M500 176L{500+700*math.cos(a):.0f} {176+700*math.sin(a):.0f}L{500+700*math.cos(b):.0f} {176+700*math.sin(b):.0f}z" fill="#ffe39a" opacity=".45"/>')
s.append(f'<circle cx="500" cy="176" r="44" fill="#fbe9ae" stroke="{INK}" stroke-width="2"/><path d="M100 196C160 156 200 168 250 176C290 150 330 168 390 190H620C690 160 740 172 780 166C820 158 860 178 900 172V250H100z" fill="#4d7f74" stroke="{INK}" stroke-width="2"/><path d="M100 194H900V250H100z" fill="#2f8d92" stroke="{INK}" stroke-width="2"/>')
for r in range(4):s.append('<path d="'+''.join(f'M{x+(r%2)*16} {205+r*8}q8 -6 16 0' for x in range(100,900,32))+'" fill="none" stroke="#d9ecd6" stroke-width="1.7"/>')
for x,y,k in((168,196,1),(420,200,1.15),(690,198,.95),(810,204,1.2)):s.append(f'<g transform="translate({x} {y}) scale({k})" stroke="{INK}" stroke-width="1.8" stroke-linejoin="round"><path d="M-2 -4V-54L-26 -8z" fill="#fbf0d2"/><path d="M2 -4V-46L20 -8z" fill="#f0d59b"/><path d="M-24 -4H22L14 6H-16z" fill="{CORAL}"/></g>')
for x,h in((262,74),(284,92),(306,64)):s.append(f'<path d="M{x-10} 194V{194-h}H{x-5}V{186-h}H{x+5}V{194-h}H{x+10}V194z" fill="#f3e2b6" stroke="{INK}" stroke-width="1.8"/><path d="M{x-4} {200-h}V190M{x+4} {200-h}V190" stroke="{INK}" stroke-width="1.6" opacity=".7"/>')
s.append(f'<path d="M574 194V150H640V194zM584 150C584 124 630 124 630 150z" fill="#f3e2b6" stroke="{INK}" stroke-width="1.8"/><path d="M582 160H632M582 172H632M582 184H632M607 131V120" stroke="{INK}" stroke-width="1.6"/></g>')
def write(t,x,y,size,fill,edge):
    k=size/script[3];o='';X=x
    for ch in t:
        if ch==' ':X+=script[0]['hmtx'][script[2][32]][0]*k;continue
        d,_,w=path(script,ch);o+=f'<path transform="translate({X:.1f} {y}) scale({k:.5f} {-k:.5f})" d="{d}"/>';X+=w*k
    return f'<g transform="rotate(-4 {x} {y})"><g transform="translate(2.500 3)" fill="{INK}" stroke="{INK}" stroke-width="{7/k:.0f}" stroke-linejoin="round">{o}</g><g fill="{fill}" stroke="{edge}" stroke-width="{0/k:.0f}">{o}</g></g>'
s.append(write('Greetings from Classic',150,79,58,'#fbf0d2',INK))
# the back of the card, where the knobs are
s.append(f'<rect y="262" width="1000" height="388" fill="url(#card)"/><rect x="12" y="274" width="976" height="184" rx="6" fill="none" stroke="{SEA}" stroke-width="2.500"/><rect x="17" y="279" width="966" height="174" rx="4" fill="none" stroke="{SEA}" stroke-width="1"/>')
for x in(504,752):s.append(f'<path d="M{x} 290V442" stroke="{SEA}" stroke-width="1.600" stroke-dasharray="7 5"/>')
s.append(f'<path d="M12 568H988" stroke="{SEA}" stroke-width="1.600"/></svg>')
im=Image.open(io.BytesIO(cairosvg.svg2png(''.join(s).encode(),output_width=2400,output_height=1560))).convert('RGB');A=np.asarray(im).astype(np.float32)
A[:,2:,0]=A[:,:-2,0].copy();A[:-1,:,2]=A[1:,:,2].copy()               # the plates never quite line up
rng=np.random.default_rng(1937);n=lambda q:(lambda v:v/np.abs(v).max())(gaussian_filter(rng.standard_normal(A.shape[:2]).astype(np.float32),q))
yy,xx=np.mgrid[0:A.shape[0],0:A.shape[1]];linen=np.sin(xx*2*np.pi/6.0)*.5+np.sin(yy*2*np.pi/6.0)*.5
thread=1+.028*linen+.05*n((.6,9))+.05*n((9,.6))+.05*n(70);edge=np.minimum(np.minimum(xx,A.shape[1]-xx),np.minimum(yy,A.shape[0]-yy))/90.0
A*=(thread*(.90+.10*np.clip(edge,0,1)))[...,None];A=A*np.array([1,.985,.93])+np.array([5,4,2])
Image.fromarray(np.clip(A,0,255).astype(np.uint8)).save(os.path.join(assets,'postcard.jpg'),quality=90)
