// Destructor: frees the array's buffer when the array owns it, then drops the shared reference (destroying the
// object on the last use and freeing the control block on the last weak reference).
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedDecrement)

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_14064D9E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Array_14064D9E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
};

struct Object_14064D9E0
{
    void* pObject;                          // 0x00
    RefCount_14064D9E0* pRep;               // 0x08
    Array_14064D9E0 tArray;                 // 0x10
};

// 0x000000014064D9E0
void sub_000000014064D9E0(Object_14064D9E0* pThis)
{
    if (!pThis->tArray.bInline)
    {
        void* pMemory = pThis->tArray.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }

    RefCount_14064D9E0* pRep = pThis->pRep;
    if (pRep)
    {
        if (_InterlockedDecrement(&pRep->nUses) == 0)
        {
            pRep->Destroy();
            if (_InterlockedDecrement(&pRep->nWeaks) == 0)
                pRep->DeleteThis();
        }
    }
}
