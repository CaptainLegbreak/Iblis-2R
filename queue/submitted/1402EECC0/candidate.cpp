// For slot nSlot: when the slot is listed and flagged as listed, and has no value yet, takes the owner's value
// (false when the owner has none, 0xFF).
struct Entry_1402EECC0
{
    int nSlot;                              // 0x00
    char _unk0x04[0xC];
};

struct Slot_1402EECC0
{
    char _unk0x000[0x2E8];
    bool bListed;                           // 0x2E8
    char _unk0x2E9[0x3];
    int nValue;                             // 0x2EC
};

struct Owner_1402EECC0
{
    char _unk0x0000[0x102];
    unsigned char nValue;                   // 0x102
    char _unk0x0103[0xCD];
    Slot_1402EECC0* apSlots[0xACA];         // 0x1D0
    Entry_1402EECC0* pEntries;              // 0x5820
    unsigned long long nEntries;            // 0x5828
};

inline bool IsListed_1402EECC0(Owner_1402EECC0* pOwner, int nSlot)
{
    for (Entry_1402EECC0* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
    {
        if (pEntry->nSlot == nSlot)
            return true;
    }
    return false;
}

// 0x00000001402EECC0
bool sub_00000001402EECC0(Owner_1402EECC0* pOwner, int nSlot)
{
    Slot_1402EECC0* pSlot = pOwner->apSlots[nSlot];
    if (!pSlot)
        return true;

    bool bListed = IsListed_1402EECC0(pOwner, nSlot);

    if (bListed == pSlot->bListed && bListed && pSlot->nValue == -1)
    {
        unsigned char nValue = pOwner->nValue;
        if (nValue == 0xFF)
            return false;
        pSlot->nValue = nValue;
    }
    return true;
}
