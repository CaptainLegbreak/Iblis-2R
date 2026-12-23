# newfn.py : independent check of functions added in COMMIT (/tmp/new189.json): own recursive walk from each start, jump tables included
import sys,json,re,bisect,struct
sys.path.insert(0,'/tmp/boardrepo/tools')
from common import *
import capstone
from capstone import x86
img=Image(settings()['image']); B=0x140000000
fj=json.load(open('/tmp/boardrepo/build/functions.json')); old={int(r[0],16):r for r in fj['functions']}; new={int(r[0],16):r for r in json.load(open('/tmp/new189.json'))}
drop={0x1400712F1,0x1400ED7B7}; F={k:v for k,v in old.items() if k not in drop}; F.update(new); ks=sorted(F)
frag=sorted((int(f[0],16),f[1]) for f in fj['fragments'])
md=capstone.Cs(3,8); md.detail=True
T0,T1=0x140001000,0x1415A6000
def rd(v,n): return img.read(v-B,n)
def walk(s,lim):
    """instructions reachable from s; returns {addr:size}, exits, calls, problems"""
    seen={}; todo=[s]; ex=[]; calls=[]; bad=[]; hist={}
    while todo:
        a=todo.pop(); prev=[]
        while a not in seen:
            i=next(md.disasm(rd(a,16),a),None)
            if i is None: bad.append('undecodable %x'%a); break
            seen[a]=i.size; prev.append(i)
            m=i.mnemonic
            if m in('ret','int3','ud2'): ex.append((a,m)); break
            if m=='call' and i.operands[0].type==x86.X86_OP_IMM: calls.append(i.operands[0].imm)
            if m=='jmp':
                o=i.operands[0]
                if o.type==x86.X86_OP_IMM:
                    if s<=o.imm<lim and not(o.imm in F and o.imm!=s): todo.append(o.imm)
                    else: ex.append((a,'tail %x'%o.imm)); 
                    break
                # jump table: mov r32,[base+idx*4+disp]; bound from cmp/ja before
                tab=None;n=None;two=None
                for p in reversed(prev[-14:]):
                    mm=re.search(r'\[r\w+ \+ r\w+\*4 \+ (0x[0-9a-f]+)\]',p.op_str)
                    if mm and tab is None: tab=B+int(mm.group(1),16)
                    mm=re.match(r'movzx \w+, byte ptr \[r\w+ \+ r\w+ \+ (0x[0-9a-f]+)\]',p.mnemonic+' '+p.op_str)
                    if mm and two is None: two=B+int(mm.group(1),16)
                    if p.mnemonic=='cmp' and p.operands[1].type==x86.X86_OP_IMM and n is None: n=p.operands[1].imm+1
                if tab is None and m=='jmp' and o.type in(x86.X86_OP_MEM,x86.X86_OP_REG): ex.append((a,'indirect '+i.op_str)); break
                if n is None or n>2000: bad.append('table size? %x'%a); break
                k=n
                if two: k=max(rd(two,n))+1; tables.append((two,n))
                tables.append((tab,4*k))
                for q in struct.unpack('<%di'%k,rd(tab,4*k)): todo.append(B+q)
                break
            if m[0]=='j' and i.operands[0].type==x86.X86_OP_IMM:
                t=i.operands[0].imm
                if s<=t<lim: todo.append(t)
                elif t in F: ex.append((a,'cond tail %x'%t))
                else: bad.append('branch out %x->%x'%(a,t))
            a+=i.size
    return seen,ex,calls,bad
out={}
for v in sorted(new):
    L=new[v][1]; tables=[]; p=ks[bisect.bisect_left(ks,v)-1]; nx=ks[bisect.bisect_left(ks,v)+1]; pr=[]
    if p+F[p][1]>v: pr.append('overlaps previous %x+%x'%(p,F[p][1]))
    if v+L>nx: pr.append('overlaps next %x'%nx)
    for a,n in frag:
        if a<v+L and v<a+n: pr.append('overlaps fragment %x'%a)
    if v%16: pr.append('start not aligned (%d)'%(v%16))
    # gap before / after is padding only
    e=v+L; tail=rd(e,nx-e)
    gap=rd(p+F[p][1],v-p-F[p][1])
    seen,ex,calls,bad=walk(v,nx)
    end=max(a+n for a,n in seen.items())
    # tables inside the extent count
    te=max([a+n for a,n in tables if v<=a<nx] or [0])
    if end!=e: pr.append('my end %x, theirs %x, tables to %x'%(end,e,te))
    cov=set()
    for a,n in seen.items(): cov|=set(range(a,a+n))
    # every byte covered or filler
    hole=[a for a in range(v,min(e,end)) if a not in cov and not any(t<=a<t+n for t,n in tables)]
    if hole:
        h=bytes(rd(a,1)[0] for a in hole)
        pr.append('%d uncovered bytes: %s'%(len(hole),h[:12].hex()))
    def nonpad(b,at):
        r=[]
        for i in md.disasm(b,at):
            if i.mnemonic not in('int3','nop') : r.append('%x %s %s'%(i.address,i.mnemonic,i.op_str))
        return r[:2]
    rest=tail
    if te>e: rest=rd(te,nx-te) if nx>te else b''
    np=nonpad(rest,e)
    if np: pr.append('after the end: %s (%d bytes to next)'%(np,len(rest)))
    np=nonpad(gap,p+F[p][1])
    if np: pr.append('before: %s (%d bytes)'%(np,len(gap)))
    pr+=bad
    out[v]=dict(pr=pr,ex=ex,calls=calls,L=L,state=[F[p][2],F[nx][2]])
json.dump({hex(k):x for k,x in out.items()},open('/tmp/new189_out.json','w'))
from collections import Counter
print(Counter(re.sub(r'[0-9a-f]{6,}|\d+','#',q)[:40] for x in out.values() for q in x['pr']))
for v,x in out.items():
    if x['pr']: print('%x'%v,x['L'],x['pr'])
print('clean',sum(not x['pr'] for x in out.values()))
print(Counter(tuple(x['state']) for x in out.values()))
