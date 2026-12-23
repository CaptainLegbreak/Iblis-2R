# generic batch: score many sources of one VA (no pgo) : positional instruction diff
import sys,os,shutil,re; sys.path.insert(0,'/root'); sys.path.insert(0,'/home/claude/iblis-2r/tools')
os.environ.pop('TMPDIR',None); os.chdir('/home/claude/iblis-2r')
from sd import *
import sd,difflib
from common import compile_units,Obj
nz=lambda t: re.sub(r'rip( [+-] 0x[0-9a-f]+)?\]','rip]',re.sub(r'^(call) 0x[0-9a-f]+',r'\1 C',t))
def code(p,v,pick=None):
    o=Obj(p); fs=[s for s in o.functions() if v in s['name'].split('@@')[0] and s['name'].startswith('?') and not s['name'].startswith(('??0','??1','??_'))]
    if pick: fs=[s for s in o.functions() if pick(s['name'])]
    f=fs[-1]; sec=o.sections[f['sec']-1]; b=sec['data'][f['value']:]
    e=[s['value'] for s in o.functions() if s['sec']==f['sec'] and s['value']>f['value']]
    if e: b=sec['data'][f['value']:min(e)]
    out=[]
    for i in md.disasm(b,0):
        op=i.op_str
        if i.mnemonic[0]=='j' and op.startswith('0x'): op='+%x'%int(op,16)
        out.append((i.address,i.mnemonic+' '+op))
    return out,len(b)
def score(p,v,pick=None):
    A,l=code(p,v,pick); B=dis('0x'+v); a=[nz(t) for _,t in A]; b=[nz(t) for _,t in B]
    sm=difflib.SequenceMatcher(None,a,b,autojunk=False); m=sum(x.size for x in sm.get_matching_blocks())
    return max(len(a),len(b))-m,l
def batch(v,vs,tag='t',pick=None,top=40):
    d='/root/x/'+tag; shutil.rmtree(d,ignore_errors=True); os.makedirs(d); ps=[]
    for i,(n,s) in enumerate(vs):
        p='%s/v%d.cpp'%(d,i); open(p,'w').write(s); ps.append(p)
    compile_units(ps); R=[]
    for i,((n,s),p) in enumerate(zip(vs,ps)):
        try: q,l=score(p.replace('.cpp','.obj'),v,pick)
        except Exception as e: q,l=9999,repr(e)[:90]
        R.append((q,l,n,i))
    R.sort(key=lambda r:r[0])
    for r in R[:top]: print(*r)
    return R
