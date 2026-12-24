import itertools,sys; sys.path.insert(0,'/root/s/tx'); import lib,i5
def gen():
    V='14078E9D0'
    T='''struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
SharedRef_00000001405A5060* sub_0000000140773C90(SharedRef_00000001405A5060* pOut, const char* pFormat, ...);   // 0x0000000140773C90
int sub_000000014078D0A0(void* thread);   // 0x000000014078D0A0

// A thread the program knows about.
struct Slot_14078D650
{
    unsigned long long a;                   // 0x00
    unsigned long long b;                   // 0x08: the thread
    unsigned long long c;                   // 0x10
};
extern Slot_14078D650* g_0000000141D3AFD0;   // 0x0000000141D3AFD0
extern unsigned int g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the number of no slot, compared with slots

// The processors a thread may use, a few of them in place.
struct Mask_@
{
    unsigned int nCount;                    // 0x00: the top bit says that the words are elsewhere
    unsigned int nPad;                      // 0x04
    union
    {
        unsigned int aNear[4];              // 0x08
        const unsigned int* pFar;
    };

    __forceinline unsigned int Count() const { return nCount & 0x7FFFFFFF; }
    __forceinline const unsigned int* Words() const
    {
        return (int)nCount < 0 ? pFar : (const unsigned int*)(((unsigned long long)&aNear[0] + 3) & ~3ull);
    }
    __forceinline unsigned int Word(unsigned int n) const { return n < Count() ? Words()[n] : 0; }
    __forceinline unsigned long long Low64() const { return @LOW@; }
};
struct Worker_@
{
    unsigned char pad00[0x10];
    unsigned int nThread;                   // 0x10
    int nPriority;                          // 0x14
    unsigned char pad18[8];
    Mask_@ tMask;                   // 0x20
};
struct Pool_@
{
    unsigned char pad00[0x18];
    Worker_@** ppWorkers;           // 0x18
    unsigned int nWorkers;                  // 0x20
};

// Adds a line on each worker of a pool: the processors it may use, and its priority as a letter.
// 0x000000014078E9D0
void sub_000000014078E9D0(const Pool_@* pPool, Ref_@* pText)
{
    @LOOP@
    {
        const Worker_@* pWorker = pPool->ppWorkers[i];
        if (!pWorker)
            continue;
        int nPriority = pWorker->nPriority;
        if (pWorker->nThread != g_0000000141C48F60)
            nPriority = sub_000000014078D0A0((void*)g_0000000141D3AFD0[pWorker->nThread].b);
        {
            Ref_@ tMask;
            Append_@(*pText, *reinterpret_cast<const Ref_@*>(sub_0000000140773C90(reinterpret_cast<SharedRef_00000001405A5060*>(&tMask), "[%llX", pWorker->tMask.Low64())));
        }
        switch (nPriority)
        {
        case 0: pText->sub_0000000140773F70(" b] ", 4); break;
        case 1: pText->sub_0000000140773F70(" B] ", 4); break;
        case 2: pText->sub_0000000140773F70(" N] ", 4); break;
        case 3: pText->sub_0000000140773F70(" H] ", 4); break;
        case 4: pText->sub_0000000140773F70(" C] ", 4); break;
        }
    }
}
'''
    APP='''// Adds a text to another.
__forceinline void Append_@(Ref_@& tTo, const Ref_@& tFrom)
{
    const Name_@* pName = static_cast<const Name_@*>(tFrom.p);
    if (HasText_@(pName))
    {
        unsigned int nLength = pName->nLength & 0x3FFFFFFF;
        const char* pText = pName->aText;
        if (pName->nLength < 0)
            pText = *(const char* const*)pText;
        tTo.sub_0000000140773F70(pText, nLength);
    }
}
'''
    LOW=['Word(0) | (unsigned long long)Word(1) << 32','(unsigned long long)Word(1) << 32 | Word(0)','(unsigned long long)Word(0) | ((unsigned long long)Word(1) << 32)']
    LOOP=['for (unsigned int i = 0; i < pPool->nWorkers; ++i)','const unsigned int nWorkers = pPool->nWorkers;\n    for (unsigned int i = 0; i < nWorkers; ++i)']
    for bh,(li,l),(oi,o),d,std in itertools.product((0,1),enumerate(LOW),enumerate(LOOP),(0,1),(0,1)):
        s=lib.base(V,bh,std); i=s.index('struct Node_'); s=s[:i].replace('__forceinline Ref_%s() : p(nullptr) {}'%V,'__forceinline Ref_%s() {}'%V)
        if d: s=i5.two(s,V).replace(i5.OLDD,i5.NEWD)
        yield '%d%d%d%d%d'%(bh,li,oi,d,std),(s+APP+T.replace('@LOW@',l).replace('@LOOP@',o)).replace('@',V)
