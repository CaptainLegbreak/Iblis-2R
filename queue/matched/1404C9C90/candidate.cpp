// Removes one entry from the item list of the given mode (0 or 1), shifting the rest down, and keeps that list's
// selection on the same item (cleared when the list becomes empty).
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Selection_1404C9C90
{
    unsigned long long nIndex;      // 0x00
    bool bValid;                    // 0x08
};

struct ItemRef_1404C9C90
{
    int nMode;                      // 0x00
    unsigned long long nIndex;      // 0x08
};

extern void* g_0000000141E157D8;   // 0x0000000141E157D8
// iblis: differs the list's storage is read here as an array of pointers
extern void* g_0000000141E15818;   // 0x0000000141E15818
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs read here as a 64-bit count (cmp qword); the int declarations only touch its low half
extern unsigned long long g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs read here as a 64-bit count (cmp qword); the int declarations only touch its low half
extern Selection_1404C9C90 g_0000000141E157C8;   // 0x0000000141E157C8
extern Selection_1404C9C90 g_0000000141E157F0;   // 0x0000000141E157F0

inline bool IsValid_1404C9C90(ItemRef_1404C9C90 tRef)
{
    return (!tRef.nMode ? g_0000000141E157E0 : g_0000000141E15820) > tRef.nIndex;
}

// 0x00000001404C9C90
void sub_00000001404C9C90(const ItemRef_1404C9C90* pRef)
{
    if (!IsValid_1404C9C90(*pRef))
        return;
    int nMode = pRef->nMode;
    unsigned long long nIndex = pRef->nIndex;
    void** pItems = !nMode ? ((void**)g_0000000141E157D8) : ((void**)g_0000000141E15818);
    void** pEnd = pItems + (!nMode ? g_0000000141E157E0 : g_0000000141E15820);
    void** pAt = pItems + nIndex;
    void** pSrc = pAt + 1;
    memcpy(pAt, pSrc, (unsigned long long)(pEnd - pSrc) * sizeof(void*));
    unsigned long long nLeft = (!nMode ? g_0000000141E157E0 : g_0000000141E15820) - 1;
    (!nMode ? g_0000000141E157E0 : g_0000000141E15820) = nLeft;
    Selection_1404C9C90& tSelection = nMode == 1 ? g_0000000141E157F0 : g_0000000141E157C8;
    if (nLeft == 0)
        tSelection.bValid = false;
    else if (tSelection.bValid && tSelection.nIndex >= nIndex && tSelection.nIndex != 0)
        --tSelection.nIndex;
}
