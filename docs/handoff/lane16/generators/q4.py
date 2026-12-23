import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import q3
def gen(V='1409B5FC0'):
    G=dict(q3.gen())
    for base in ('11001','10001','12001','13001','11011','13101'):
        s=G[base]
        new=re.search(r'struct New_%s : Text_140800250\n\{'%V,s).group(0)
        RAWC='''Shared_0000000140614050* pShared;'''
        # New as own class with its own destructor
        own=s.replace('struct New_%s : Text_140800250\n{'%V,'struct New_%s\n{\n    Shared_0000000140614050* p;             // 0x00\n\n    __forceinline ~New_%s()\n    {\n        if (p)\n            p->Release();\n    }\n    __forceinline operator const Text_140800250&() const { return *(const Text_140800250*)this; }'%(V,V))
        i=own.index('struct New_'+V+'\n'); j=own.index('};\n',i)
        body=own[i:j].replace('__forceinline New_%s(const char* sz)'%V,'__forceinline New_%s(const char* sz) : p(nullptr)'%V).replace('        tRef.pShared =','        p =')
        own=own[:i]+body+own[j:]
        for o in (0,1):
            t=own if o else s
            for ci in range(8):
                u=t
                a='Copy_%s(szRest, sizeof(szRest), tPath.'%V
                if ci==1: u=re.sub(r'(    if \(IsWhole_)',r'    const Text_140800250& tSame = tPath;\n\1',u)
                if ci==2: u=re.sub(r'(Copy_%s\(szRest, sizeof\(szRest\), )([^;]*)\);'%V,r'const char* szFrom = \2;\n        \1szFrom);',u)
                if ci==3: u=re.sub(r'    if \(IsWhole_%s\((.*)\)\)\n'%V,r'    const char* szPath = \1;\n    if (IsWhole_%s(szPath))\n'%V,u)
                if ci==4: u=u.replace('static inline','__forceinline')
                if ci==5: u=u.replace('const char* szFrom)\n{\n    const unsigned long long nLength = strlen(szFrom);','const char* szFrom)\n{\n    unsigned long long nLength = 0;\n    while (szFrom[nLength])\n        ++nLength;')
                if ci==6: u=re.sub(r'(Copy_%s\(szRest, sizeof\(szRest\), )([^;]*)\);'%V,r'\1D2_X(tPath));',u).replace('\n// The real path of a path: a','\n__forceinline const char* D2_X(const Text_140800250& t)\n{\n    const Shared_0000000140614050* p = t.tRef.pShared;\n    const char* sz = p->aText;\n    if (p->nLength < 0)\n        sz = *(const char* const*)sz;\n    return sz;\n}\n// The real path of a path: a').replace('_X','_'+V)
                if ci==7: u=re.sub(r'(Copy_%s\(szRest, sizeof\(szRest\), )([^;]*)\);'%V,r'\1Data_140800250(tPath.tRef.pShared));',u)
                yield base+'%d%d'%(o,ci),u
