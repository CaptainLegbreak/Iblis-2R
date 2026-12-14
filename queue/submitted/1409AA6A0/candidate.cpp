// Hands the four resources at 0x190, 0xE0, 0x2F0 and 0x240 of the owner, with the one at 0x390, to the
// interface at pContext->0x10 (virtual slot 0x110: first 0, count 0, then 4 and the array).
struct Interface_1409AA6A0
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Bind(void* pTarget, int nFirst, int nUnknown, int nCount, void** ppResources) = 0;   // 0x110
};

struct Context_1409AA6A0
{
    char aUnk00[0x10];
    Interface_1409AA6A0* pInterface;        // 0x10
};

struct Owner_1409AA6A0
{
    char aUnk000[0xE0];
    void* pResourceE0;                      // 0x0E0
    char aUnk0E8[0x190 - 0x0E8];
    void* pResource190;                     // 0x190
    char aUnk198[0x240 - 0x198];
    void* pResource240;                     // 0x240
    char aUnk248[0x2F0 - 0x248];
    void* pResource2F0;                     // 0x2F0
    char aUnk2F8[0x390 - 0x2F8];
    void* pTarget;                          // 0x390
};

// 0x00000001409AA6A0
void sub_00000001409AA6A0(Owner_1409AA6A0* pOwner, Context_1409AA6A0* pContext)
{
    void* aResources[4] = { pOwner->pResource190, pOwner->pResourceE0, pOwner->pResource2F0, pOwner->pResource240 };
    pContext->pInterface->Bind(pOwner->pTarget, 0, 0, 4, aResources);
}
