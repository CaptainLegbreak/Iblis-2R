# rsites.py [VA...]: for every __restrict proof comment, compare the call sites it names with those in the image; list pointers taken.
import sys,re,os
sys.argv=[sys.argv[0]]+sys.argv[1:]
args=sys.argv[1:]
exec(open('/home/claude/scripts/argcheck.py').read().split("class Fn")[0].replace("sys.argv","[]"))
def own(a):
    i=bisect.bisect_right(VS,a)-1; return VS[i] if a<VS[i]+FS[VS[i]] else None
R='/tmp/boardrepo/queue/submitted/'
for v in args:
    t=open(R+v+'/candidate.cpp').read().split('\n')
    # comment blocks right before a line with __restrict
    for n,l in enumerate(t):
        if '__restrict' not in l or l.strip().startswith('//'): continue
        k=n-1; blk=[]
        while k>=0 and (t[k].strip().startswith('//')): blk.append(t[k]); k-=1
        txt=' '.join(x.strip()[2:] for x in reversed(blk)); m=re.search(r'0x0{4,}([0-9A-F]{9})',txt); f=int(m.group(1),16) if m else int(v,16)
        named=set(int(x,16) for x in re.findall(r'0x(14[0-9A-F]{7})\b',txt)); C=CALLS.get(f,[])
        S={c[1] for c in C}; 
        print(v,'fn %X'%f,'calls',['%X in %X%s'%(c[1],c[0],'' if c[2]==0xE8 else ' JMP') for c in C],'PTR',PTRS.get(f),'| unnamed',['%X'%x for x in S-named],'| named not sites',['%X'%x for x in named-S-{c[0] for c in C}])
