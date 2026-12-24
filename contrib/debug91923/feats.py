import sys,re,struct,pickle,collections; sys.path.insert(0,'.'); sys.path.insert(0,'/home/claude/scripts')
import capstone
from multiprocessing import Pool
D='/mnt/user-data/uploads/Downloads/'
R=re.compile(r'\[([^\]]*)\]'); H=re.compile(r'(?<![\w])(0x[0-9a-f]+|\d+)(?![\w])')
def f(args):
    path,parts=args; cs=capstone.Cs(3,8); im=IM[path]; out={}
    for a,b in parts:
        c=collections.Counter()
        for ad,sz,mn,op in cs.disasm_lite(im[a:b],a):
            if mn[0]=='j' or mn=='call' or 'rip' in op or mn in('int3','nop'): continue
            m=R.search(op); rest=op
            if m:
                q=m.group(1); rest=op.replace(m.group(0),'')
                if 'rsp' not in q and 'rbp' not in q:
                    k=re.search(r'([+-]) (0x[0-9a-f]+|\d+)$',q)
                    if k and int(k.group(2),0)>=8: c['d',k.group(1),int(k.group(2),0)]+=1
            if ', ' in rest or mn in('push','cmp'):
                if op.startswith('rsp'): continue
                k=re.search(r', (-?0x[0-9a-f]+|-?\d+)$',rest)
                if k and abs(int(k.group(1),0))>=3:
                    v=int(k.group(1),0)&0xffffffff; c['n',v]+=1
        if c: out[a]=dict(c)
    return out
import dbgfn, match311 as M
im2,fn,_=M.load(D+'d2r (1).exe'); IM={1:dbgfn.im,2:im2}
if __name__=='__main__':
    r={}
    for w,L in((2,sorted(fn.items())),(1,dbgfn.F)):
        ch=[(w,L[i:i+2000]) for i in range(0,len(L),2000)]; r[w]={}
        with Pool(2) as p:
            for o in p.imap_unordered(f,ch): r[w].update(o)
        print(w,len(r[w]),flush=True)
    pickle.dump(r,open('feats.pkl','wb'))
