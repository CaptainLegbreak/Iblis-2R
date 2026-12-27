struct Flag_1400932B0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400932B0
{
    Node_1400932B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400932B0* pEntry;                     // 0x10
};

struct Map_1400932B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400932B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400932B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400932B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400932B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// The verified lookup, kept in the unit so that the compiler sees which registers it leaves alone.
// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400932B0
static __declspec(noinline) unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}

struct IdObjectMap_1400DD120;
void sub_00000001400DCEF0(IdObjectMap_1400DD120& tMap, unsigned long long nKey, const void* pSource);   // 0x00000001400DCEF0
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void sub_0000000140125EE0(int nUnused, int nLeft, int nUnused2, int nRight);   // 0x0000000140125EE0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern int g_000000014189D27C;   // 0x000000014189D27C
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8

static __forceinline bool GetFlag(unsigned long long nKey) { return sub_00000001400932B0((const Map_1400932B0*)g_0000000141E076B0, nKey) != 0; }
static __forceinline void SetFlag(unsigned long long nKey, const bool& bValue) { sub_00000001400DCEF0(*(IdObjectMap_1400DD120*)g_0000000141E076B0, nKey, &bValue); }
static __forceinline void UI_SetPanelMode(int nMode)
{
    sub_0000000140125EE0(0, 0, 0, g_000000014189D27C);
    if (nMode)
    {
        g_0000000141DD2378 = 0;
        g_0000000141DD2370 = 0;
        g_0000000141DCF2EE = 0;
        g_0000000141DCF2EF = 0;
    }
    g_0000000141DD23B8 = nMode;
}

// Marks the trade as open or closed: clears both sides' accept flags with a sound when one was set, and moves the panels.
// 0x000000014015F240
void sub_000000014015F240(bool bActive)
{
    const bool bOpen = bActive;
    if (GetFlag(0x9B5174D9DE80534ull) || GetFlag(0x26DE2837DF8BADC2ull))
        SOUNDINST_PlaySound(3, nullptr, nullptr, nullptr, false);
    SetFlag(0x9B5174D9DE80534ull, false);
    SetFlag(0x26DE2837DF8BADC2ull, false);
    if (bOpen)
        UI_SetPanelMode(3);
    else
        UI_SetPanelMode(0);
    SetFlag(0x58A6C9ACC4942E9Cull, bActive);
    // non-original: the parameter holds the last value, whose temporary took its place in the original
    bActive = false;
    SetFlag(0x69D7B777A08F2E84ull, bActive);
}
