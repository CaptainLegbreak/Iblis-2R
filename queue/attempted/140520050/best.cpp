struct Slot_140520050
{
    unsigned char aUnknown000[0x58];
    int nState;                     // 0x58
    unsigned char aUnknown05C[0xDC];
    void* pResource;                // 0x138
    unsigned char aUnknown140[0x48];
};

struct Manager_140520050
{
    unsigned char aUnknown0000[0x3520];
    Slot_140520050 aSlots[2];       // 0x3520
};

char* sub_000000014085BA30();   // 0x000000014085BA30
void sub_00000001408FBE50(Manager_140520050* pManager, Slot_140520050* pSlot, bool bLoad);   // 0x00000001408FBE50
extern bool g_0000000141EDE583;   // 0x0000000141EDE583

// Returns the resource of the active slot (the second one while the flag is set), loading it first if needed.
// 0x0000000140520050
void* sub_0000000140520050()
{
    int nSlot = g_0000000141EDE583 != 0;
    Manager_140520050* pManager = (Manager_140520050*)(sub_000000014085BA30() + 0x2DD8);
    Slot_140520050* pSlot = nullptr;
    switch (nSlot)
    {
    case 0: pSlot = &pManager->aSlots[0]; break;
    case 1: pSlot = &pManager->aSlots[1]; break;
    }
    void* pResource = pSlot->pResource;
    if (!pResource)
    {
        pSlot->nState = 9;
        sub_00000001408FBE50(pManager, pSlot, true);
        pResource = pSlot->pResource;
    }
    return pResource;
}
