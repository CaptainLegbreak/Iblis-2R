// Ported by tools/clone_port.py from the verified 0x0000000140EF8030 (sub_0000000140EF8030): the same code once relocations are masked.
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

struct SetIterator_0000000140EE9210
{
    Set_0000000140EE9210* pSet;   // 0x00
    unsigned int nHeader;   // 0x08, inline array of visited slots
    unsigned int nPad; void* pHeap; void* apStorage[0x20];
    void* pContext;   // 0x118
    void (*pfnCallback)(void* pContext, void* pArg);   // 0x120
    unsigned int nIndex;   // 0x128
    unsigned int nEnd;   // 0x12C
};


void sub_00000001407F3920(SmallArray_00000001407ECC80* pArray, unsigned int nCount);   // 0x00000001407F3920
// iblis: differs it is SmallArray_1407F3920's member resize, called here on the array with the new count
bool sub_0000000140EF97E0(SetIterator_0000000140EE9210* pIt);   // 0x0000000140EF97E0
// non-original: the barriers keep the iterator stores in the original order
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// Runs every entry's callback (from the set iterator) with pArg.
// 0x0000000140EF9510
void sub_0000000140EF9510(Set_0000000140EE9210* pSet, void* pArg)
{
    if (pSet->nCount == 0)
        return;
    SetIterator_0000000140EE9210 it;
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
    while (sub_0000000140EF97E0(&it))
        it.pfnCallback(it.pContext, pArg);
    sub_00000001407ECC80((SmallArray_00000001407ECC80*)&it.nHeader);
}
