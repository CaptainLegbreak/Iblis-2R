import sys,itertools; sys.path.insert(0,'/root/s/tx'); import x18
S=dict(x18.gen())
i=S['qba0'].index('    __forceinline Index_140818040 IndexOf('); j=S['qba0'].index('    __forceinline bool Grow(')
I0=S['qba0'][i:j]
I={'0':I0,'r':'''    __forceinline Index_140818040 IndexOf(const Text_140818040& t) const
    {
        unsigned int nFound = g_0000000141D38140;
        for (unsigned int i = 0; i < nSize; ++i)
        {
            if (sub_00000001407E6080(&t, &pData[i]))
            {
                nFound = i;
                break;
            }
        }
        return nFound;
    }
''','s':'''    __forceinline Index_140818040 IndexOf(const Text_140818040& t) const
    {
        const unsigned int nNone = g_0000000141D38140;
        const Named_140818040* const p = pData;
        const unsigned int nItems = nSize;
        unsigned int nFound = nNone;
        for (unsigned int i = 0; i < nItems; ++i)
        {
            if (sub_00000001407E6080(&t, &p[i]))
            {
                nFound = i;
                break;
            }
        }
        return nFound;
    }
''','c':'''    __forceinline Index_140818040 IndexOf(const Text_140818040& t) const
    {
        Index_140818040 tFound = g_0000000141D38140;
        const Named_140818040* const p = pData;
        const unsigned int nItems = nSize;
        for (unsigned int i = 0; i < nItems; ++i)
        {
            if (sub_00000001407E6080(&t, &p[i]))
            {
                tFound = i;
                break;
            }
        }
        return tFound;
    }
''','d':'''    __forceinline Index_140818040 IndexOf(const Text_140818040& t) const
    {
        const unsigned int nNone = g_0000000141D38140;
        const Named_140818040* const p = pData;
        const unsigned int nItems = nSize;
        unsigned int i = 0;
        while (i < nItems && !sub_00000001407E6080(&t, &p[i]))
            ++i;
        return i < nItems ? i : nNone;
    }
'''}
A0='''        new (&pData[nOld], Place_140818040()) Named_140818040((Named_140818040&&)t);
        return nOld;
'''
def gen():
    for k,f,a,ty in itertools.product(('qba0','qda0','qca0','sba0','qbb0','qaa0'),I,(0,1,2),(0,1,2)):
        s=S[k]; assert A0 in s
        s=s.replace(I0,I[f])
        if a==1: s=s.replace('        const unsigned int nOld = nSize;\n        const unsigned int n = nOld + 1;\n','        unsigned int nResult = g_0000000141D38140;\n        const unsigned int nOld = nSize;\n        const unsigned int n = nOld + 1;\n').replace(A0,A0.replace('return nOld','nResult = nOld;\n        return nResult'))
        if a==2: s=s.replace('    __forceinline Index_140818040 Add(Named_140818040&& t)','    __forceinline Index_140818040 Add(Named_140818040 t)').replace('Add((Named_140818040&&)tNew)','Add(tNew)').replace('Named_140818040((Named_140818040&&)t)','Named_140818040((Named_140818040&&)t)')
        if ty==1: s=s.replace('    if (tFound.n == g_','    if (tFound.IsNone()) //').replace('    __forceinline Index_140818040(unsigned int nNew)','    __forceinline bool IsNone() const { return n == g_0000000141D38140; }\n    __forceinline Index_140818040(unsigned int nNew)')
        if ty==2: s=s.replace('''    Index_140818040 tFound = tNames.IndexOf(tText);
    if (tFound.n == g_0000000141D38140)
        tFound = tNames.Add(Named_140818040(tText));
    return tFound;''','''    const Index_140818040 tFound = tNames.IndexOf(tText);
    if (tFound.n != g_0000000141D38140)
        return tFound;
    return tNames.Add(Named_140818040(tText));''')
        yield k+f+str(a)+str(ty),s
