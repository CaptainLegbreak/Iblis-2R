import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,re,json,collections,os
0
from nport import dis,F
from grep_code import state
cg=json.load(open(_R+'/build/callgraph.json'))['callees']
def lst():
    o=[]
    for k,c in cg.items():
        v=int(k,16)
        if v not in F or not 300<=F[v]<=6000: continue
        if '0x000000014005F130' in c and '0x0000000140A6BF50' in c and state(v)=='-': o.append(v)
    return o
def body(v):
    """the instructions from the join after the check to the cookie check"""
    I=dis(v,F[v]); return I
if __name__=='__main__':
    L=lst(); print(len(L),sum(F[v] for v in L))
    c=collections.Counter()
    for v in L:
        I=dis(v,F[v]); s=[i.mnemonic+' '+i.op_str for i in I[:40]]
        chk=any('CHECK failed' in '' for _ in s); im=[i for i in I[:45] if i.mnemonic=='mov' and re.match(r'dword ptr \[rsp \+ 0x[0-9a-f]+\], 0x[0-9a-f]+$|dword ptr \[rbp [+-] 0x[0-9a-f]+\], 0x[0-9a-f]+$',i.op_str)]
        ne=I[[i.mnemonic for i in I].index('cmp')] if any(i.mnemonic=='cmp' for i in I) else None
        k=(ne.op_str if ne else '')
        c[k if re.fullmatch(r'r\w+, r\w+',k) else 'other']+=1
    print(c); print(['%X:%d'%(v,F[v]) for v in sorted(L,key=lambda v:F[v])][:200])
