// Removes one entry from the item list of the given mode (0 or 1), shifting the rest down, and keeps that list's
// selection on the same item (cleared when the list becomes empty).
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Selection_14047D860
{
    unsigned long long nIndex;      // 0x00
    bool bValid;                    // 0x08
};

struct ItemRef_14047D860
{
    int nMode;                      // 0x00
    unsigned long long nIndex;      // 0x08
};

extern void** g_0000000141D26558;   // 0x0000000141D26558
extern void** g_0000000141D26598;   // 0x0000000141D26598
extern unsigned long long g_0000000141D26560;   // 0x0000000141D26560
// iblis: differs read here as a 64-bit count (cmp qword); the int declarations only touch its low half
extern unsigned long long g_0000000141D265A0;   // 0x0000000141D265A0
// iblis: differs read here as a 64-bit count (cmp qword); the int declarations only touch its low half
extern Selection_14047D860 g_0000000141D26548;   // 0x0000000141D26548
extern Selection_14047D860 g_0000000141D26570;   // 0x0000000141D26570

inline bool IsValid_14047D860(ItemRef_14047D860 tRef)
{
    return (!tRef.nMode ? g_0000000141D26560 : g_0000000141D265A0) > tRef.nIndex;
}

// 0x000000014047D860
void sub_000000014047D860(const ItemRef_14047D860* pRef)
{
    if (!IsValid_14047D860(*pRef))
        return;
    int nMode = pRef->nMode;
    unsigned long long nIndex = pRef->nIndex;
    void** pItems = !nMode ? g_0000000141D26558 : g_0000000141D26598;
    void** pEnd = pItems + (!nMode ? g_0000000141D26560 : g_0000000141D265A0);
    void** pAt = pItems + nIndex;
    void** pSrc = pAt + 1;
    memcpy(pAt, pSrc, (unsigned long long)(pEnd - pSrc) * sizeof(void*));
    unsigned long long nLeft = (!nMode ? g_0000000141D26560 : g_0000000141D265A0) - 1;
    (!nMode ? g_0000000141D26560 : g_0000000141D265A0) = nLeft;
    Selection_14047D860& tSelection = nMode == 1 ? g_0000000141D26570 : g_0000000141D26548;
    if (nLeft == 0)
        tSelection.bValid = false;
    else if (tSelection.bValid && tSelection.nIndex >= nIndex && tSelection.nIndex != 0)
        --tSelection.nIndex;
}
