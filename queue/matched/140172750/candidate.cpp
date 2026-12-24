struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner
{
    char pad0[0x10];
    char aBody[0x40 - 0x10];     // 0x10
    void* pFirst;                // 0x40
    void* pSecond;               // 0x48
    void* pThird;                // 0x50
    char pad58[0x70 - 0x58];
};

void sub_0000000140174360(Owner* pFirst, Owner* pLast);   // 0x0000000140174360
void sub_00000001408878A0(Owner* self);   // 0x00000001408878A0
void sub_00000001408869A0(void* pMember);   // 0x00000001408869A0
// iblis: differs the member pointer is passed in rcx here (the unit that declares void() inlines no call argument)
void sub_00000001408DDF30(void* pMember);   // 0x00000001408DDF30
// iblis: differs the member pointer is passed in rcx here (the unit that declares void() inlines no call argument)
struct Object_00000001404DCC80;
void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80

// An element plus an owned array of further elements.
struct Owner_140172750
{
    void* p00;                          // 0x00
    Owner tElement;         // 0x08
    Owner* pItems;          // 0x78
    unsigned long long nCount;          // 0x80
    long long nCapacity;                // 0x88, negative: storage not owned
};

// Destroys the owned elements, frees their storage, then destroys the embedded element.
// 0x0000000140172750
void sub_0000000140172750(Owner_140172750* pOwner)
{
    sub_0000000140174360(pOwner->pItems, pOwner->pItems + pOwner->nCount);
    if (pOwner->nCapacity >= 0)
    {
        void* pMemory = pOwner->pItems;
        sub_0000000140B3AC60()->Free(pMemory);
        pOwner->pItems = nullptr;
    }
    Owner* pElement = &pOwner->tElement;
    sub_00000001408878A0(pElement);
    if (pElement->pThird)
        sub_00000001408869A0(pElement->pThird);
    if (pElement->pSecond)
        sub_00000001408DDF30(pElement->pSecond);
    if (pElement->pFirst)
        sub_00000001408DDF30(pElement->pFirst);
    sub_00000001404DCC80((Object_00000001404DCC80*)pElement->aBody);
}
