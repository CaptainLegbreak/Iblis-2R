# dd.py VA [all] : aligned diff of our last compile (work/<VA>/candidate.obj) vs image; names normalised away
import sys,os,re,struct,difflib
sys.path.insert(0,'tools'); sys.argv[0]='x'
from common import Obj, settings, markers, va_key, undecorate_base
import pgo, capstone, json
v=sys.argv[1].upper().replace('0X','').lstrip('0'); va=int(v,16); full=len(sys.argv)>2
p=os.environ.get('DDP') or f'work/{v}/candidate'
o=Obj(p+'.obj'); defs,_=markers(p+'.cpp')
t=[k for k,x in defs.items() if va_key(x)==va_key('0x'+v.zfill(16))][0]
fs=[s for s in o.functions() if undecorate_base(s['name'])==t] or [s for s in o.functions() if undecorate_base(s['name']).split('::')[-1]==t.split('::')[-1]]
f=fs[0]
try:
    if pgo.interesting(o,f): o,_n=pgo.normalise(o,f); f=o.symbols[f['idx']]
except Exception as e: print('pgo',e)
sec,a,b=o.extent(f)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
rel={}
for r in sec.get('relocs',[]):
    try: off,idx=r[0],r[1]
    except Exception: off,idx=r['va'],r['sym']
    try: rel[off]=o.symbols[idx]['name']
    except Exception: rel[off]=str(idx)
def norm(i,ours):
    s=i.mnemonic+' '+i.op_str
    s=re.sub(r'\[rip [+-] (?:0x)?[0-9a-f]+\]|\[rip\]','[G]',s)
    if i.mnemonic.startswith('j') or i.mnemonic=='call':
        if re.match(r'^0x|^\d',i.op_str): s=i.mnemonic+(' T' if i.mnemonic!='call' else ' F')
    return s
O=[(i,norm(i,1)) for i in md.disasm(sec['data'][a:b],0)]
img=settings()['image']; d=open(img,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; op=struct.unpack_from('<H',d,pe+20)[0]; rva=va-0x140000000
for k in range(ns):
    so=pe+24+op+40*k; vs,vad,rs,rp=struct.unpack_from('<IIII',d,so+8)
    if vad<=rva<vad+vs: fo=rp+rva-vad
F=json.load(open('build/functions.json')); 
size=next((x[1] for x in F['functions'] if x[0].upper().endswith(v)),None) or (b-a)
T=[(i,norm(i,0)) for i in md.disasm(d[fo:fo+size],va)]
def so(i):
    for k in range(i.size):
        if a+i.address+k in rel: return ' ;'+rel[a+i.address+k][:60]
    return ''
sm=difflib.SequenceMatcher(None,[x[1] for x in O],[x[1] for x in T],autojunk=False)
print('ours',b-a,'orig',size,'ratio %.4f'%sm.ratio(),'(left ours | right original)')
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag=='equal':
        if full:
            for k in range(i2-i1): print('   %3x %-50s | %3x %s'%(O[i1+k][0].address,O[i1+k][0].mnemonic+' '+O[i1+k][0].op_str+so(O[i1+k][0]),T[j1+k][0].address-va,T[j1+k][0].mnemonic+' '+T[j1+k][0].op_str))
        continue
    print('--')
    for k in range(max(i2-i1,j2-j1)):
        l='' ; r=''
        if i1+k<i2: q=O[i1+k][0]; l='%3x %s %s%s'%(q.address,q.mnemonic,q.op_str,so(q))
        if j1+k<j2: q=T[j1+k][0]; r='%3x %s %s'%(q.address-va,q.mnemonic,q.op_str)
        print(' * %-66s | %s'%(l,r))
