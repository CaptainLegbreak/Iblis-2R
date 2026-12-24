struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IOwned_00000001412DC140
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    IOwned_00000001412DC140* Get()
    {
        return bHeap ? (IOwned_00000001412DC140*)(nValue & ~1ull) : (IOwned_00000001412DC140*)this;
    }
};
void sub_000000014005EF70(Tagged14005F1C0* pSlot);   // 0x000000014005EF70

// A blz array: frees its storage when it owns it (capacity not negative).
struct Array_00000001412DC140
{
    void* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char _unk18[0x10];

    __forceinline void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_00000001412DC140
{
    const void* pVtbl;                      // 0x00
    Array_00000001412DC140 tFirst;          // 0x08
    Array_00000001412DC140 tOptional;       // 0x30
    bool bHasOptional;                      // 0x58
    char _pad59[0x07];
    Tagged14005F1C0 tSlot;        // 0x60
};

// Destructor body: destroys the slot's object, the optional array (then marks it empty) and the first array.
// 0x00000001412DC140
void sub_00000001412DC140(Object_00000001412DC140* pThis)
{
    if (IOwned_00000001412DC140* pOwned = pThis->tSlot.Get())
    {
        pOwned->Destroy(0);
        sub_000000014005EF70(&pThis->tSlot);
    }
    if (pThis->bHasOptional)
        pThis->tOptional.Release();
    pThis->bHasOptional = false;
    pThis->tFirst.Release();
}
