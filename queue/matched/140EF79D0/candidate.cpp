// Ported by tools/clone_port.py from the verified 0x0000000140EF9470 (sub_0000000140EF9470): the same code once relocations are masked.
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
};

struct Set_0000000140EE9210
{
    char _pad0[8];
    unsigned int nCount;   // 0x08
    char _pad1[8];
    unsigned int nCapacity;   // 0x14
};

struct SetIterator_0000000140EF9470
{
    Set_0000000140EE9210* pSet;   // 0x00
    unsigned int nHeader;   // 0x08, inline array of visited slots
    unsigned int nPad; void* pHeap; void* apStorage[0x20];
    void* pContext;   // 0x118
    void (*pfnCallback)(void* pContext, void* pArg);   // 0x120
    unsigned int nIndex;   // 0x128
    unsigned int nEnd;   // 0x12C
};

struct Owner_0000000140EF9470
{
    char _pad0[0x60];
    void* pArg;   // 0x60
    Set_0000000140EE9210 tSet;   // 0x68
};

void sub_00000001407F3920(SmallArray_00000001407ECC80* pArray, unsigned int nCount);   // 0x00000001407F3920
bool sub_0000000140EF7A70(SetIterator_0000000140EF9470* pIt);   // 0x0000000140EF7A70
void sub_00000001407ECC80(SmallArray_00000001407ECC80* pArray);   // 0x00000001407ECC80
// non-original: the barriers keep the iterator stores in the original order
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// 0x0000000140EF79D0
bool sub_0000000140EF79D0(Owner_0000000140EF9470* pOwner)
{
    Set_0000000140EE9210* pSet = &pOwner->tSet;
    void* pArg = pOwner->pArg;
    if (pSet->nCount == 0)
        return true;
    SetIterator_0000000140EF9470 it;
    it.pSet = pSet;
    _ReadWriteBarrier();
    it.nHeader = 0;
    it.pContext = 0;
    it.pfnCallback = 0;
    it.nIndex = 0;
    _ReadWriteBarrier();
    it.nEnd = pSet->nCapacity;
    _ReadWriteBarrier();
    if (it.pSet->nCount > 0x10)
        sub_00000001407F3920((SmallArray_00000001407ECC80*)&it.nHeader, it.pSet->nCount);
    while (sub_0000000140EF7A70(&it))
        it.pfnCallback(it.pContext, pArg);
    sub_00000001407ECC80((SmallArray_00000001407ECC80*)&it.nHeader);
    return true;
}
