# Paints The Bumblebee's panel: a 1930s air race poster above a cockpit of engine-turned metal. Drawn as vectors, then printed and aged.
# python art/airrace.py   (needs cairosvg, fonttools, numpy, scipy, pillow)  ->  assets/airrace.jpg
import io, math, os
import cairosvg, numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
from fontTools.ttLib import TTFont
from fontTools.pens.svgPathPen import SVGPathPen
assets=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','assets')
W,H,K,P=1000,720,2.4,232                                                     # P: where the poster ends and the cockpit begins
INK,HONEY,CREAM,AMBER='#17130f','#f6b51e','#f7e9c4','#d9821c'
def fnt(f):
    t=TTFont(os.path.join(assets,f));return t.getGlyphSet(),t.getBestCmap(),t['head'].unitsPerEm
def text(t,f,x,y,size,extra=0):                                             # centred on x
    gs,cm,u=f;k=size/u;w=sum(gs[cm[ord(c)]].width*k+extra for c in t)-extra;X=x-w/2;o=''
    for c in t:
        g=gs[cm[ord(c)]];p=SVGPathPen(gs);g.draw(p);o+=f'<path transform="translate({X:.1f} {y}) scale({k:.5f} {-k:.5f})" d="{p.getCommands()}"/>';X+=g.width*k+extra
    return o
