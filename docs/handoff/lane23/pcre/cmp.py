# cmp.py OUTDIR : every function in the objects against the image's PCRE range; masked-instruction similarity
import sys,os,re,json,pickle,difflib,glob
sys.path[:0]=['/home/claude/iblis-2r/tools','/home/claude/l15']; os.environ.pop('TMPDIR',None)
from common import *
import capstone, idx
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def norm(i):
    s=i.op_str
    if i.mnemonic[0]=='j' and s.startswith('0x'): s='T'
    elif i.mnemonic=='call' and s.startswith('0x'): s='F'
    s=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s)
    s=re.sub(r'(\[r\w+ \+ r\w+(?:\*\d)?)(?: [+-] 0x[0-9a-f]+)?\]',lambda m: m[0] if not re.search(r'0x1[0-9a-f]{6}\]',m[0]) else m[1]+']',s)
    return i.mnemonic+' '+s
LO,HI=0x1412C5000,0x14130B000
fs=[(int(e[0],16),e[1]) for e in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions'] if LO<=int(e[0],16)<HI]
IM={v:(n,[norm(i) for i in md.disasm(idx.rd(v,n),v)]) for v,n in fs}
import collections
IC={v:collections.Counter(b) for v,(n,b) in IM.items()}
def run(d):
    R=[]
    for o in sorted(glob.glob(d+'/*.obj')):
        obj=Obj(o)
        for s in obj.functions():
            if s['name'].startswith('$'): continue
            sec,a,b=obj.extent(s); data=sec['data'][a:] if len([x for x in obj.functions() if x['sec']==s['sec'] and not x['name'].startswith('$')])==1 else sec['data'][a:b]
            if len(data)<60: continue
            ins=[]
            for i in md.disasm(data,0):
                ins.append(norm(i))
            while ins and ins[-1] in('int3 ','nop '): ins.pop()
            c=collections.Counter(ins); best=[]
            for v,(n,B) in IM.items():
                if not .5<n/len(data)<2: continue
                k=sum((c&IC[v]).values())*2/(len(ins)+len(B)); best.append((k,v))
            best.sort(reverse=True)
            top=(0,0)
            for k,v in best[:2]:
                r=difflib.SequenceMatcher(None,ins,IM[v][1],autojunk=False).ratio() if len(ins)<6000 else k; top=max(top,(r,v))
            R.append((os.path.basename(o)[:-4],s['name'],len(data),top[0],top[1],IM[top[1]][0] if top[1] else 0))
    return R
if __name__=='__main__':
    R=run(sys.argv[1]); pickle.dump(R,open(sys.argv[1]+'/cmp.pkl','wb'))
    for r in R: print('%-16s %-38s %6d %.3f %X %d'%r)
    print('exact-ish',sum(r[3]>.9999 for r in R),'avg',sum(r[3] for r in R)/len(R))
