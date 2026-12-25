#!/usr/bin/env python3
"""attempted sources whose code is the image's but for registers: same operations in the same order. -> /tmp/regonly.jsonl"""
import sys,re,os,json
ROOT_=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path[:0]=[os.path.join(ROOT_,'tools')]; os.chdir(ROOT_)
from common import *
import capstone,multiprocessing as mp,shutil
md=capstone.Cs(3,capstone.CS_MODE_64)
R64='rax rbx rcx rdx rsi rdi rbp'.split()
def shape(o):
    o=re.sub(r'rip( [+-] 0x\w+)?','rip',o)
    o=re.sub(r'\b(r1[0-5]|r[89])[dwb]?\b','R',o); o=re.sub(r'\b[re]?(ax|bx|cx|dx|si|di|bp)\b','R',o); o=re.sub(r'\b([abcd]l|sil|dil|bpl)\b','R',o)
    o=re.sub(r'xmm\d+','X',o); o=re.sub(r'\[rsp [^\]]*\]','[S]',o)
    return o
def dis(b):
    out=[]
    for i in md.disasm(b,0):
        if i.mnemonic in('nop','int3'): continue
        jc=i.mnemonic[0]=='j' or i.mnemonic=='call'
        o='' if jc else re.sub(r'rip( [+-] 0x\w+)?','rip',i.op_str)
        out.append((i.mnemonic,o))
    return [l for k,l in enumerate(out) if not(l==('lea','rdx, [rip]') and any(z==('xor','r9d, r9d') for z in out[k+1:k+3]) and out[k-1][0]=='call')]
D='/tmp/ro'
def work(a):
    k,vs=a; d=D+'/%d'%k; os.makedirs(d); fs={}
    for v,b in vs:
        f=d+'/%s.cpp'%v; shutil.copy('queue/attempted/%s/best.cpp'%v,f); fs[f]=(v,b)
    out=[]
    for f,ob in compile_units(list(fs)).items():
        v,b=fs[f]
        if not ob: continue
        try:
            O=Obj(ob); defs,_=markers(f)
            t=[q for q,w in defs.items() if va_key(w)==va_key('0x'+v)][0]
            s=[x for x in O.functions() if undecorate_base(x['name']).split('::')[-1]==t.split('::')[-1]][0]
            sec,x,y=O.extent(s); A=dis(sec['data'][x:y]); B=dis(b)
            ma=[m for m,_ in A]; mb=[m for m,_ in B]
            if abs(len(ma)-len(mb))>3: continue
            if ma==mb: miss=0
            else:
                import difflib
                miss=sum(max(i2-i1,j2-j1) for t_,i1,i2,j1,j2 in difflib.SequenceMatcher(None,ma,mb,autojunk=False).get_opcodes() if t_!='equal')
                if miss>6: continue
            dreg=sum(1 for p,q in zip(A,B) if p!=q); dsh=sum(1 for p,q in zip(A,B) if (p[0],shape(p[1]))!=(q[0],shape(q[1])))
            out.append(dict(va=v,size=len(b),miss=miss,diff=dreg,shape=dsh,n=len(B)))
        except Exception as e: pass
    return out
if __name__=='__main__':
    shutil.rmtree(D,ignore_errors=True); os.makedirs(D); im=Image(settings()['image']); C=[]
    for k,f in functions().items():
        v='%09X'%int(k,16)
        if f['size']<40 or f['size']>5000 or not os.path.exists('queue/attempted/%s/best.cpp'%v) or f.get('lib')=='middleware' or 'middleware' in json.dumps(f): continue
        if os.path.exists('queue/matched/%s'%v) or os.path.exists('queue/submitted/%s'%v): continue
        C.append((v,im.read(int(k,16)-BASE,f['size'])))
    print(len(C),'candidates',flush=True)
    ch=[(i//15,C[i:i+15]) for i in range(0,len(C),15)]
    with mp.Pool(4) as p, open('/tmp/regonly.jsonl','w') as g:
        for x in p.imap_unordered(work,ch):
            for r in x: g.write(json.dumps(r)+'\n')
            g.flush()
