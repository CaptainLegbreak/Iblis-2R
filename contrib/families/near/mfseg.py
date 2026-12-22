import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,re,json,collections
0
from mf import lst,dis,F
from img import rd
def parse(v):
    I=dis(v,F[v]); A={i.address:n for n,i in enumerate(I)}
    # the check: cmp rdx,rcx (or saved copies); jne body
    k=next((n for n,i in enumerate(I[:40]) if i.mnemonic=='cmp' and re.fullmatch(r'r\w+, r\w+',i.op_str)),None)
    if k is None or I[k+1].mnemonic!='jne': return None
    j=int(I[k+1].op_str,16)
    if j not in A: return None
    regs={}
    for i in I[:A[j]]:
        m=re.fullmatch(r'(r\w+), (rcx|rdx)',i.op_str)
        if i.mnemonic=='mov' and m and m[2] not in regs.values() and i.address<I[k].address+60: regs[m[1]]=m[2]
    t=[r for r,s in regs.items() if s=='rcx'][:1]; f=[r for r,s in regs.items() if s=='rdx'][:1]
    if not t or not f: return None
    line=[int(m[1],16) for i in I[k:A[j]] if i.mnemonic=='mov' and (m:=re.fullmatch(r'dword ptr \[r[sb]p [+-] 0x[0-9a-f]+\], (0x[0-9a-f]+)',i.op_str))]
    return I,A,A[j],t[0],f[0],line
def norm(i,t,f):
    s=i.op_str
    if i.mnemonic[0]=='j': return i.mnemonic
    if i.mnemonic=='call': return 'call '+(s if s.startswith('0x') else 'IND')
    s=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]','[G]',s)
    s=re.sub(r'\[%s'%t,'[THIS',s); s=re.sub(r'\[%s'%f,'[FROM',s)
    s=re.sub(r'\[(THIS|FROM) \+ (0x[0-9a-f]+|\d)\]',r'[\1.F]',s)
    s=re.sub(r'\b%s\b'%t,'THIS',s); s=re.sub(r'\b%s\b'%f,'FROM',s)
    s=re.sub(r'0x[0-9a-f]+','N',s)
    return i.mnemonic+' '+s.replace('qword ptr ','q').replace('dword ptr ','d').replace('byte ptr ','b')
if __name__=='__main__':
    c=collections.Counter(); ex={}; n=0; tot=0
    L=lst()
    for v in L:
        p=parse(v)
        if not p: continue
        n+=1; tot+=F[v]; I,A,j,t,f,ln=p
        seg=[];
        # split at conditional jumps' targets that follow a "test"
        cuts=set()
        for q in range(j,len(I)):
            i=I[q]
            if i.mnemonic in('je','jns','jae') and i.op_str.startswith('0x') and int(i.op_str,16) in A and A[int(i.op_str,16)]>q:
                pr=I[q-1]
                if pr.mnemonic in('test','bt') and re.match(r'(al|ah|eax|cl|ecx|dl|edx|r\w+[bd]|byte|dword)',pr.op_str) and not re.fullmatch(r'(r\w+), \1',pr.op_str): cuts|={q+1,A[int(i.op_str,16)]}
        cur=[]
        for q in range(j,len(I)):
            if q in cuts and cur: seg.append(cur);cur=[]
            cur.append(norm(I[q],t,f))
        seg.append(cur)
        for s in seg:
            k=' ; '.join(s); c[k]+=1; ex.setdefault(k,'%X'%v)
    print('parsed',n,'of',len(L),'bytes',tot,'shapes',len(c),'segments',sum(c.values()))
    for k,x in c.most_common(int(sys.argv[1]) if len(sys.argv)>1 else 28): print('\n%d x %s: %s'%(x,ex[k],k[:900]))
    print('\n######## other')
    d=collections.Counter(); e2={}
    for k,x in c.items():
        if '140069e00' in k and 'or d[THIS' in k: d['string']+=x; continue
        if re.search(r'^(mov(zx)? \w+|movsx? \w+|movss \w+|movsd \w+)[^;]*FROM\.F\] ; or d\[THIS\.F\], \w+ ; mov\w* \w\[THIS\.F\], \w+( ; mov ecx, d\[FROM\.F\])?$',k): d['scalar']+=x; continue
        k2=re.sub(r'0x14[0-9a-f]{7}','FN',k); k2=re.sub(r'\br(bx|di|si|bp|1[2-5]|ax|cx|dx|8|9)\b','R',k2); d[k2]+=x; e2.setdefault(k2,ex[k])
    for k,x in d.most_common(70): 
        if re.match(r'^((mov|shr|test|and|bt)[^;]*; ?)*(test|bt)[^;]*; j\w+$',k): continue
        print('\n%d x %s: %s'%(x,e2.get(k,''),k[:700]))
