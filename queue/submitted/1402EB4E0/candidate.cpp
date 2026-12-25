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
    int nBase;                              // 0x2EC
    int nLeast;                             // 0x2F0
    int nMost;                              // 0x2F4
    int nRange;                             // 0x2F8
    int Top() const { if (nBase == -1) return -1; const int n = nBase + nRange; return n < nLeast ? nLeast : n > nMost ? nMost : n; }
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
static __declspec(noinline) bool sub_00000001402EECC0(Owner_1402EECC0* pOwner, int nSlot)   // 0x00000001402EECC0
{
    Slot_1402EECC0* pSlot = pOwner->apSlots[nSlot];
    if (!pSlot)
        return true;
    bool bListed = IsListed_1402EECC0(pOwner, nSlot);
    if (bListed == pSlot->bListed && bListed && pSlot->nBase == -1)
    {
        unsigned char nValue = pOwner->nValue;
        if (nValue == 0xFF)
            return false;
        pSlot->nBase = nValue;
    }
    return true;
}

inline int Max_1402EB4E0(int a, int b) { return a > b ? a : b; }
inline int Clamp_1402EB4E0(int n, int a, int b) { return n < a ? a : n > b ? b : n; }

// The level of a listed slot, kept between its least value and what the owner's own value allows; the value given where the slot isn't listed.
// 0x00000001402EB4E0
int sub_00000001402EB4E0(Owner_1402EECC0* pOwner, int nSlot, int nLevel)
{
    Slot_1402EECC0* pSlot = pOwner->apSlots[nSlot];
    if (!pSlot)
        return nLevel;
    const bool bListed = IsListed_1402EECC0(pOwner, nSlot);
    if (bListed != pSlot->bListed || !bListed || !sub_00000001402EECC0(pOwner, nSlot))
        return nLevel;
    pSlot = pOwner->apSlots[nSlot];
    if (!pSlot)
        return nLevel;
    // 64 bit locals (non-original spelling): with int the compiler loads nMost only where it is used.
    const long long nMost = pSlot->nMost;
    const long long nBase = pSlot->nBase;
    const int nLeast = pSlot->nLeast;
    nLevel = Max_1402EB4E0(nLevel, nLeast);
    int nTop = -1;
    if (nBase != nTop)
    {
        nTop = pSlot->nRange + (int)nBase;
        nTop = nTop < nLeast ? nLeast : nTop > nMost ? (int)nMost : nTop;
    }
    return Max_1402EB4E0(nLevel, nTop);
}
