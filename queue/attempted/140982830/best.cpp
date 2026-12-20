void sub_0000000140A15F10(void*,int,void*); // 0x0000000140A15F10
extern char g_0000000141D0C9E8[]; // 0x0000000141D0C9E8
void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0

// One slot of three pooled resources; leaving runs the shared empty destructor.
struct Slot_140982830
{
    void* pFirst;                           // 0x00: pool 0x11
    void* pSecond;                          // 0x08: pool 0x19
    void* pThird;                           // 0x10: pool 0x14
    void* p18;                              // 0x18
    int n20;                                // 0x20

    void Destroy();   // 0x000000014005F410
    // iblis: differs the shared empty destructor (an empty body folded to one address), called on each slot
};

struct Object_140982830
{
    void* pOwned;                           // 0x00
    char unk0x08[0x90 - 0x08];
    Slot_140982830 aSlots[6];               // 0x90

    ~Object_140982830();
};

// Destructor: hands every slot's resources back to their pools and clears the slot, then destroys the slots and
// the owned object.
// 0x0000000140982830
Object_140982830::~Object_140982830()
{
    for (int i = 0; i < 6; ++i)
    {
        Slot_140982830& tSlot = aSlots[i];
        if (tSlot.pFirst)
            sub_0000000140A15F10(g_0000000141D0C9E8, 0x11, tSlot.pFirst);
        if (tSlot.pSecond)
            sub_0000000140A15F10(g_0000000141D0C9E8, 0x19, tSlot.pSecond);
        if (tSlot.pThird)
            sub_0000000140A15F10(g_0000000141D0C9E8, 0x14, tSlot.pThird);
        tSlot.pFirst = nullptr;
        tSlot.pSecond = nullptr;
        tSlot.pThird = nullptr;
        tSlot.p18 = nullptr;
        tSlot.n20 = 0;
    }
    Slot_140982830* pSlot = aSlots + 6;
    for (int i = 6; i; --i)
        (--pSlot)->Destroy();
    if (pOwned)
        sub_000000014084CCB0(pOwned);
}
