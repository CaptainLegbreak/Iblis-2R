// 0x00000001410FB5F0  lane 2r-djd1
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Message_1411B2C00;
void sub_00000001411B2C00(Message_1411B2C00* pMessage);   // 0x00000001411B2C00

struct Object_1410FB5F0
{
    void* pVtbl;                            // 0x00
    char aMember08[0x30];                   // 0x08
    void* pData;                            // 0x38
    long long nCount;                       // 0x40
    long long nCapacity;                    // 0x48, negative while the storage is not owned
    char pad50[0x10];
    Tagged14005F1C0 tSlot;                  // 0x60
};

// 0x00000001410FB5F0
void sub_00000001410FB5F0(Object_1410FB5F0* pObject)
{
    sub_0000000140069E80_Object* pHeld = pObject->tSlot.bHeap
        ? (sub_0000000140069E80_Object*)(pObject->tSlot.nValue & ~1ull)
        : (sub_0000000140069E80_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&pObject->tSlot);
    }
    if (pObject->nCapacity >= 0)
    {
        void* pData = pObject->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    sub_00000001411B2C00((Message_1411B2C00*)pObject->aMember08);
}
