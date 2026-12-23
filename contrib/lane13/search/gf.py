# gf.py VA:file ... : many forms of the one-bit quest flag getter -> work/VA/gf.cpp
import sys,re,os,itertools
MY=sys.argv; sys.argv=MY[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
from concurrent.futures import ProcessPoolExecutor
def one(a):
    v,f=a.split(':')
    try:
        s=open(R+'/work/%s/%s.cpp'%(v,f)).read()
        m=re.search(r'(?:(?:__forceinline|inline) int Bit_\w+\([^\n]*\n)?(?:__forceinline|inline) (?:int|bool) QUESTRECORD_GetQuestState\((\w+)\* (\w+), int (\w+), int (\w+)\)\s*\{[^{}]*\}\n?',s)
        T=m[1]; b=re.search(r'(\w+)->(\w+)',m[0])[2]; M=re.search(r'(\w+)\[[^\]]*& ?7\]',m[0])[1]
        st=re.search(r'\n    static const int gnMasks[^\n]*',m[0]); st=st[0].strip() if st else ''
        V={s:'0'}
        for h,bt,ix,(o,O),nb,rt in itertools.product((0,1),('long long','int','unsigned long long'),('n & 7','(int)n & 7'),(('p[n >> 3] & %s','a'),('%s & p[n >> 3]','b')),('int nBase = 16 * q;|(long long)nBase + st','long long nBase = 16 * q;|nBase + st','int nBase = q << 4;|(long long)nBase + st','|16 * q + st','|(long long)st + 16 * q'),(' != 0','')):
            pre,arg=nb.split('|'); e=o%('%s[%s]'%(M,ix))
            if h: x='__forceinline int BITMANIP_GetBitState(unsigned char* p, %s n) { %s return %s; }\ninline int QUESTRECORD_GetQuestState(%s* pFlags, int q, int st) { %s return BITMANIP_GetBitState(pFlags->%s, %s)%s; }\n'%(bt,st,e,T,pre,b,arg,rt)
            else: x='inline int QUESTRECORD_GetQuestState(%s* pFlags, int q, int st) { %s %s const %s n = %s; return (%s)%s; }\n'%(T,st,pre,bt,arg,e.replace('p[','pFlags->%s['%b),rt)
            V.setdefault(s[:m.start()]+x+s[m.end():],'h%d %s %s %s %s%s'%(h,bt,ix,O,nb,rt))
        K=list(V); r=ev(v,K); q=sorted(range(len(r)),key=lambda k:r[k]); open(R+'/work/%s/gf.cpp'%v,'w').write(K[q[0]])
        return v,[(r[k],V[K[k]]) for k in q[:4]],r[0],len(K)
    except Exception as e: return v,'ERR',repr(e)[:100]
if __name__=='__main__':
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,MY[1:]): print(*r,flush=True)
