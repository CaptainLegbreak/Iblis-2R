struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8
void sub_000000014084CCB0(void* pResource);   // 0x000000014084CCB0

// An owning pointer released through 0x14084CCB0.
struct Owned_140982910
{
    void* p;
    ~Owned_140982910()
    {
        if (p)
            sub_000000014084CCB0(p);
    }
};

struct Slot_140982910
{
    void* pA;                               // 0x00
    void* pB;                               // 0x08
    void* pC;                               // 0x10
    void* pD;                               // 0x18
    int nE;                                 // 0x20

    ~Slot_140982910();   // 0x000000014005F410
};

struct Owner_140982910
{
    Owned_140982910 t00;                    // 0x00
    Owned_140982910 t08;                    // 0x08
    char pad10[0x90 - 0x10];
    Slot_140982910 aSlots[6];               // 0x90

    ~Owner_140982910();
};

// Destructor: releases each slot's three payloads and clears the slots; the members are destroyed after.
// 0x0000000140982910
Owner_140982910::~Owner_140982910()
{
    for (int i = 0; i < 6; ++i)
    {
        if (aSlots[i].pA)
            sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x11, aSlots[i].pA);
        if (aSlots[i].pB)
            sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x19, aSlots[i].pB);
        if (aSlots[i].pC)
            sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x14, aSlots[i].pC);
        aSlots[i].pA = nullptr;
        aSlots[i].pB = nullptr;
        aSlots[i].pC = nullptr;
        aSlots[i].pD = nullptr;
        aSlots[i].nE = 0;
    }
}
