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
};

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

// iblis: differs placeholder prototypes for the iterator helpers
void sub_0000000140782800(SmallArray_000000014077BB60* pArray, unsigned int nCount);   // 0x0000000140782800
bool sub_0000000140E67FD0(SetIterator_0000000140E64EE0* pIt);   // 0x0000000140E67FD0
void sub_000000014077BB60(SmallArray_000000014077BB60* pArray);   // 0x000000014077BB60
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// 0x0000000140E64EE0
void sub_0000000140E64EE0(Set_0000000140E64EE0* pSet, void* pArg)
{
    if (pSet->nCount == 0)
        return;
    SetIterator_0000000140E64EE0 it;
    it.pSet = pSet;
    it.nHeader = 0;
    it.pContext = 0;
    it.pfnCallback = 0;
    it.nIndex = 0;
    it.nEnd = pSet->nCapacity;
    _ReadWriteBarrier();
    if (pSet->nCount > 0x10)
        sub_0000000140782800((SmallArray_000000014077BB60*)&it.nHeader, pSet->nCount);
    while (sub_0000000140E67FD0(&it))
        it.pfnCallback(it.pContext, pArg);
    sub_000000014077BB60((SmallArray_000000014077BB60*)&it.nHeader);
}
