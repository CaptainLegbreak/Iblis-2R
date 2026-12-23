from atom import w,W
v='1407D9200'
s=open(f'{W}{v}/b00.cpp').read()
O="        String_140035890* pNew = (String_140035890*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(String_140035890), 8);\n"; assert O in s
AL=[O,"        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();\n        String_140035890* pNew = (String_140035890*)pAllocator->Allocate(nNew * sizeof(String_140035890), 8);\n",
"        String_140035890* pNew = AllocateItems<String_140035890>(nNew);\n"]
T="template <class T>\ninline T* AllocateItems(unsigned long long nItems) { return (T*)sub_0000000140BB4BD0()->Allocate(nItems * sizeof(T), 8); }\n"
i=s.index("    bool bFound = false;\n"); j=s.index("    if (bFound)\n        return 8;")
C="CompareNoCase(szAlias, pCommand->tAliases.pData[%s].pData) == 0"
L=['''    bool bFound = false;
    unsigned long long i = 0;
    while (i < pCommand->tAliases.nSize && !bFound)
    {
        bFound = %s;
        ++i;
    }
'''%(C%'i'),'''    unsigned long long nAliases = pCommand->tAliases.nSize;
    bool bFound = false;
    for (unsigned long long i = 0; i != nAliases && !bFound; i++)
        bFound = %s;
'''%(C%'i'),'''    bool bFound = false;
    for (unsigned long long i = 0, n = pCommand->tAliases.nSize; !bFound && i < n; ++i)
        bFound = %s;
'''%(C%'i'),'''    bool bFound = false;
    for (unsigned int i = 0; i < pCommand->tAliases.nSize && !bFound; ++i)
        bFound = %s;
'''%(C%'i'),'''    bool bFound = false;
    unsigned long long i = 0;
    const unsigned long long nAliases = pCommand->tAliases.nSize;
    if (nAliases > 0)
    {
        do
        {
            if (bFound)
                break;
            bFound = %s;
        } while (++i < nAliases);
    }
'''%(C%'i'),'''    bool bFound = false;
    for (unsigned long long i = 0, n = pCommand->tAliases.nSize; !bFound && i < n;)
        bFound = %s;
'''%(C%'i++')]
k0=s.index("struct Command_1407D9200")
for a,al in enumerate(AL):
    for l,lp in enumerate(L): w(v,f'c{a}{l}',s[:i].replace(O,al).replace("inline void Vector_1407D9200::Reserve",(T if a==2 else "")+"inline void Vector_1407D9200::Reserve")+lp+s[j:])
