// 0x0000000141077150  lane 2r-djd1
// Destructor body: destroys the object held in the small-buffer slot at +0x60 (inline, or on the heap when the
// slot's low bit is set) and releases the slot, frees the array storage at +0x38 when owned, then destroys the
// member at +0x08.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Message_14112E540;
void sub_000000014112E540(Message_14112E540* pMessage);   // 0x000000014112E540

struct Object_141077150
{
    void* pVtbl;                            // 0x00
    char aMember08[0x30];                   // 0x08
    void* pData;                            // 0x38
    long long nCount;                       // 0x40
    long long nCapacity;                    // 0x48, negative while the storage is not owned
    char pad50[0x10];
    Tagged14005F1C0 tSlot;                  // 0x60
};

// 0x0000000141077150
void sub_0000000141077150(Object_141077150* pObject)
{
    sub_0000000140064930_Object* pHeld = pObject->tSlot.bHeap
        ? (sub_0000000140064930_Object*)(pObject->tSlot.nValue & ~1ull)
        : (sub_0000000140064930_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pObject->tSlot);
    }
    if (pObject->nCapacity >= 0)
    {
        void* pData = pObject->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    sub_000000014112E540((Message_14112E540*)pObject->aMember08);
}
