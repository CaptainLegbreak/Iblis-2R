"""ofix.py : hfix/ sources with the members Release moved: ItemData from 0x1C on is 8 lower, the game record from 0x1D8 on, the room pointer 0xB0, and single helpers from ofv.json"""
import sys,json,re,os,collections
import run,gen,offs
run.init(); D=gen.DBG+'/queue/matched'; V=json.load(open('ofv.json')); done={}
C=collections.Counter
def off(t): return [int(x,16) for x in re.findall(r';[ \t]*//[ \t]*\+?0x([0-9A-Fa-f]+)\b',t.split('\n// 0x')[0])]
def cut(t,names):
    """shift only inside the named structs"""
    n=0
    def r(m):
        nonlocal n
        if not re.search(names,m[1]): return m[0]
        if GAME and not re.search(r'0x0*21E0\b',m[0],re.I): return m[0]
        ch=C({(o,rule(o,m[1])):1 for o in off(m[0]+'\n') if rule(o,m[1])!=o}); s,k=offs.shift(m[0],ch,C({(o,o):1 for o in off(m[0]) if rule(o,m[1])==o})); n+=k; return recom(s,ch)
    return re.sub(r'struct (\w+)\s*\{[^{}]*\};',r,t),n
def recom(s,ch):
    if not ch: return s
    d=dict(ch); lo=min(u for u,_ in d); dl={v-u for u,v in d}
    if len(dl)!=1: return s
    dl=dl.pop()
    return re.sub(r'(;[ \t]*//[ \t]*\+?0x)([0-9A-Fa-f]+)\b',lambda m:m[1]+(f'%0{len(m[2])}X'%(int(m[2],16)+(dl if int(m[2],16)>=lo else 0))),s)
def rule(o,s):
    if s=='ItemData': return o-8 if o>=0x1c else o
    if 0x1d8<=o<0x5000 and GAME: return o-8
    return o
for d in os.listdir(D):
    p=f'{D}/{d}/candidate.cpp'
    if not os.path.exists(p): continue
    v=d[-9:].upper().zfill(9)
    t=gen.raw(v)
    if not t: continue
    i='struct ItemData' in t and re.search(r'struct ItemData\s*\{',t); GAME=bool(re.search(r'0x0*21E0\b',t,re.I))
    if not(i or GAME): continue
    x,n=cut(t,r'^ItemData$' if not GAME else r'.')
    if n: done[v]=(n,'item' if i else 'game'); open(f'hfix/{v}.cpp','w').write(x)
for h,(a,b) in V.items():
    if h in done or os.path.exists(f'hfix/{h}.cpp'): continue
    ch=C()
    for k,c in a.items():
        u,w=map(int,k.split('>'))
        if c>=2 and c>.7*(c+b.get(str(u),0)) and abs(u-w)<=16: ch[u,w]=c
    if not ch: continue
    t=gen.raw(h); i=t.find('\n// 0x'); x,n=offs.shift(t,ch,C({(int(u),int(u)):1 for u in b}))
    x=recom(x.split('\n// 0x')[0],ch)+x[x.find('\n// 0x'):] if '\n// 0x' in x else x
    if n: done[h]=(n,'vote'); open(f'hfix/{h}.cpp','w').write(x)
print(len(done),done)
