extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Object_141113750
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_00000001417E3BB0[];   // 0x00000001417E3BB0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140724520(void* p0);   // 0x0000000140724520
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

struct Member_141113750
{
    const void* pVtbl;                      // 0x00
    char tA[0x10];                          // 0x08
    char tB[0x08];                          // 0x18
};

struct Owner_141113750
{
    char pad00[0x08];
    void* pData;                            // 0x08
    char pad10[0x8];
    long long nCapacity;                    // 0x18
    char pad20[0x38 - 0x20];
    Tagged14005F1C0 tSlot;                  // 0x38
    char pad40[0x60 - 0x40];
    Member_141113750 tMember;               // 0x60
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// 0x0000000141113750
void sub_0000000141113750(Owner_141113750* pThis)
{
    pThis->tMember.pVtbl = g_00000001417E3BB0;
    sub_0000000140724520(pThis->tMember.tB);
    sub_0000000140A7CCF0(pThis->tMember.tA);
    pThis->tMember.pVtbl = g_000000014176C5F0;
    _ReadWriteBarrier();
    Object_141113750* pObject;
    if (*(unsigned char*)&pThis->tSlot & 1)
        pObject = (Object_141113750*)(pThis->tSlot.nValue & ~1ull);
    else
        pObject = (Object_141113750*)&pThis->tSlot;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(&pThis->tSlot);
    }
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
