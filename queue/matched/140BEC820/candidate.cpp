struct Object_140BEC820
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

struct Owner_140BEC820
{
    void* pFirst;                           // 0x00
    char pad08[0x10 - 0x08];
    long long nFirstCapacity;               // 0x10, negative when the storage is not owned
    char pad18[0x28 - 0x18];
    void* pSecond;                          // 0x28
    char pad30[0x38 - 0x30];
    long long nSecondCapacity;              // 0x38
    char pad40[0x50 - 0x40];
    Tagged14005F1C0 tSlot;                  // 0x50
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// 0x0000000140BEC820
void sub_0000000140BEC820(Owner_140BEC820* pThis)
{
    Object_140BEC820* pObject;
    if (pThis->tSlot.bHeap)
        pObject = (Object_140BEC820*)(pThis->tSlot.nValue & ~1ull);
    else
        pObject = (Object_140BEC820*)&pThis->tSlot;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005EF70(&pThis->tSlot);
    }
    if (pThis->nSecondCapacity >= 0)
    {
        void* pMemory = pThis->pSecond;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    if (pThis->nFirstCapacity >= 0)
    {
        void* pMemory = pThis->pFirst;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
