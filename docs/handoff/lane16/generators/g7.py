import itertools
HD=open('/root/s/tx/orig_140776040.cpp').read()
def gen():
    H='''// Finds a text in a table of names that maps to numbers, by open addressing with growing steps.
struct View_140776040
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};
struct Text_140776040 { void* pShared; void* pOther; };
struct Pool_140776040
{
    char unk0x00[0x18];
    Text_140776040** ppPages;               // 0x18
@G@};
struct Table_140776040
{
    int* pSlots;                            // 0x00
    int nCapacity;                          // 0x08
};
extern Pool_140776040* g_0000000141CF8E20;  // 0x0000000141CF8E20
extern int g_0000000141C49094;              // 0x0000000141C49094
extern int g_0000000141C48F60;              // 0x0000000141C48F60
extern int g_0000000141C49090;              // 0x0000000141C49090
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
bool sub_0000000140774F60(const Text_140776040& tText, const View_140776040& tView);   // 0x0000000140774F60

@F@// 0x0000000140776040
int* sub_0000000140776040(Table_140776040* pTable, View_140776040* pKey)
{
'''
    G='    __forceinline Text_140776040& Get(unsigned int n) const { return ppPages[n >> 7][n & 0x7F]; }\n'
    F='''// Finds the slot, or the number that stands for none.
__forceinline unsigned int FindSlot_140776040(const Table_140776040* pTable, const View_140776040& tKey)
{
    int nCapacity = pTable->nCapacity;
    if (!nCapacity)
        return g_0000000141C48F60;
    unsigned int nMask = nCapacity - 1;
    unsigned int nSlot = sub_00000001407762A0(tKey.pText, tKey.nLength, tKey.nLength) & nMask;
    for (unsigned int nProbe = 0;;)
    {
        int nValue = pTable->pSlots[nSlot];
        if (nValue < 0)
        {
            if (nValue != g_0000000141C49094)
                return g_0000000141C48F60;
        }
        else if (sub_0000000140774F60(g_0000000141CF8E20->Get(nValue), tKey))
            return nSlot;
        ++nProbe;
        nSlot = (nSlot + nProbe) & nMask;
    }
}

'''
    B='''    unsigned int nSlot = FindSlot_140776040(pTable, *pKey);
    if (nSlot != (unsigned int)g_0000000141C48F60)
        return &pTable->pSlots[nSlot];
    return &g_0000000141C49090;
}
'''
    yield 'inl',(H+B).replace('@G@',G).replace('@F@',F)
    L0='''    int nCapacity = pTable->nCapacity;
    if (nCapacity)
    {
        unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = sub_00000001407762A0(pKey->pText, pKey->nLength, pKey->nLength) & nMask;
        @P@
        for (@I@;;)
        {
            int nValue = @V@;
            if (nValue < 0)
            {
                if (nValue != @D@)
                    break;
            }
            else if (sub_0000000140774F60(@O@->Get(nValue), *pKey))
            {
                if (nSlot != (unsigned int)g_0000000141C48F60)
                    return @R@;
                break;
            }
            ++nProbe;
            nSlot = (nSlot + nProbe) & nMask;
        }
    }
    return &g_0000000141C49090;
}
'''
    P={'none':'','loc':'int* pSlots = pTable->pSlots;\n        const Pool_140776040* pPool = g_0000000141CF8E20;\n        const int nDeleted = g_0000000141C49094;'}
    for p,i,v in itertools.product(P,('unsigned int nProbe = 0','int nProbe = 0'),range(4)):
        sl='pSlots' if p=='loc' else 'pTable->pSlots'
        V=[sl+'[nSlot]','*(int*)((char*)%s + (unsigned long long)nSlot * 4)'%sl,'*(%s + nSlot)'%sl,sl+'[(int)nSlot]'][v]
        R=['&'+sl+'[nSlot]','(int*)((char*)%s + (unsigned long long)nSlot * 4)'%sl,sl+' + nSlot','&'+sl+'[(int)nSlot]'][v]
        b=L0.replace('@P@',P[p]).replace('@I@',i).replace('@V@',V).replace('@R@',R).replace('@D@','nDeleted' if p=='loc' else 'g_0000000141C49094').replace('@O@','pPool' if p=='loc' else 'g_0000000141CF8E20')
        yield p+i[:3]+str(v),(H+b).replace('@G@',G).replace('@F@','')
