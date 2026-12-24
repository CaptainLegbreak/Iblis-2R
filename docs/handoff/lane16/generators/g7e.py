import itertools,sys; sys.path.insert(0,'/root/s/tx'); import g7,g7c
def gen():
    s=dict(g7c.gen())['ainl'].replace('#pragma function(memcmp)\n','')
    a=s.index('// Finds the slot, or'); H=s[:a]
    CAP=['''    int nCapacity = pTable->nCapacity;
    if (!nCapacity)
        return @N@;
    unsigned int nMask = nCapacity - 1;
''','''    if (pTable->nCapacity == 0)
        return @N@;
    unsigned int nMask = pTable->nCapacity - 1;
''','''    unsigned int nMask = pTable->nCapacity - 1;
    if (pTable->nCapacity == 0)
        return @N@;
''','''    int nCapacity = pTable->nCapacity;
    int nMask = nCapacity - 1;
    if (nCapacity <= 0)
        return @N@;
''']
    TY=[('unsigned int','unsigned int'),('int','int'),('unsigned int','int'),('Index','unsigned int')]
    LP=['''        int nValue = pTable->pSlots[nSlot];
        if (nValue < 0)
        {
            if (nValue != g_0000000141C49094)
                return @N@;
        }
        else if (sub_0000000140774F60(g_0000000141CF8E20->Get(nValue), tKey))
            return nSlot;
''','''        const int& nValue = pTable->pSlots[nSlot];
        if (nValue < 0)
        {
            if (nValue != g_0000000141C49094)
                return @N@;
        }
        else if (sub_0000000140774F60(g_0000000141CF8E20->Get(nValue), tKey))
            return nSlot;
''','''        if (IsUsed_140776040(pTable->pSlots[nSlot]))
        {
            if (sub_0000000140774F60(g_0000000141CF8E20->Get(pTable->pSlots[nSlot]), tKey))
                return nSlot;
        }
        else if (pTable->pSlots[nSlot] != g_0000000141C49094)
            return @N@;
''']
    ST=['        ++nProbe;\n        nSlot = (nSlot + nProbe) & nMask;\n','        nSlot = (nSlot + ++nProbe) & nMask;\n','        nSlot += ++nProbe;\n        nSlot &= nMask;\n']
    EN=['''    if (nSlot != (@T@)g_0000000141C48F60)
        return &pTable->pSlots[nSlot];
    return &g_0000000141C49090;
''','''    return nSlot != (@T@)g_0000000141C48F60 ? &pTable->pSlots[nSlot] : &g_0000000141C49090;
''','''    return nSlot == (@T@)g_0000000141C48F60 ? &g_0000000141C49090 : &pTable->pSlots[nSlot];
''','''    const int& nFound = nSlot != (@T@)g_0000000141C48F60 ? pTable->pSlots[nSlot] : g_0000000141C49090;
    return (int*)&nFound;
''']
    for (ci,c),(ti,(t1,t2)),(li,l),(si,st),(ei,e) in itertools.product(enumerate(CAP),enumerate(TY[:3]),enumerate(LP),enumerate(ST),enumerate(EN)):
        N='g_0000000141C48F60'
        F='''__forceinline bool IsUsed_140776040(int n) { return n >= 0; }

// Finds the slot, or the number that stands for none.
__forceinline %s FindSlot_140776040(const Table_140776040* pTable, const TextView_140774F60& tKey)
{
%s    %s nSlot = sub_00000001407762A0(tKey.pText, tKey.nLength, tKey.nLength) & nMask;
    for (%s nProbe = 0;;)
    {
%s%s    }
}

// 0x0000000140776040
int* sub_0000000140776040(Table_140776040* pTable, TextView_140774F60* pKey)
{
    %s nSlot = FindSlot_140776040(pTable, *pKey);
%s}
'''%(t1,c,t2,t2,l,st,t1,e.replace('@T@',t1))
        yield '%d%d%d%d%d'%(ci,ti,li,si,ei),H+F.replace('@N@',N)
