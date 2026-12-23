// Empties the small-buffer array: zeroes the size and, when the storage is on the heap, frees it through the
// installed free hook (or the default free) and switches back to the inline buffer.

typedef void (*Free_00000001407ECC80)(void* pMemory, int nFlags);
extern Free_00000001407ECC80 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct SmallArray_00000001407ECC80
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
        // non-original form check: the mask test reproduces both 0x1407ECC80 itself and this inlined copy
        if (nBits & 0x80000000)
            return pHeap;
        return reinterpret_cast<void*>((reinterpret_cast<unsigned long long>(this) + 0xF) & ~7ull);
    }
};

// 0x00000001407ECC80
inline void sub_00000001407ECC80(SmallArray_00000001407ECC80* pArray)
{
    pArray->nBits &= 0x80000000;
    if (pArray->IsHeap())
    {
        void* pData = pArray->Data();
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
        pArray->nBits &= 0x7FFFFFFF;
    }
    if (pArray->IsHeap())
        pArray->nHeapCapacity = 0;
}

struct Set_0000000140EE9210
{
    char _pad0[8];
    unsigned int nCount;   // 0x08
    char _pad1[8];
    unsigned int nCapacity;   // 0x14
};

struct SetIterator_0000000140EF8030
{
    Set_0000000140EE9210* pSet;   // 0x00
    unsigned int nHeader;   // 0x08, inline array of visited slots
    unsigned int nPad; void* pHeap; void* apStorage[0x20];
    void* pContext;   // 0x118
    void (*pfnCallback)(void* pContext, void* pArg);   // 0x120
    unsigned int nIndex;   // 0x128
    unsigned int nEnd;   // 0x12C
};

// iblis: differs placeholder prototypes for the iterator helpers
void sub_00000001407F3920(SmallArray_00000001407ECC80* pArray, unsigned int nCount);   // 0x00000001407F3920
// iblis: differs called on the iterator's inline array as a free function, as in the verified 0x140EF8030; its member form returns a bool nobody reads here
bool sub_0000000140EF7C60(SetIterator_0000000140EF8030* pIt);   // 0x0000000140EF7C60
// non-original: the barriers keep the iterator stores in the original order
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct Stage_140EF7860
{
    char _pad0[0x10];
    int nWeight;   // 0x10
};

struct Event_140EF7860
{
    void* p00;
    Set_0000000140EE9210* pSet;   // 0x08
};

struct Owner_140EF7860
{
    char _pad0[0x60];
    unsigned int nStages;   // 0x60
    char _pad64[0xB0 - 0x64];
    Event_140EF7860 tEvent;   // 0xB0
    char _padC0[0xC8 - 0xC0];
    Stage_140EF7860* pCurrent;   // 0xC8
    unsigned int nTotal;   // 0xD0

    Stage_140EF7860** Stages() { return (Stage_140EF7860**)(((unsigned long long)this + 0x6B) & ~7ull); }
    bool sub_0000000140EF7860();
};

// Walks the stages in order: makes each one current, skips the empty ones, runs every listener's callback with the event, and adds the stage's weight to the total.
// 0x0000000140EF7860
bool Owner_140EF7860::sub_0000000140EF7860()
{
    for (unsigned int i = 0; i < nStages; ++i)
    {
        Stage_140EF7860* pStage = Stages()[i];
        if (!pStage)
            continue;
        pCurrent = pStage;
        const int nWeight = pStage->nWeight;
        Set_0000000140EE9210* pSet = tEvent.pSet;
        if (pSet->nCount != 0)
        {
            SetIterator_0000000140EF8030 it;
            it.pSet = pSet;
            it.nHeader = 0;
            it.pContext = 0;
            it.pfnCallback = 0;
            it.nIndex = 0;
            _ReadWriteBarrier();
            it.nEnd = pSet->nCapacity;
            _ReadWriteBarrier();
            if (pSet->nCount > 0x10)
                sub_00000001407F3920((SmallArray_00000001407ECC80*)&it.nHeader, pSet->nCount);
            while (sub_0000000140EF7C60(&it))
                it.pfnCallback(it.pContext, &tEvent);
            sub_00000001407ECC80((SmallArray_00000001407ECC80*)&it.nHeader);
        }
        nTotal += nWeight;
    }
    return true;
}
