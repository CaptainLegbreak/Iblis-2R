import itertools,re
S=open('/root/s/tx/base_1407A6F20.cpp').read()
i=S.index('    __forceinline Index_1407A6F20 Add('); j=S.index('};\n',i); ADD=S[i:j]
g0=S.index('    __forceinline bool Grow('); GR=S[g0:i]
def gen():
    AT=[S,S.replace('long volatile nRefs;','std::atomic<int> nRefs;').replace('++*(std::atomic<int>*)&nRefs','++nRefs').replace('(*(std::atomic<int>*)&nRefs)--','nRefs--')]
    AT.append(AT[1].replace('++nRefs','nRefs.fetch_add(1)').replace('nRefs-- == 1','nRefs.fetch_sub(1) == 1'))
    PUT='        new (&pData[nOld], Place_1407A6F20()) Named_1407A6F20((Named_1407A6F20&&)t);\n'
    assert PUT in ADD
    D=[ADD,
     ADD.replace('        const unsigned int n = nOld + 1;\n','').replace('Grow(n)','Grow(nOld + 1)').replace('nSize = n;','nSize = nOld + 1;'),
     ADD.replace('        const unsigned int n = nOld + 1;\n','').replace('Grow(n)','Grow(nSize + 1)').replace('nSize = n;','nSize = nOld + 1;'),
     ADD.replace('        const unsigned int n = nOld + 1;\n','').replace('Grow(n)','Grow(nOld + 1)').replace('nSize = n;','++nSize;'),
     ADD.replace('        const unsigned int n = nOld + 1;\n','').replace('nOld >= nCapacity','nOld + 1 > nCapacity').replace('Grow(n)','Grow(nOld + 1)').replace('nSize = n;','nSize = nOld + 1;'),
     ADD.replace('''        const unsigned int n = nOld + 1;
        if (nOld >= nCapacity)
        {
            if (!Grow(n))
                return g_0000000141C48F60;
        }
''','''        if (!Reserve(nOld + 1))
            return g_0000000141C48F60;
''').replace('nSize = n;','nSize = nOld + 1;')]
    RES='''    __forceinline bool Reserve(unsigned int n)
    {
        if (n <= nCapacity)
            return true;
        return Grow(n);
    }
'''
    CMP=['nGrow < n','n > nGrow','nGrow - n > nGrow','(int)0 != (nGrow < n)','nGrow < nSize + 1','nGrow <= nSize']
    PUTS=[PUT,'''        Named_1407A6F20* pNew = &pData[nOld];
        new (pNew, Place_1407A6F20()) Named_1407A6F20((Named_1407A6F20&&)t);
''','        Construct(&pData[nOld], (Named_1407A6F20&&)t);\n']
    CON='    static __forceinline void Construct(Named_1407A6F20* p, Named_1407A6F20&& t) { new (p, Place_1407A6F20()) Named_1407A6F20((Named_1407A6F20&&)t); }\n'
    for (ai,a),(di,d),(ci,c),(pi,p) in itertools.product(enumerate(AT),enumerate(D),enumerate(CMP),enumerate(PUTS)):
        yield '%d%d%d%d'%(ai,di,ci,pi),a.replace(ADD,CON+RES+d.replace(PUT,p)).replace(GR,GR.replace('nGrow < n',c))
