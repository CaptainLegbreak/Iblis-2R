import itertools
HD=open('/root/s/tx/orig_1407E7160.cpp').read()
def gen():
    H='''// Finds a text in a table of names that maps to numbers, by open addressing with growing steps.
struct View_1407E7160
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};
struct Text_1407E7160 { void* pShared; void* pOther; };
struct Pool_1407E7160
{
    char unk0x00[0x18];
    Text_1407E7160** ppPages;               // 0x18
@G@};
struct Table_1407E7160
{
    int* pSlots;                            // 0x00
    int nCapacity;                          // 0x08
};
extern Pool_1407E7160* g_0000000141DE8030;  // 0x0000000141DE8030
extern int g_0000000141D38274;              // 0x0000000141D38274
extern int g_0000000141D38140;              // 0x0000000141D38140
extern int g_0000000141D38270;              // 0x0000000141D38270
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
bool sub_00000001407E6080(const Text_1407E7160& tText, const View_1407E7160& tView);   // 0x00000001407E6080

@F@// 0x00000001407E7160
int* sub_00000001407E7160(Table_1407E7160* pTable, View_1407E7160* pKey)
{
'''
    G='    __forceinline Text_1407E7160& Get(unsigned int n) const { return ppPages[n >> 7][n & 0x7F]; }\n'
    F='''// Finds the slot, or the number that stands for none.
__forceinline unsigned int FindSlot_1407E7160(const Table_1407E7160* pTable, const View_1407E7160& tKey)
{
    int nCapacity = pTable->nCapacity;
    if (!nCapacity)
        return g_0000000141D38140;
    unsigned int nMask = nCapacity - 1;
    unsigned int nSlot = sub_00000001407E73C0(tKey.pText, tKey.nLength, tKey.nLength) & nMask;
    for (unsigned int nProbe = 0;;)
    {
        int nValue = pTable->pSlots[nSlot];
        if (nValue < 0)
        {
            if (nValue != g_0000000141D38274)
                return g_0000000141D38140;
        }
        else if (sub_00000001407E6080(g_0000000141DE8030->Get(nValue), tKey))
            return nSlot;
        ++nProbe;
        nSlot = (nSlot + nProbe) & nMask;
    }
}

'''
    B='''    unsigned int nSlot = FindSlot_1407E7160(pTable, *pKey);
    if (nSlot != (unsigned int)g_0000000141D38140)
        return &pTable->pSlots[nSlot];
    return &g_0000000141D38270;
}
'''
    yield 'inl',(H+B).replace('@G@',G).replace('@F@',F)
    L0='''    int nCapacity = pTable->nCapacity;
    if (nCapacity)
    {
        unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = sub_00000001407E73C0(pKey->pText, pKey->nLength, pKey->nLength) & nMask;
        @P@
        for (@I@;;)
        {
            int nValue = @V@;
            if (nValue < 0)
            {
                if (nValue != @D@)
                    break;
            }
            else if (sub_00000001407E6080(@O@->Get(nValue), *pKey))
            {
                if (nSlot != (unsigned int)g_0000000141D38140)
                    return @R@;
                break;
            }
            ++nProbe;
            nSlot = (nSlot + nProbe) & nMask;
        }
    }
    return &g_0000000141D38270;
}
'''
    P={'none':'','loc':'int* pSlots = pTable->pSlots;\n        const Pool_1407E7160* pPool = g_0000000141DE8030;\n        const int nDeleted = g_0000000141D38274;'}
    for p,i,v in itertools.product(P,('unsigned int nProbe = 0','int nProbe = 0'),range(4)):
        sl='pSlots' if p=='loc' else 'pTable->pSlots'
        V=[sl+'[nSlot]','*(int*)((char*)%s + (unsigned long long)nSlot * 4)'%sl,'*(%s + nSlot)'%sl,sl+'[(int)nSlot]'][v]
        R=['&'+sl+'[nSlot]','(int*)((char*)%s + (unsigned long long)nSlot * 4)'%sl,sl+' + nSlot','&'+sl+'[(int)nSlot]'][v]
        b=L0.replace('@P@',P[p]).replace('@I@',i).replace('@V@',V).replace('@R@',R).replace('@D@','nDeleted' if p=='loc' else 'g_0000000141D38274').replace('@O@','pPool' if p=='loc' else 'g_0000000141DE8030')
        yield p+i[:3]+str(v),(H+b).replace('@G@',G).replace('@F@','')
