struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
void sub_00000001407DBB70(void* pResource);   // 0x00000001407DBB70

// An owning pointer released through 0x1407DBB70.
struct Owned_14090FD70
{
    void* p;
    ~Owned_14090FD70()
    {
        if (p)
            sub_00000001407DBB70(p);
    }
};

struct Slot_14090FD70
{
    void* pA;                               // 0x00
    void* pB;                               // 0x08
    void* pC;                               // 0x10
    void* pD;                               // 0x18
    int nE;                                 // 0x20

    ~Slot_14090FD70();   // 0x0000000140063C80
};

struct Owner_14090FD70
{
    Owned_14090FD70 t00;                    // 0x00
    Owned_14090FD70 t08;                    // 0x08
    char pad10[0x90 - 0x10];
    Slot_14090FD70 aSlots[6];               // 0x90

    ~Owner_14090FD70();
};

// Destructor: releases each slot's three payloads and clears the slots; the members are destroyed after.
// 0x000000014090FD70
Owner_14090FD70::~Owner_14090FD70()
{
    for (int i = 0; i < 6; ++i)
    {
        if (aSlots[i].pA)
            sub_00000001409A3300(&g_0000000141C1D818, 0x11, aSlots[i].pA);
        if (aSlots[i].pB)
            sub_00000001409A3300(&g_0000000141C1D818, 0x19, aSlots[i].pB);
        if (aSlots[i].pC)
            sub_00000001409A3300(&g_0000000141C1D818, 0x14, aSlots[i].pC);
        aSlots[i].pA = nullptr;
        aSlots[i].pB = nullptr;
        aSlots[i].pC = nullptr;
        aSlots[i].pD = nullptr;
        aSlots[i].nE = 0;
    }
}
