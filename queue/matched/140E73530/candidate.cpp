// Empties the small-buffer array: zeroes the size and, when the storage is on the heap, frees it through the
// installed free hook (or the default free) and switches back to the inline buffer.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct SmallArray_000000014077BB60
{
    unsigned int nBits;   // bits 0-30: size, bit 31: storage is on the heap
    union
    {
        struct
        {
            void* pHeap;               // 0x08
            int nHeapCapacity;         // 0x10
        };
        long long aInline[1];          // 0x08
    };

    bool IsHeap() const
    {
        return static_cast<unsigned char>(nBits >> 31) != 0;
    }

    void* Data()
    {
        // non-original form check: the mask test reproduces both 0x14077BB60 itself and this inlined copy
        if (nBits & 0x80000000)
            return pHeap;
        return reinterpret_cast<void*>((reinterpret_cast<unsigned long long>(this) + 0xF) & ~7ull);
    }
};

// 0x000000014077BB60
inline void sub_000000014077BB60(SmallArray_000000014077BB60* pArray)
{
    pArray->nBits &= 0x80000000;
    if (pArray->IsHeap())
    {
        void* pData = pArray->Data();
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
        pArray->nBits &= 0x7FFFFFFF;
    }
    if (pArray->IsHeap())
        pArray->nHeapCapacity = 0;
}

struct Set_0000000140E64EE0
{
    char _pad0[8];
    unsigned int nCount;   // 0x08
    char _pad1[8];
    unsigned int nCapacity;   // 0x14
};

struct Iterator_140E73930
{
    bool sub_0000000140E73930();   // 0x0000000140E73930
    Set_0000000140E64EE0* pSet;   // 0x00
    unsigned int nHeader;   // 0x08, inline array of visited slots
    unsigned int nPad; void* pHeap; void* apStorage[0x20];
    void* pContext;   // 0x118
    void (*pfnCallback)(void* pContext, void* pArg);   // 0x120
    unsigned int nIndex;   // 0x128
    unsigned int nEnd;   // 0x12C
};

// iblis: differs placeholder prototypes for the iterator helpers
void sub_0000000140782800(SmallArray_000000014077BB60* pArray, unsigned int nCount);   // 0x0000000140782800
// iblis: differs called on the iterator's inline array as a free function, as in the verified 0x140E73D00; its member form returns a bool nobody reads here
// non-original: the barriers keep the iterator stores in the original order
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct Stage_140E73530
{
    char _pad0[0x10];
    int nWeight;   // 0x10
};

struct Event_140E73530
{
    void* p00;
    Set_0000000140E64EE0* pSet;   // 0x08
};

struct Owner_140E73530
{
    char _pad0[0x60];
    unsigned int nStages;   // 0x60
    char _pad64[0xB0 - 0x64];
    Event_140E73530 tEvent;   // 0xB0
    char _padC0[0xC8 - 0xC0];
    Stage_140E73530* pCurrent;   // 0xC8
    unsigned int nTotal;   // 0xD0

    Stage_140E73530** Stages() { return (Stage_140E73530**)(((unsigned long long)this + 0x6B) & ~7ull); }
    bool sub_0000000140E73530();
};

// Walks the stages in order: makes each one current, skips the empty ones, runs every listener's callback with the event, and adds the stage's weight to the total.
// 0x0000000140E73530
bool Owner_140E73530::sub_0000000140E73530()
{
    for (unsigned int i = 0; i < nStages; ++i)
    {
        Stage_140E73530* pStage = Stages()[i];
        if (!pStage)
            continue;
        pCurrent = pStage;
        const int nWeight = pStage->nWeight;
        Set_0000000140E64EE0* pSet = tEvent.pSet;
        if (pSet->nCount != 0)
        {
            Iterator_140E73930 it;
            it.pSet = pSet;
            it.nHeader = 0;
            it.pContext = 0;
            it.pfnCallback = 0;
            it.nIndex = 0;
            _ReadWriteBarrier();
            it.nEnd = pSet->nCapacity;
            _ReadWriteBarrier();
            if (pSet->nCount > 0x10)
                sub_0000000140782800((SmallArray_000000014077BB60*)&it.nHeader, pSet->nCount);
            while ((&it)->sub_0000000140E73930())
                it.pfnCallback(it.pContext, &tEvent);
            sub_000000014077BB60((SmallArray_000000014077BB60*)&it.nHeader);
        }
        nTotal += nWeight;
    }
    return true;
}
