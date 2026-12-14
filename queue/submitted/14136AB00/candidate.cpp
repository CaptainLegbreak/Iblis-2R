struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IOwned_000000014136AB00
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    IOwned_000000014136AB00* Get()
    {
        return bHeap ? (IOwned_000000014136AB00*)(nValue & ~1ull) : (IOwned_000000014136AB00*)this;
    }
};
void sub_000000014005F1C0(Tagged14005F1C0* pSlot);   // 0x000000014005F1C0

// A blz array: frees its storage when it owns it (capacity not negative).
struct Array_000000014136AB00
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
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_000000014136AB00
{
    const void* pVtbl;                      // 0x00
    Array_000000014136AB00 tFirst;          // 0x08
    Array_000000014136AB00 tOptional;       // 0x30
    bool bHasOptional;                      // 0x58
    char _pad59[0x07];
    Tagged14005F1C0 tSlot;        // 0x60
};

// Destructor body: destroys the slot's object, the optional array (then marks it empty) and the first array.
// 0x000000014136AB00
void sub_000000014136AB00(Object_000000014136AB00* pThis)
{
    if (IOwned_000000014136AB00* pOwned = pThis->tSlot.Get())
    {
        pOwned->Destroy(0);
        sub_000000014005F1C0(&pThis->tSlot);
    }
    if (pThis->bHasOptional)
        pThis->tOptional.Release();
    pThis->bHasOptional = false;
    pThis->tFirst.Release();
}
