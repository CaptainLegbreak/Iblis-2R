extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Object_14108F350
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

extern void* g_00000001416F66A0[];   // 0x00000001416F66A0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_00000001406B4820(void* p0);   // 0x00000001406B4820
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0

struct Member_14108F350
{
    const void* pVtbl;                      // 0x00
    char tA[0x10];                          // 0x08
    char tB[0x08];                          // 0x18
};

struct Owner_14108F350
{
    char pad00[0x08];
    void* pData;                            // 0x08
    char pad10[0x8];
    long long nCapacity;                    // 0x18
    char pad20[0x38 - 0x20];
    Tagged14005F1C0 tSlot;                  // 0x38
    char pad40[0x60 - 0x40];
    Member_14108F350 tMember;               // 0x60
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// 0x000000014108F350
void sub_000000014108F350(Owner_14108F350* pThis)
{
    pThis->tMember.pVtbl = (const char*)g_00000001416F66A0;
    sub_00000001406B4820(pThis->tMember.tB);
    sub_0000000140A02FE0(pThis->tMember.tA);
    pThis->tMember.pVtbl = g_000000014167F0C8;
    _ReadWriteBarrier();
    Object_14108F350* pObject;
    if (*(unsigned char*)&pThis->tSlot & 1)
        pObject = (Object_14108F350*)(pThis->tSlot.nValue & ~1ull);
    else
        pObject = (Object_14108F350*)&pThis->tSlot;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005EF70(&pThis->tSlot);
    }
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
