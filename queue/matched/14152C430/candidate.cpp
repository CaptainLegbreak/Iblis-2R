extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_0000000141821B10[];   // 0x0000000141821B10
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct D2Object14152C430Strc
{
    const void* pVTable;                // 0x00
    void* pData;                        // 0x08
    long long nSize;                    // 0x10
    long long nCapacity;                // 0x18 (top bit: storage not owned)
};

// Destructor: frees the owned buffer between the derived and base vtable stores.
// The vtable stores are volatile stores of marked globals because match.py cannot mark a vftable; the barrier
// keeps the capacity test after the derived vtable store, where the constructor-order destructor has it.
// 0x000000014152C430
void sub_000000014152C430(D2Object14152C430Strc* pObject)
{
    *(const void* volatile*)&pObject->pVTable = (const void*)g_0000000141821B10;
    _ReadWriteBarrier();
    if (pObject->nCapacity >= 0)
    {
        void* pData = pObject->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    *(const void* volatile*)&pObject->pVTable = (const void*)((char*)g_000000014176C5F0);
}
