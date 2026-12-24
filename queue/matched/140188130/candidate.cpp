// iblis: std:c++17
// 0x0000000140188130  apply a position to the object, re-apply its saved one when it is the player's current slot
// (or when forced), and refresh its target's "matches the setting" flag
struct OptionalInt_140C567B0
{
    int nValue;
    bool bHasValue;
    OptionalInt_140C567B0() : bHasValue(false) {}
};

struct Target_140188130
{
    char pad00[0x90];
    int bMatches;                       // 0x90
};

inline int Wrap(int n) { return n < 6 ? n : n - 6; }

struct Object
{
    char pad000[0x6E8];
    int n6E8;                   // 0x6E8
    int n6EC;                    // 0x6EC
    char pad6F0[0xA88 - 0x6F0];
    int nSetting;                       // 0xA88
    char padA8C[0xB00 - 0xA8C];
    Target_140188130* pTarget;          // 0xB00
    char padB08[0xB18 - 0xB08];
    int nSlot;                          // 0xB18
    char padB1C[0xC98 - 0xB1C];
    bool bForce;                        // 0xC98

    bool IsSlot(int n) const { return nSlot != -1 && Wrap(n) == nSlot; }
};

void sub_00000001405FE410(Object* pObject, int nFirst, int nSecond, const OptionalInt_140C567B0& tThird, const OptionalInt_140C567B0& tFourth);   // 0x00000001405FE410

struct PlayerSlot_140188130
{
    char pad00[0x1C];
    int nIndex;                         // 0x1C
    char pad20[0xB8 - 0x20];
};
struct Slots_140188130
{
    PlayerSlot_140188130 aSlots[8];     // 0x00
    PlayerSlot_140188130& operator[](unsigned int i) { return aSlots[i]; }
};
struct Registry_1400BD800
{
    char pad000[0xD28];
    Slots_140188130 tSlots;     // 0xD28
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Value_140188130
{
    char unk0x00[0x10];
    int* pValue;                                // 0x10
};

struct Node_140188130
{
    Node_140188130* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Value_140188130* pEntry;                    // 0x10
};

struct Map_140188130
{
    unsigned long long nBuckets;                // 0x00
    Node_140188130** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140188130* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140188130** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140188130* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }

    int GetInt(unsigned long long nKey) const
    {
        Node_140188130* pNode = Find(nKey);
        if (!pNode)
            return 0;
        return *pNode->pEntry->pValue;
    }
};
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

// 0x0000000140188130
void sub_0000000140188130(Object* pObject, int nFirst, int nSecond)
{
    sub_00000001405FE410(pObject, nFirst, nSecond, OptionalInt_140C567B0(), OptionalInt_140C567B0());
    const int nIndex = sub_00000001400BD800()->tSlots[(unsigned int)g_PlayerIndex].nIndex;
    int nSlot = pObject->nSlot;
    if ((nSlot != -1 && (nIndex >= 6 ? nIndex - 6 : nIndex) == nSlot) || pObject->bForce)
        sub_00000001405FE410(pObject, pObject->n6EC, pObject->n6E8, OptionalInt_140C567B0(), OptionalInt_140C567B0());
    if (Target_140188130* pTarget = pObject->pTarget)
        pTarget->bMatches = static_cast<const Map_140188130*>(g_0000000141E076B0)->GetInt(0x7D8F57E3857C067Dull) == pObject->nSetting;
}
