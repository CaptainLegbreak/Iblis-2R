// 0x00000001410FB660  lane 2r-djd1
// Destructor body: destroys the object held in the small-buffer slot at +0x68 (inline, or on the heap when the
// slot's low bit is set) and releases the slot, frees the array storage at +0x40 when owned, then destroys the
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
struct Owner_1411B33E0
{
    ~Owner_1411B33E0();   // 0x00000001411B33E0
};

struct Object_1410FB660
{
    void* pVtbl;                            // 0x00
    char aMember08[0x38];                   // 0x08
    void* pData;                            // 0x40
    long long nCount;                       // 0x48
    long long nCapacity;                    // 0x50, negative while the storage is not owned
    char pad58[0x10];
    Tagged14005F1C0 tSlot;                  // 0x68
};

// 0x00000001410FB660
void sub_00000001410FB660(Object_1410FB660* pObject)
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
    ((Owner_1411B33E0*)(pObject->aMember08))->~Owner_1411B33E0();
}
