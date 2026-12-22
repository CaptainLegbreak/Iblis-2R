struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner
{
    char pad0[0x10];
    char aBody[0x40 - 0x10];     // 0x10
    void* pFirst;                // 0x40
    void* pSecond;               // 0x48
    void* pThird;                // 0x50
    char pad58[0x70 - 0x58];
};

void sub_00000001401B1CB0(Owner* pFirst, Owner* pLast);   // 0x00000001401B1CB0
void sub_00000001408F8C90(Owner* self);   // 0x00000001408F8C90
void sub_00000001408F7D90(void* pMember);   // 0x00000001408F7D90
// iblis: differs the member pointer is passed in rcx here (the unit that declares void() inlines no call argument)
void sub_000000014094F860(void* pMember);   // 0x000000014094F860
// iblis: differs the member pointer is passed in rcx here (the unit that declares void() inlines no call argument)
struct Object_000000014054B4E0;
void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0

// An element plus an owned array of further elements.
struct Owner_1401B00A0
{
    void* p00;                          // 0x00
    Owner tElement;         // 0x08
    Owner* pItems;          // 0x78
    unsigned long long nCount;          // 0x80
    long long nCapacity;                // 0x88, negative: storage not owned
};

// Destroys the owned elements, frees their storage, then destroys the embedded element.
// 0x00000001401B00A0
void sub_00000001401B00A0(Owner_1401B00A0* pOwner)
{
    sub_00000001401B1CB0(pOwner->pItems, pOwner->pItems + pOwner->nCount);
    if (pOwner->nCapacity >= 0)
    {
        void* pMemory = pOwner->pItems;
        sub_0000000140BB4BD0()->Free(pMemory);
        pOwner->pItems = nullptr;
    }
    Owner* pElement = &pOwner->tElement;
    sub_00000001408F8C90(pElement);
    if (pElement->pThird)
        sub_00000001408F7D90(pElement->pThird);
    if (pElement->pSecond)
        sub_000000014094F860(pElement->pSecond);
    if (pElement->pFirst)
        sub_000000014094F860(pElement->pFirst);
    sub_000000014054B4E0((Object_000000014054B4E0*)pElement->aBody);
}
