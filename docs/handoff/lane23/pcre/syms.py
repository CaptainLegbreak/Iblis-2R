# syms.py: votes for the image address of every symbol the library's objects refer to
import sys,pickle,re,difflib,collections,struct
sys.path.insert(0,'/root/pcre'); import cmp as C, idx
from common import *
M=pickle.load(open('/root/pcre/map.pkl','rb')); V=collections.defaultdict(collections.Counter)
D=sys.argv[1] if len(sys.argv)>1 else '/root/pcre/out/8.41a'
objs={}
def ins(data,base): return list(C.md.disasm(data,base))
for n,(va,f) in M.items():
    if n=='?' or f not in('x',) and False: continue
    if f not in objs: objs[f]=Obj('%s/%s.obj'%(D,f))
    o=objs[f]; s=[x for x in o.functions() if x['name']==n]
    if not s: continue
    s=s[0]; sec=o.sections[s['sec']-1]; d=sec['data'][s['value']:]; rel={a-s['value']:(o.symbols[y],t) for a,y,t in sec['relocs']}
    size=C.IM[va][0]; A=ins(d,0); B=ins(idx.rd(va,size),va)
    na=[C.norm(i) for i in A]; nb=[C.norm(i) for i in B]
    if len(na)>9000: 
        pass
    sm=difflib.SequenceMatcher(None,na,nb,autojunk=False)
    q=sm.ratio(); w=5 if q>.999 else 1
    for t,a,b,c,e in sm.get_opcodes():
        if t!='equal': continue
        if b-a<3 and q<.999: continue
        for k in range(b-a):
            i,j=A[a+k],B[c+k]
            for off in range(i.address,i.address+i.size):
                if off in rel:
                    y,rt=rel[off]
                    if rt in('REL32','IMAGE_REL_AMD64_REL32') or 'REL32' in rt:
                        m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',j.op_str)
                        if m: tgt=j.address+j.size+(1 if m[1]=='+' else -1)*int(m[2],16)
                        elif j.op_str.startswith('0x'): tgt=int(j.op_str,16)
                        else: continue
                        add=struct.unpack('<i',d[off:off+4])[0]; V[y['name']][tgt-add]+=w
                    elif 'ADDR32NB' in rt:
                        m=re.search(r'\+ (0x1[0-9a-f]{6})\]',j.op_str)
                        if m:
                            add=struct.unpack('<i',d[off:off+4])[0]; V[y['name']][0x140000000+int(m[1],16)-add]+=w
S={}
for n,c in V.items():
    (a,k),*r=c.most_common(3)
    S[n]=a
    if r and r[0][1]*3>k: print('?',n,[('%X'%x,y) for x,y in c.most_common(3)])
for n,(va,f) in M.items(): S[n]=va
pickle.dump(S,open('/root/pcre/syms.pkl','wb')); print(len(S))
for n,a in sorted(S.items(),key=lambda x:x[1]):
    if n not in M and not n.startswith(('$','__real','__xmm','??_C')): print('%X'%a,n,sum(V[n].values()))