deco,script,plain=fnt('Righteous.ttf'),fnt('OleoScript.ttf'),fnt('Jost-SemiBold.ttf')
def svg(body,defs=''):return np.asarray(Image.open(io.BytesIO(cairosvg.svg2png((f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}"><defs>{defs}</defs>{body}</svg>').encode(),output_width=int(W*K),output_height=int(H*K)))).convert('RGBA')).astype(np.float32)/255
rng=np.random.default_rng(1932);h,w=int(H*K),int(W*K);yy,xx=np.mgrid[0:h,0:w].astype(np.float32)
noise=lambda s:(lambda v:v/np.abs(v).max())(gaussian_filter(rng.standard_normal((h,w)).astype(np.float32),s))
# the cockpit: metal dressed with overlapping polished swirls, row by row
A=np.zeros((h,w,3),np.float32);step=17*K;tile=int(step*.74);ty,tx=np.mgrid[-tile:tile+1,-tile:tile+1].astype(np.float32);rr=np.hypot(tx,ty);th=np.arctan2(ty,tx);M=np.full((h,w),.66,np.float32)
swirl=.665+.12*np.cos(2*(th-.9))+.030*np.sin(rr*1.5)-.10*np.clip((rr-tile*.86)/(tile*.14),0,1);inside=rr<=tile
for j,cy in enumerate(np.arange(P*K-step,h+step,step*.86)):
    for cx in np.arange(-step+(j%2)*step*.5,w+step,step):
        x0,y0=int(cx)-tile,int(cy)-tile;a,b=max(0,y0),min(h,y0+2*tile+1);c,d=max(0,x0),min(w,x0+2*tile+1)
        if a<b and c<d:s=(slice(a-y0,b-y0),slice(c-x0,d-x0));M[a:b,c:d]=np.where(inside[s],swirl[s],M[a:b,c:d])
M=gaussian_filter(M,.8);M=.72+(M-.66)*.75+.03*noise(60)-.05*(yy/h)
for c,t in enumerate((1.0,.965,.89)):A[...,c]=M*t
def over(L):
    a=L[...,3:];A[...]=L[...,:3]*a+A*(1-a)
# the poster
sky='<linearGradient id="sky" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#1d4650"/><stop offset=".45" stop-color="#5f9488"/><stop offset=".8" stop-color="#eec873"/></linearGradient><linearGradient id="gold" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ffd75e"/><stop offset="1" stop-color="#f09a16"/></linearGradient><linearGradient id="steel" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#f1f0e8"/><stop offset=".5" stop-color="#8d9290"/><stop offset="1" stop-color="#4b504f"/></linearGradient>'
o=[f'<clipPath id="p"><rect width="{W}" height="{P}"/></clipPath><g clip-path="url(#p)"><rect width="{W}" height="{P}" fill="url(#sky)"/>']
sx,sy,hz=640,196,176
for i in range(40):a=math.pi*2*i/40;b=a+math.pi/40;o.append(f'<path d="M{sx} {sy}L{sx+1000*math.cos(a):.0f} {sy-1000*math.sin(a):.0f}L{sx+1000*math.cos(b):.0f} {sy-1000*math.sin(b):.0f}z" fill="#fff0b8" opacity=".15"/>')
def cloud(x,y,s,op=1):                                                       # flat streamlined clouds, cut with speed lines
    c=f'<g transform="translate({x} {y}) scale({s})" opacity="{op}"><path d="M0 0C6 -18 30 -20 38 -9C46 -34 84 -34 92 -10C106 -22 130 -14 130 0z" fill="{CREAM}"/>';return c+''.join(f'<rect x="{a}" y="{b}" width="{q}" height="3" fill="#5f9488" opacity=".55"/>' for a,b,q in((10,-6,58),(48,-13,40),(84,-5,40)))+'</g>'
o+=[cloud(22,62,.9),cloud(330,40,.62,.9),cloud(868,150,.75,.95),cloud(300,160,.7,.8)]
for hy,col,ph in((hz-10,'#6f8b5e',0),(hz-3,'#4f6f4c',2)):o.append(f'<path d="M0 {P}V{hy}'+''.join(f'Q{x+62} {hy-13-6*math.sin(x+ph):.0f} {x+125} {hy}' for x in range(0,1000,125))+f'V{P}z" fill="{col}"/>')
o.append(f'<rect y="{hz}" width="{W}" height="{P-hz}" fill="#8b6a1f"/>')
tones=['#f3b73a','#d9912a','#b7a045','#e8cc7a','#7d8b43','#c9751f'];n=0       # meadows laid out as honeycomb, running to the horizon
def far(u,v):z=1/(.18+v);return 500+(u*z*1.15),hz+58*(z-0)/5.6
for r in range(52,-2,-1):
    for q in range(-60,61):
        u=(q+(r%2)*.5)*26;v=r*.0575;pts=[]
        for k in range(6):a=math.pi/3*k+math.pi/6;pts.append(far(u+14.5*math.cos(a),max(-.10,v+.0372*math.sin(a))))
        if max(p[0] for p in pts)<-5 or min(p[0] for p in pts)>1005:continue
        n+=1;o.append('<path d="M'+'L'.join(f'{x:.1f} {y:.1f}' for x,y in pts)+f'z" fill="{tones[(q*7+r*5+(q*r)%3)%6]}" stroke="#3a2c12" stroke-width="{min(1.4,.5+.9/(1+r*.2)):.2f}"/>')
def pylon(x,base,s):
    c=f'<g transform="translate({x} {base}) scale({s})"><path d="M-17 0L-9 -150H9L17 0z" fill="{CREAM}" stroke="{INK}" stroke-width="3"/>'
    for i in range(6):
        for j in(0,1):
            if (i+j)%2==0:a=-150+i*25;l=lambda y:9+8*(y+150)/150;s0=-1 if j==0 else 1;c+=f'<path d="M0 {a}H{s0*l(a):.1f}L{s0*l(a+25):.1f} {a+25}H0z" fill="{INK}"/>'
    return c+f'<path d="M0 -150V-172" stroke="{INK}" stroke-width="3"/><path d="M1 -172L34 -164L1 -155z" fill="#c23b22" stroke="{INK}" stroke-width="2"/></g>'
o+=[pylon(402,196,.42),pylon(948,198,.30)]
# the racer, nose to the right; the propeller itself is drawn live by the plugin
body='M124 -34C96 -47 30 -46 -36 -30C-86 -18 -128 -8 -150 -3L-150 6C-120 16 -60 34 0 40C50 45 100 42 124 34z'
pl=[f'<g transform="translate(196 116) rotate(-9) scale(1.04)">',''.join(f'<path d="M{-172-a} {b}H{-172-a-c}" stroke="{CREAM}" stroke-width="3" stroke-linecap="round" opacity=".8"/>' for a,b,c in((0,-18,40),(14,0,54),(4,18,34)))]
pl.append(f'<path d="M-96 -20C-112 -52 -136 -66 -158 -66C-160 -40 -156 -16 -148 -2z" fill="url(#gold)" stroke="{INK}" stroke-width="4"/><path d="M-125 -58L-141 -65L-137 -9L-120 -14z" fill="{INK}"/>')
pl.append(f'<path d="M-62 -26C-52 -52 -20 -56 -2 -40L2 -34z" fill="#bfe0d6" stroke="{INK}" stroke-width="4"/><path d="M-36 -48L-32 -30M-16 -48L-14 -36" stroke="{INK}" stroke-width="2.500"/>')
pl.append(f'<clipPath id="f"><path d="{body}"/></clipPath><path d="{body}" fill="url(#gold)"/><g clip-path="url(#f)">'+''.join(f'<path d="M{x} -60C{x+16} -20 {x+16} 20 {x} 60H{x-e}C{x-e+16} 20 {x-e+16} -20 {x-e} -60z" fill="{INK}"/>' for x,e in((-108,14),(-74,16),(-36,18),(58,18)))+f'<path d="M-150 22C-60 26 60 30 130 16V60H-150z" fill="#8a3d10" opacity=".32"/><path d="M-150 -14C-60 -34 40 -38 130 -30" stroke="#fff3bf" stroke-width="5" fill="none" opacity=".75"/></g><path d="{body}" fill="none" stroke="{INK}" stroke-width="4.500"/>')
pl.append(f'<circle cx="12" cy="0" r="23" fill="{CREAM}" stroke="{INK}" stroke-width="4"/><g fill="{INK}">{text("7",deco,12,13,37)}</g>')
pl.append(f'<path d="M96 -43C112 -46 124 -44 130 -36V36C124 44 112 46 96 43C102 20 102 -20 96 -43z" fill="{INK}"/><path d="M103 -40C108 -20 108 20 103 40" stroke="{HONEY}" stroke-width="3" fill="none"/>')
pl.append(f'<path d="M76 41L70 66M44 44L62 68" stroke="{INK}" stroke-width="6"/><path d="M34 74C42 56 74 52 92 66C98 72 94 84 84 86H44C36 86 30 82 34 74z" fill="url(#gold)" stroke="{INK}" stroke-width="4"/><path d="M58 60L52 86H64L70 59z" fill="{INK}"/><path d="M54 88C58 95 74 95 78 88z" fill="{INK}"/>')
pl.append(f'<path d="M66 12C30 10 -40 34 -64 56C-68 62 -62 66 -52 65C0 62 62 44 84 26C88 18 80 13 66 12z" fill="url(#gold)" stroke="{INK}" stroke-width="4.500"/><path d="M-20 36L8 25L22 53L-6 60z M-50 49L-36 43L-22 63L-40 65z M36 17L52 13L66 36L50 44z" fill="{INK}"/>')
pl.append(''.join(f'<rect x="{x}" y="{-46+abs(x-110)*.05:.1f}" width="9" height="7" rx="3" fill="url(#steel)" stroke="{INK}" stroke-width="2"/>' for x in(101,113)))
pl.append(f'<path d="M130 -13C146 -11 154 -5 156 0C154 5 146 11 130 13z" fill="#c23b22" stroke="{INK}" stroke-width="4"/></g>');o+=pl
title=text('BUMBLEBEE',deco,684,140,98,2);the=text('The',script,470,58,46)
o.append(f'<g transform="translate(6 7)" fill="{INK}" stroke="{INK}" stroke-linejoin="round"><g stroke-width="60">{title}</g></g>')
o.append(f'<g fill="{INK}" stroke="{INK}" stroke-width="130" stroke-linejoin="round">{title}</g><g fill="{INK}" stroke="{INK}" stroke-width="150" stroke-linejoin="round">{the}</g><g fill="url(#gold)">{title}</g><g fill="{CREAM}">{the}</g>')
o.append(f'<rect x="470" y="152" width="430" height="23" rx="3" fill="{INK}"/><g fill="{CREAM}">{text("SMOOTH  \u2022  SWEET  \u2022  WITH A STING",plain,685,169,15.5,2.2)}</g></g>')
poster=svg(''.join(o),sky);ink=poster[...,:3].copy()
# flat inks, then paper tooth, a slight misprint and handling wear
shift=int(1.1*K/2.4);ink[...,0]=np.roll(ink[...,0],shift,1);tooth=noise(.9)*.10+noise(26)*.05
ink=ink*(1+tooth[...,None]);wear=(noise(1.3)>.50)&(noise(70)>.1);ink[wear]=ink[wear]*.5+np.array([.95,.89,.74],np.float32)*.5
m=(yy<P*K)[...,None];A=np.where(m,ink,A)
# mouldings, the black plates behind the switches, and rivets
def plate(x,y,w,h,r=7):return f'<rect x="{x}" y="{y+2.5}" width="{w}" height="{h}" rx="{r}" fill="#000" opacity=".35"/><rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="#1b1917"/><rect x="{x+2.5}" y="{y+2.5}" width="{w-5}" height="{h-5}" rx="{r-2}" fill="none" stroke="{HONEY}" stroke-width="1.300" opacity=".75"/>'
plates=[(44,246,218,62),(272,246,218,62),(500,246,128,62),(676,246,280,62),(44,476,298,122),(352,476,298,122),(660,476,296,122)]
riv=lambda x,y:f'<circle cx="{x}" cy="{y+1}" r="4.600" fill="#000" opacity=".4"/><circle cx="{x}" cy="{y}" r="4.200" fill="#8c8b84"/><circle cx="{x-1}" cy="{y-1.2}" r="2" fill="#f7f4ea"/>'
E_=f'<rect y="{P-1}" width="{W}" height="9" fill="{INK}"/><rect y="{P+1}" width="{W}" height="3" fill="{HONEY}"/>'+''.join(plate(*p) for p in plates)+''.join(riv(x,y) for x in(20,980) for y in(262,370,480,590,700))+f'<path d="M44 610H956" stroke="#17130f" stroke-width="2" opacity=".55"/><path d="M44 612H956" stroke="#fff" stroke-width="1" opacity=".5"/>'
E_+=''.join(f'<path d="M{x} 326V464" stroke="#17130f" stroke-width="1.600" opacity=".5"/>' for x in(448,760))
over(svg(E_,sky))
sh=gaussian_filter((yy<(P+8)*K).astype(np.float32),5*K);A*=(1-.35*sh*(yy>=(P+8)*K))[...,None]
v=((xx/w-.5)**2*.35+(np.clip((yy/h-.35),0,1))**2*.25);A*=(1-v)[...,None]
Image.fromarray((np.clip(A,0,1)*255).astype(np.uint8)).save(os.path.join(assets,'airrace.jpg'),quality=90)
