import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g1,g2
def dfd0():
    s=list(g1.dfd0())[0][1]
    i=s.index('Index_14108DFD0* sub_000000014108DFD0(Index_14108DFD0* pResult'); j=s.index('{\n',i)
    tail=s[j:]
    LK='''struct Lock_14108DFD0
{
    __forceinline Lock_14108DFD0() { EnterCriticalSection(&g_0000000141EBBD50); }
    __forceinline ~Lock_14108DFD0() { LeaveCriticalSection(&g_0000000141EBBD50); }
};

// 0x000000014108DFD0
'''
    B={'a':'''{
    Lock_14108DFD0 tLock;
    Table_14108DFD0* pTable = g_0000000141E0F800;
    if (!HasText_14108DFD0(pName->pText))
        return g_0000000141D38140;
    Index_14108DFD0 tFound;
    sub_000000014108EA70(&pTable->tMap, &tFound, pName);
    if (tFound.nValue != g_0000000141D38140)
        return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;
    return @ADD@;
}
''','b':'''{
    Lock_14108DFD0 tLock;
    return Find_14108DFD0(g_0000000141E0F800, pName);
}
''','c':'''{
    EnterCriticalSection(&g_0000000141EBBD50);
    Table_14108DFD0* pTable = g_0000000141E0F800;
    if (!HasText_14108DFD0(pName->pText))
    {
        Index_14108DFD0 tNone = g_0000000141D38140;
        LeaveCriticalSection(&g_0000000141EBBD50);
        return tNone;
    }
    Index_14108DFD0 tFound;
    sub_000000014108EA70(&pTable->tMap, &tFound, pName);
    Index_14108DFD0 tResult = tFound.nValue != g_0000000141D38140 ? Index_14108DFD0(pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId) : @ADD@;
    LeaveCriticalSection(&g_0000000141EBBD50);
    return tResult;
}
'''}
    I='''__forceinline Index_14108DFD0 Find_14108DFD0(Table_14108DFD0* pTable, const Name_14108DFD0* pName)
{
    if (!HasText_14108DFD0(pName->pText))
        return g_0000000141D38140;
    Index_14108DFD0 tFound;
    sub_000000014108EA70(&pTable->tMap, &tFound, pName);
    if (tFound.nValue != g_0000000141D38140)
        return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;
    return @ADD@;
}
'''
    # the callees return the index through a hidden pointer
    h=s[:i].replace('Index_14108DFD0* sub_000000014108E510(Table_14108DFD0* pTable, Index_14108DFD0* pResult, const Name_14108DFD0* pName);','AAA')
    ad='pTable->sub_000000014108E510(pName)'
    h=h.replace('AAA   // 0x000000014108E510\n','').replace('    Map_14108DFD0 tMap;                     // 0x10\n','    Map_14108DFD0 tMap;                     // 0x10\n\n    Index_14108DFD0 sub_000000014108E510(const Name_14108DFD0* pName);   // 0x000000014108E510\n')
    h=h.rstrip(); assert h.endswith('// 0x000000014108DFD0'); h=h[:-len('// 0x000000014108DFD0')]
    for b in B:
        for x in(0,1,2):
            t=h+(I if b=='b' else '')+LK+'Index_14108DFD0 sub_000000014108DFD0(const Name_14108DFD0* pName)\n'+B[b]
            t=t.replace('@ADD@',ad)
            if x==1: t=t.replace('return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;','return Index_14108DFD0(pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId);')
            if x==2: t=t.replace('    if (tFound.nValue != g_0000000141D38140)\n        return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;\n    return '+ad+';','    if (tFound.nValue == g_0000000141D38140)\n        return '+ad+';\n    return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;')
            yield b+str(x),t
def ec0():
    s=dict(g2.ec0())['ab1']
    i=s.index('        const char* pRead = pWrite;'); j=s.index('        *pWrite = 0;\n')
    MID='''                unsigned char nEscaped = %s;
                if (!nEscaped)
                    break;
                unsigned char nMapped = g_0000000141DE7930[nEscaped];
                %s
                *pWrite%s = nMapped == 0 ? nEscaped : nMapped;
'''
    def lp(head,first,mid,tail,p2):
        return head+'        {\n'+first+"            if (c != '\\\\')\n            {\n                *pWrite"+p2+" = c;\n            }\n            else\n            {\n"+mid+'            }\n'+tail+'        }\n'
    R='        const char* pRead = pWrite;\n'
    F=[]
    for p2,t in(('++',''),('','            ++pWrite;\n')):
        F.append(lp(R+'        char c = *pRead;\n        while (c)\n','            ++pRead;\n',MID%('*pRead','++pRead;',p2),t+'            c = *pRead;\n',p2))
        F.append(lp(R+'        while (char c = *pRead)\n','            ++pRead;\n',MID%('*pRead','++pRead;',p2),t,p2))
        F.append(lp(R+'        for (char c; (c = *pRead) != 0;)\n','            pRead = pRead + 1;\n',MID%('*pRead','pRead = pRead + 1;',p2),t,p2))
        F.append(lp(R+'        for (char c = *pRead; c; c = *pRead)\n','            ++pRead;\n',MID%('*pRead','++pRead;',p2),t,p2))
        F.append(lp(R+'        while (*pRead)\n','            char c = Next_1407E4EC0(pRead);\n',MID%('*pRead','++pRead;',p2),t,p2))
        F.append(lp(R+'        while (*pRead)\n','            char c = Next_1407E4EC0(pRead);\n',(MID%('*pRead','@@',p2)).replace('                @@\n','').replace('unsigned char nEscaped = *pRead;','unsigned char nEscaped = *pRead;').replace('nMapped = g_0000000141DE7930[nEscaped]','nMapped = g_0000000141DE7930[(unsigned char)Next_1407E4EC0(pRead)]'),t,p2))
        F.append(lp('        const unsigned char* pRead = (const unsigned char*)pWrite;\n        while (*pRead)\n','            char c = *pRead;\n            ++pRead;\n',MID%('*pRead','++pRead;',p2),t,p2))
        F.append(lp('        const unsigned char* pRead = (const unsigned char*)pWrite;\n        for (unsigned char c = *pRead; c; c = *pRead)\n','            ++pRead;\n',(MID%('*pRead','++pRead;',p2)),t,p2))
        F.append(lp('        const unsigned char* pRead = (const unsigned char*)pWrite;\n        for (unsigned char c = *pRead; c; c = *pRead)\n','            ++pRead;\n',(MID%('*pRead','++pRead;',p2)).replace('unsigned char nEscaped = *pRead;','c = *pRead;').replace('nEscaped','c'),t,p2))
        F.append(lp(R+'        for (char c = *pRead; c; c = *pRead)\n','            ++pRead;\n',(MID%('*pRead','++pRead;',p2)).replace('unsigned char nEscaped = *pRead;','c = *pRead;').replace('[nEscaped]','[(unsigned char)c]').replace('nEscaped','c'),t,p2))
    for n,f in enumerate(F):
        t=s[:i]+f+s[j:]
        t=t.replace('struct String_1407E4EC0\n','__forceinline char Next_1407E4EC0(const char*& p) { char c = *p; ++p; return c; }\nstruct String_1407E4EC0\n',1)
        yield n,t
