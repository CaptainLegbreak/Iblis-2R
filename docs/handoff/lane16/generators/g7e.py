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
            if (nValue != g_0000000141D38274)
                return @N@;
        }
        else if (sub_00000001407E6080(g_0000000141DE8030->Get(nValue), tKey))
            return nSlot;
''','''        const int& nValue = pTable->pSlots[nSlot];
        if (nValue < 0)
        {
            if (nValue != g_0000000141D38274)
                return @N@;
        }
        else if (sub_00000001407E6080(g_0000000141DE8030->Get(nValue), tKey))
            return nSlot;
''','''        if (IsUsed_1407E7160(pTable->pSlots[nSlot]))
        {
            if (sub_00000001407E6080(g_0000000141DE8030->Get(pTable->pSlots[nSlot]), tKey))
                return nSlot;
        }
        else if (pTable->pSlots[nSlot] != g_0000000141D38274)
            return @N@;
''']
    ST=['        ++nProbe;\n        nSlot = (nSlot + nProbe) & nMask;\n','        nSlot = (nSlot + ++nProbe) & nMask;\n','        nSlot += ++nProbe;\n        nSlot &= nMask;\n']
    EN=['''    if (nSlot != (@T@)g_0000000141D38140)
        return &pTable->pSlots[nSlot];
    return &g_0000000141D38270;
''','''    return nSlot != (@T@)g_0000000141D38140 ? &pTable->pSlots[nSlot] : &g_0000000141D38270;
''','''    return nSlot == (@T@)g_0000000141D38140 ? &g_0000000141D38270 : &pTable->pSlots[nSlot];
''','''    const int& nFound = nSlot != (@T@)g_0000000141D38140 ? pTable->pSlots[nSlot] : g_0000000141D38270;
    return (int*)&nFound;
''']
    for (ci,c),(ti,(t1,t2)),(li,l),(si,st),(ei,e) in itertools.product(enumerate(CAP),enumerate(TY[:3]),enumerate(LP),enumerate(ST),enumerate(EN)):
        N='g_0000000141D38140'
        F='''__forceinline bool IsUsed_1407E7160(int n) { return n >= 0; }

// Finds the slot, or the number that stands for none.
__forceinline %s FindSlot_1407E7160(const Table_1407E7160* pTable, const TextView_1407E6080& tKey)
{
%s    %s nSlot = sub_00000001407E73C0(tKey.pText, tKey.nLength, tKey.nLength) & nMask;
    for (%s nProbe = 0;;)
    {
%s%s    }
}

// 0x00000001407E7160
int* sub_00000001407E7160(Table_1407E7160* pTable, TextView_1407E6080* pKey)
{
    %s nSlot = FindSlot_1407E7160(pTable, *pKey);
%s}
'''%(t1,c,t2,t2,l,st,t1,e.replace('@T@',t1))
        yield '%d%d%d%d%d'%(ci,ti,li,si,ei),H+F.replace('@N@',N)
