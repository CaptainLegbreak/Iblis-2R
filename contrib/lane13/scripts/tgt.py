import sys; ARGS=sys.argv; sys.argv=['x']; sys.path.insert(0,'/root/s')
from qv import *
L=ARGS[1:]
H='template<class P>inline auto PathTargetUnit(P*p)->decltype(p->target){return p?p->target:nullptr;}\ntemplate<class P>inline auto PathTargetUnit2(P*p)->decltype(p->target){if(p)return p->target;return nullptr;}\ntemplate<class P>inline auto PathTargetUnit3(P*p)->decltype(p->target){if(!p)return nullptr;return p->target;}\ntemplate<class U>inline auto UnitPathOf(U*u)->decltype(u->path){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}\n'
R1=[r'auto (\w+)=(u|unit)->(\w+);if\(!\1\)return nullptr;auto (\w+)=\1->target;(?:return \4!=\2\?\4:nullptr;|if\(\4==\2\)return nullptr;return \4;|if\(\4!=\2\)return \4;return nullptr;)',
 r'auto (\w+)=(u|unit)->(\w+);if\(!\1\)return nullptr;return \1->target!=\2\?\1->target:nullptr;(x?)',
 r'auto (\w+)=(u|unit)->(\w+);(?:auto|Unit\*) ?(\w+)=\1\?\1->target:nullptr;(?:return \4!=\2\?\4:nullptr;|if\(\4==\2\)return nullptr;return \4;|if\(\4!=\2\)return \4;return nullptr;)',
 r'auto (\w+)=\w*Path\((u|unit)\)()?;(?:if\(!\1\)return nullptr;)?(?:auto|Unit\*) ?(\w+)=(?:\1\?\1->target:nullptr|\1->target);(?:return \4!=\2\?\4:nullptr;|if\(\4==\2\)return nullptr;return \4;|if\(\4!=\2\)return \4;return nullptr;)']
E1=['return t!=%s?t:nullptr;','if(t!=%s)return t;return nullptr;','if(t==%s)return nullptr;return t;','if(t==%s)t=nullptr;return t;']
def do(v):
    s=open(R+f'/queue/attempted/{v}/best.cpp').read(); W={'0':s}
    for r in R1:
        m=re.search(r,s)
        if not m: continue
        i=s.rfind('\n',0,m.start())+1
        u=m[2]; pe='%s->%s'%(u,m[3]) if m[3] else re.match(r'auto \w+=(\w*Path\(\w+\))',m[0])[1]
        for a,h in enumerate(('PathTargetUnit','PathTargetUnit2','PathTargetUnit3')):
            for b,e in enumerate(E1):
                W[f'{a}{b}']=s[:i]+H.split('\n')[a]+'\n'+s[i:m.start()]+f'auto t={h}({pe});'+e%u+s[m.end():]
        break
    if len(W)==1: return v,'nopattern'
    r=ev(v,list(W.values())); q=sorted(zip(r,W)); open(R+f'/work/{v}/tg.cpp','w').write(W[q[0][1]])
    return v,r[0],q[:4]
from concurrent.futures import ProcessPoolExecutor
if __name__=='__main__':
    with ProcessPoolExecutor(3) as ex:
        for r in ex.map(do,L): print(*r,flush=True)
