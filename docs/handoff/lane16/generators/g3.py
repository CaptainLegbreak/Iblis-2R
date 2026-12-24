import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g1,g2
def dfd0():
    s=list(g1.dfd0())[0][1]
    i=s.index('Index_141009D00* sub_0000000141009D00(Index_141009D00* pResult'); j=s.index('{\n',i)
    tail=s[j:]
    LK='''struct Lock_141009D00
{
    __forceinline Lock_141009D00() { EnterCriticalSection(&g_0000000141DCC980); }
    __forceinline ~Lock_141009D00() { LeaveCriticalSection(&g_0000000141DCC980); }
};

// 0x0000000141009D00
'''
    B={'a':'''{
    Lock_141009D00 tLock;
    Table_141009D00* pTable = g_0000000141D205D0;
    if (!HasText_141009D00(pName->pText))
        return g_0000000141C48F60;
    Index_141009D00 tFound;
    sub_000000014100A7A0(&pTable->tMap, &tFound, pName);
    if (tFound.nValue != g_0000000141C48F60)
        return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;
    return @ADD@;
}
''','b':'''{
    Lock_141009D00 tLock;
    return Find_141009D00(g_0000000141D205D0, pName);
}
''','c':'''{
    EnterCriticalSection(&g_0000000141DCC980);
    Table_141009D00* pTable = g_0000000141D205D0;
    if (!HasText_141009D00(pName->pText))
    {
        Index_141009D00 tNone = g_0000000141C48F60;
        LeaveCriticalSection(&g_0000000141DCC980);
        return tNone;
    }
    Index_141009D00 tFound;
    sub_000000014100A7A0(&pTable->tMap, &tFound, pName);
    Index_141009D00 tResult = tFound.nValue != g_0000000141C48F60 ? Index_141009D00(pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId) : @ADD@;
    LeaveCriticalSection(&g_0000000141DCC980);
    return tResult;
}
'''}
    I='''__forceinline Index_141009D00 Find_141009D00(Table_141009D00* pTable, const Name_141009D00* pName)
{
    if (!HasText_141009D00(pName->pText))
        return g_0000000141C48F60;
    Index_141009D00 tFound;
    sub_000000014100A7A0(&pTable->tMap, &tFound, pName);
    if (tFound.nValue != g_0000000141C48F60)
        return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;
    return @ADD@;
}
'''
    # the callees return the index through a hidden pointer
    h=s[:i].replace('Index_141009D00* sub_000000014100A240(Table_141009D00* pTable, Index_141009D00* pResult, const Name_141009D00* pName);','AAA')
    ad='pTable->sub_000000014100A240(pName)'
    h=h.replace('AAA   // 0x000000014100A240\n','').replace('    Map_141009D00 tMap;                     // 0x10\n','    Map_141009D00 tMap;                     // 0x10\n\n    Index_141009D00 sub_000000014100A240(const Name_141009D00* pName);   // 0x000000014100A240\n')
    h=h.rstrip(); assert h.endswith('// 0x0000000141009D00'); h=h[:-len('// 0x0000000141009D00')]
    for b in B:
        for x in(0,1,2):
            t=h+(I if b=='b' else '')+LK+'Index_141009D00 sub_0000000141009D00(const Name_141009D00* pName)\n'+B[b]
            t=t.replace('@ADD@',ad)
            if x==1: t=t.replace('return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;','return Index_141009D00(pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId);')
            if x==2: t=t.replace('    if (tFound.nValue != g_0000000141C48F60)\n        return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;\n    return '+ad+';','    if (tFound.nValue == g_0000000141C48F60)\n        return '+ad+';\n    return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;')
            yield b+str(x),t
def ec0():
    s=dict(g2.ec0())['ab1']
    i=s.index('        const char* pRead = pWrite;'); j=s.index('        *pWrite = 0;\n')
    MID='''                unsigned char nEscaped = %s;
                if (!nEscaped)
                    break;
                unsigned char nMapped = g_0000000141CF8720[nEscaped];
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
        F.append(lp(R+'        while (*pRead)\n','            char c = Next_140773DA0(pRead);\n',MID%('*pRead','++pRead;',p2),t,p2))
        F.append(lp(R+'        while (*pRead)\n','            char c = Next_140773DA0(pRead);\n',(MID%('*pRead','@@',p2)).replace('                @@\n','').replace('unsigned char nEscaped = *pRead;','unsigned char nEscaped = *pRead;').replace('nMapped = g_0000000141CF8720[nEscaped]','nMapped = g_0000000141CF8720[(unsigned char)Next_140773DA0(pRead)]'),t,p2))
        F.append(lp('        const unsigned char* pRead = (const unsigned char*)pWrite;\n        while (*pRead)\n','            char c = *pRead;\n            ++pRead;\n',MID%('*pRead','++pRead;',p2),t,p2))
        F.append(lp('        const unsigned char* pRead = (const unsigned char*)pWrite;\n        for (unsigned char c = *pRead; c; c = *pRead)\n','            ++pRead;\n',(MID%('*pRead','++pRead;',p2)),t,p2))
        F.append(lp('        const unsigned char* pRead = (const unsigned char*)pWrite;\n        for (unsigned char c = *pRead; c; c = *pRead)\n','            ++pRead;\n',(MID%('*pRead','++pRead;',p2)).replace('unsigned char nEscaped = *pRead;','c = *pRead;').replace('nEscaped','c'),t,p2))
        F.append(lp(R+'        for (char c = *pRead; c; c = *pRead)\n','            ++pRead;\n',(MID%('*pRead','++pRead;',p2)).replace('unsigned char nEscaped = *pRead;','c = *pRead;').replace('[nEscaped]','[(unsigned char)c]').replace('nEscaped','c'),t,p2))
    for n,f in enumerate(F):
        t=s[:i]+f+s[j:]
        t=t.replace('struct String_140773DA0\n','__forceinline char Next_140773DA0(const char*& p) { char c = *p; ++p; return c; }\nstruct String_140773DA0\n',1)
        yield n,t
