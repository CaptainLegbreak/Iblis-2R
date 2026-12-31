struct Slot_1404B1D20
{
    unsigned char aUnknown000[0x58];
    int nState;                     // 0x58
    unsigned char aUnknown05C[0xDC];
    void* pResource;                // 0x138
    unsigned char aUnknown140[0x48];
};

struct Manager_1404B1D20
{
    unsigned char aUnknown0000[0x3520];
    Slot_1404B1D20 aSlots[2];       // 0x3520
};

char* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs the same object, seen through the types this unit names
void sub_000000014088AA60(Manager_1404B1D20* pManager, Slot_1404B1D20* pSlot, bool bLoad);   // 0x000000014088AA60
// iblis: differs the same object, seen through the types this unit names
extern bool g_0000000141DEF18C;   // 0x0000000141DEF18C

// Returns the resource of the active slot (the second one while the flag is set), loading it first if needed.
// 0x00000001404B1D20
void* sub_00000001404B1D20()
{
    int nSlot = (g_0000000141DEF18C != 0);
    Manager_1404B1D20* const& pManager = (Manager_1404B1D20*)(sub_00000001407EA880() + 0x2DC0);
    Slot_1404B1D20* pSlot = nullptr;
    if (nSlot == 0)
        pSlot = &pManager->aSlots[0];
    else if (nSlot == 1)
        pSlot = &pManager->aSlots[1];
    if (!pSlot->pResource)
    {
        pSlot->nState = 9;
        sub_000000014088AA60(pManager, pSlot, true);
    }
    return pSlot->pResource;
}
