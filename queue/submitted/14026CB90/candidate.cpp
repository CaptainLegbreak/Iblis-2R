// Sets or clears flag 0x20; on clear, when the owner is in state 0 and flag 0x10 is set, gives the current
// slot entry its default value from the settings if it has none.

struct Settings_077F30
{
    char pad0[0xC];
    int n0C;
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

struct Slot_000000014026CB90
{
    char pad0[0xC];
    int nValue;   // 0x0C
    char pad10[0x1C];
};

struct Slots_000000014026CB90
{
    Slot_000000014026CB90 aSlots[8];
    int nCurrent;    // 0x160
    char bActive;    // 0x164
};

struct Unit_000000014026CB90
{
    char pad0[0x40];
    int* pState;     // 0x40
    unsigned int nFlags;   // 0x48
    char pad4C[0x33C];
    Slots_000000014026CB90* pSlots;   // 0x388
};

// 0x000000014026CB90
void sub_000000014026CB90(Unit_000000014026CB90* pUnit, int bSet)
{
    unsigned int nFlags = pUnit->nFlags;
    if (bSet)
        nFlags |= 0x20;
    else
        nFlags &= ~0x20u;
    pUnit->nFlags = nFlags;
    if (!bSet && pUnit->pState && *pUnit->pState == 0 && (nFlags & 0x10))
    {
        Slots_000000014026CB90* pSlots = pUnit->pSlots;
        if (pSlots && pSlots->bActive)
        {
            if (pSlots->aSlots[pSlots->nCurrent].nValue == 0)
                pSlots->aSlots[pSlots->nCurrent].nValue = g_0000000141E11688->n0C;
        }
    }
}
