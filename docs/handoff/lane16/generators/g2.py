import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g1
def dfd0():
    s=list(g1.dfd0())[0][1]
    c=s[s.index('    if (tFound.nValue == g_'):s.index('    LeaveCriticalSection(&g_0000000141EBBD50);\n    return pResult;\n}')]
    A='*pResult = Index_14108DFD0(pTable->tMap.pEntries[%s].nId);\n'; B='sub_000000014108E510(pTable, pResult, pName);\n'
    c=s[s.index('    if (tFound.nValue == g_'):s.rindex('    LeaveCriticalSection')]
    for i,x in enumerate(('(unsigned int)tFound.nValue','tFound.nValue','nIndex')):
        for k in(0,1,2):
            n='    if (tFound.nValue != g_0000000141D38140)\n        '+A%x+'    else\n        '+B
            if x=='nIndex': n='    if (tFound.nValue != g_0000000141D38140)\n    {\n        const unsigned int nIndex = tFound.nValue;\n        '+A%x+'    }\n    else\n        '+B
            t=s.replace(c,n)
            if k==1: t=t.replace('    Index_14108DFD0* sub','    Index_14108DFD0* sub'); t=t.replace('pTable->tMap.pEntries['+x+'].nId','pTable->tMap.Get('+x+')').replace('    Entry_14108DFD0* pEntries;              // 0x00\n','    Entry_14108DFD0* pEntries;              // 0x00\n    __forceinline int Get(unsigned int n) const { return pEntries[n].nId; }\n')
            if k==2: t=t.replace('pTable->tMap.pEntries['+x+'].nId','(&pTable->tMap.pEntries['+x+'])->nId')
            yield '%d%d'%(i,k),t
def ec0():
    s=list(g1.ec0())[0][1]
    s=s.replace('''    char* pHeap;                            // 0x18
    char aInline[8];                        // 0x20''','''    char aPad14[0xC];
    char aInline[8];                        // 0x20: the characters, or the address of them''')
    s=s.replace('        return nLength >= 0 ? aInline : pHeap;','        char* p = aInline;\n        if (nLength < 0)\n            p = *(char**)p;\n        return p;')
    i=s.index('        const char* pRead = pWrite;'); j=s.index('        *pWrite = 0;\n')
    L={'a':s[i:j],'b':'''        const char* pRead = pWrite;
        while (*pRead)
        {
            char c = *pRead++;
            if (c != '\\\\')
            {
                *pWrite++ = c;
            }
            else
            {
                unsigned char nEscaped = *pRead;
                if (!nEscaped)
                    break;
                unsigned char nMapped = g_0000000141DE7930[nEscaped];
                ++pRead;
                *pWrite++ = nMapped ? nMapped : nEscaped;
            }
        }
''','c':'''        const char* pRead = pWrite;
        while (*pRead)
        {
            char c = *pRead++;
            if (c == '\\\\')
            {
                unsigned char nEscaped = *pRead++;
                if (!nEscaped)
                    break;
                unsigned char nMapped = g_0000000141DE7930[nEscaped];
                c = nMapped ? nMapped : nEscaped;
            }
            *pWrite++ = c;
        }
''','d':'''        const char* pRead = pWrite;
        while (*pRead)
        {
            char c = *pRead++;
            if (c != '\\\\')
                *pWrite = c;
            else
            {
                unsigned char nEscaped = *pRead;
                if (!nEscaped)
                    break;
                ++pRead;
                unsigned char nMapped = g_0000000141DE7930[nEscaped];
                *pWrite = nMapped ? nMapped : nEscaped;
            }
            ++pWrite;
        }
'''}
    e0=s[s.index('        if (nExtra > 1)'):s.index('        pData->nLength = (pData')]
    E={'a':e0,'b':'''        while (nExtra > 1)
        {
            pText[--nLength] = 0;
            --nExtra;
        }
''','c':'''        for (; nExtra > 1; --nExtra)
        {
            --nLength;
            pText[nLength] = 0;
        }
''','d':'''        for (int i = nExtra; i > 1; --i)
        {
            --nLength;
            pText[nLength] = 0;
        }
'''}
    M='                unsigned char nMapped = g_0000000141DE7930[nEscaped];\n'
    for l,e,m in itertools.product(L,E,(0,1,2)):
        t=s.replace(s[i:j],L[l]).replace(e0,E[e])
        if m==1: t=t.replace('nMapped ? nMapped : nEscaped','nMapped == 0 ? nEscaped : nMapped')
        if m==2: t=t.replace(M,M+'                if (!nMapped)\n                    nMapped = nEscaped;\n').replace('nMapped ? nMapped : nEscaped','nMapped')
        yield l+e+str(m),t
