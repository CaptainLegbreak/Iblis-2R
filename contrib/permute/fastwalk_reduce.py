#!/usr/bin/env python3
"""Take back what a walk didn't need: python3 contrib/permute/fastwalk_reduce.py VA good.cpp base.cpp out.cpp

Undoes every changed group of lines of good.cpp against base.cpp, one after the other, as long as the instruction score (fastwalk.py) stays the same,
and drops the walk's unused helper lines. About ten seconds.
"""
import sys,os,re,difflib
VA=sys.argv[1]; GOODF,BASEF,OUTF=[os.path.abspath(p) for p in sys.argv[2:5]]; FW=os.path.join(os.path.dirname(os.path.abspath(__file__)),'fastwalk.py')
sys.argv=['x',VA,GOODF,'5','1']
__file__=FW; exec(compile(open(FW).read().split("def chain(seed)")[0],FW,'exec'))
g=open(GOODF).read(); b=open(BASEF).read().split('\n')
import tempfile
D=tempfile.mkdtemp(prefix='red_'); cnt=[0]
def score(ts):
    cnt[0]+=1; r=dict((i,s) for s,i in evl(ts,D+'/%d'%cnt[0])); return [r.get(i,9999) for i in range(len(ts))]
base=score([g])[0]; cur=g.split('\n')
again=True
while again:
    again=False
    ops=[o for o in difflib.SequenceMatcher(None,cur,b,autojunk=False).get_opcodes() if o[0]!='equal']
    T=['\n'.join(cur[:i1]+b[j1:j2]+cur[i2:]) for t,i1,i2,j1,j2 in ops]
    # also line-wise removal of helper lines
    H=[i for i,l in enumerate(cur) if re.search(r'^(static __forceinline int VanishingLoop|extern "C" void _ReadWrite|#pragma intrinsic\(_ReadW|template<class T> .*_E\b)',l)]
    for i in H: T.append('\n'.join(cur[:i]+cur[i+1:]))
    if H: T.append('\n'.join(l for i,l in enumerate(cur) if i not in H))
    if not T: break
    s=score(T); ok=[k for k,x in enumerate(s) if x<=base]
    if ok:
        k=ok[-1]; cur=T[k].split('\n'); again=True
print('score',base,'left hunks',len([o for o in difflib.SequenceMatcher(None,cur,b,autojunk=False).get_opcodes() if o[0]!='equal']))
open(OUTF,'w').write('\n'.join(cur))
