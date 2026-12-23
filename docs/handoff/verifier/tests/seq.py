import sys,os,re,json; R='/tmp/oc'; sys.path.insert(0,R+'/tools'); os.chdir(R)
from common import *
import ltcg,match,capstone
from capstone import x86
img=Image(settings()['image']); S=ltcg.strip; CAP=[]
def strip(obj,fsym,marker_for,drops,hoisted=False):
    r=S(obj,fsym,marker_for,drops,hoisted); CAP.append((obj,fsym,r)); return r
ltcg.strip=strip
def seq(data,a,e,rel=()):
    md=ltcg._md(); I=[i for i in md.disasm(bytes(data[a:e]),a)]; K=[i for i in I if not ltcg._is_nop(i) and i.mnemonic!='int3']
    ad=[i.address for i in K]; import bisect; out=[]
    for i in K:
        o=i.op_str; m=i.mnemonic
        r=any(x in rel for x in range(i.address,i.address+i.size))
        if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type==x86.X86_OP_IMM:
            t=i.operands[0].imm; o='->%d'%bisect.bisect_left(ad,t) if a<=t<e and not r else 'out'
        elif i.group(capstone.CS_GRP_CALL) and i.operands and i.operands[0].type==x86.X86_OP_IMM: o='callee'
        o=re.sub(r'\[rip [+-] \w+\]','[rip]',o)
        out.append((m,o,i.address-a,i.size))
    return out
def one(v,src):
    CAP.clear(); r=match.run_build('0x'+v,src,img,False,'unit'); st=r['status']
    for obj,f,(o2,recs) in CAP[::-1]:
        if o2 is None or ltcg.va_key(int(v,16)) is None: continue
        sec=[s for s in obj.sections][f['sec']-1] if not isinstance(f['sec'],dict) else f['sec']
        return st,obj,f,o2,recs
    return st,None,None,None,None
if __name__=='__main__':
    for a in sys.argv[1:]:
        v,src=a.split('=') if '=' in a else (a,'queue/matched/%s/candidate.cpp'%a)
        st,obj,f,o2,recs=one(v,src); print(v,st,recs and [(x['at'],x['removed'],x['argument']) for x in recs])
        if not obj: continue
        def body(o):
            s=f; sec=o.sections[f['sec']-1]
            return s,sec
        s1,c1=body(obj); s2,c2=body(o2)
        rel1={x[0]+k for x in c1['relocs'] for k in range(4)}; rel2={x[0]+k for x in c2['relocs'] for k in range(4)}
        A=seq(c1['data'],s1['value'],len(c1['data']),rel1); B=seq(c2['data'],s2['value'],len(c2['data']),rel2)
        import difflib
        ka=[(m,'j' if o.startswith('->') else o) for m,o,_,_ in A]; kb=[(m,'j' if o.startswith('->') else o) for m,o,_,_ in B]
        sm=difflib.SequenceMatcher(None,ka,kb,autojunk=False); mp={}
        for t,i1,i2,j1,j2 in sm.get_opcodes():
            if t=='equal':
                for k in range(i2-i1): mp[i1+k]=j1+k
            else: print('  ',t,A[i1:i2],'=>',B[j1:j2])
        bad=0
        for i,j in mp.items():
            if A[i][1].startswith('->'):
                x=int(A[i][1][2:]); y=int(B[j][1][2:])
                while x not in mp and x<len(A): x+=1
                if mp.get(x,len(B))!=y: bad+=1; print('   branch',A[i],B[j])
        ln=[(hex(B[j][2]),B[j][0],A[i][3],B[j][3]) for i,j in mp.items() if A[i][3]!=B[j][3]]
        print('   instrs',len(A),len(B),'branches to another place',bad,'; size changed',ln)
