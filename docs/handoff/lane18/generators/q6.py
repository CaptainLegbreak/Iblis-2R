from atom import w,W
import re,itertools
def rep(s,a,b,c=-1):
    assert a in s,a[:80]
    return s.replace(a,b,c)
v='14111B920'; s=open(f'{W}{v}/nb.cpp').read()
s=re.sub(r'extern "C" void _ReadWriteBarrier\(void\);\n|#pragma intrinsic\(_ReadWriteBarrier\)\n','',s)
i=s.index('        if (++ppBucket < ppEnd)\n'); j=s.index('    void Next()'); 
L='for (int nOnce = 1; nOnce; --nOnce) {}\n'
BO={'a':'''        while (++ppBucket < ppEnd)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
''','b':'''        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
''','c':'''        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
''','d':'''        ++ppBucket;
        while (ppBucket < ppEnd && !(pNode = *ppBucket))
            ++ppBucket;
''','e':'''        if (++ppBucket < ppEnd)
        {
            do
            {
                pNode = *ppBucket;
                if (pNode)
                    return;
            } while (++ppBucket < ppEnd);
        }
''','f':'''        do
        {
            if (++ppBucket >= ppEnd)
                return;
            pNode = *ppBucket;
        } while (!pNode);
'''}
C1='        if (!pNode)\n            SkipEmpty();\n'
for k,b in BO.items():
    for m in range(5):
        t=s[:i]+b+'    }\n'+s[j:]
        if m==1: t=t.replace('    void SkipEmpty()\n    {\n','    void SkipEmpty()\n    {\n        '+L)
        if m==2: t=rep(t,'            pNode = *ppBucket;\n','            '+L+'            pNode = *ppBucket;\n',1)
        if m==3: t=rep(t,C1,'        if (!pNode)\n        {\n            '+L+'            SkipEmpty();\n        }\n')
        if m==4: t=rep(t,'        pNode = 0;\n        SkipEmpty();','        '+L+'        pNode = 0;\n        SkipEmpty();')
        w(v,f'a{k}{m}',t)
