// Ported by tools/clone_port.py from the verified 0x0000000140E73D00 (sub_0000000140E73D00): the same code once relocations are masked.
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

struct SetIterator_0000000140E64EE0
{
    Set_0000000140E64EE0* pSet;   // 0x00
    unsigned int nHeader;   // 0x08, inline array of visited slots
    unsigned int nPad; void* pHeap; void* apStorage[0x20];
    void* pContext;   // 0x118
    void (*pfnCallback)(void* pContext, void* pArg);   // 0x120
    unsigned int nIndex;   // 0x128
    unsigned int nEnd;   // 0x12C
};


void sub_0000000140782800(SmallArray_000000014077BB60* pArray, unsigned int nCount);   // 0x0000000140782800
// iblis: differs it is SmallArray_140782800's member resize, called here on the array with the new count
bool sub_0000000140E754B0(SetIterator_0000000140E64EE0* pIt);   // 0x0000000140E754B0
// non-original: the barriers keep the iterator stores in the original order
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// Runs every entry's callback (from the set iterator) with pArg.
// 0x0000000140E751E0
void sub_0000000140E751E0(Set_0000000140E64EE0* pSet, void* pArg)
{
    if (pSet->nCount == 0)
        return;
    SetIterator_0000000140E64EE0 it;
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
    while (sub_0000000140E754B0(&it))
        it.pfnCallback(it.pContext, pArg);
    sub_000000014077BB60((SmallArray_000000014077BB60*)&it.nHeader);
}
