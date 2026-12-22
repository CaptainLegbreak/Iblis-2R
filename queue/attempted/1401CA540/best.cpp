// 0x00000001401CA540  apply a position to the object, re-apply its saved one when it is the player's current slot
// (or when forced), and refresh its target's "matches the setting" flag
struct OptionalInt_140CD1830
{
    int nValue;
    bool bHasValue;
    OptionalInt_140CD1830() : bHasValue(false) {}
};

struct Target_1401CA540
{
    char pad00[0x90];
    int bMatches;                       // 0x90
};

struct Object
{
    char pad000[0x6E8];
    int nSavedSecond;                   // 0x6E8
    int nSavedFirst;                    // 0x6EC
    char pad6F0[0xA88 - 0x6F0];
    int nSetting;                       // 0xA88
    char padA8C[0xB00 - 0xA8C];
    Target_1401CA540* pTarget;          // 0xB00
    char padB08[0xB18 - 0xB08];
    int nSlot;                          // 0xB18
    char padB1C[0xC98 - 0xB1C];
    bool bForce;                        // 0xC98
};

void sub_000000014066DD50(Object* pObject, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird, const OptionalInt_140CD1830& tFourth);   // 0x000000014066DD50

struct PlayerSlot_1401CA540
{
    char pad00[0x1C];
    int nIndex;                         // 0x1C
    char pad20[0xB8 - 0x20];
};
struct Registry_1400D4F90
{
    char pad000[0xD28];
    PlayerSlot_1401CA540 aSlots[8];     // 0xD28
};
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC

struct Value_1401CA540
{
    char unk0x00[0x10];
    int* pValue;                                // 0x10
};

struct Node_1401CA540
{
    Node_1401CA540* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Value_1401CA540* pEntry;                    // 0x10
};

struct Map_1401CA540
{
    unsigned long long nBuckets;                // 0x00
    Node_1401CA540** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1401CA540* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1401CA540** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1401CA540* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }

    int GetInt(unsigned long long nKey) const
    {
        Node_1401CA540* pNode = Find(nKey);
        if (!pNode)
            return 0;
        return *pNode->pEntry->pValue;
    }
};
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

// 0x00000001401CA540
void sub_00000001401CA540(Object* pObject, int nFirst, int nSecond)
{
    sub_000000014066DD50(pObject, nFirst, nSecond, OptionalInt_140CD1830(), OptionalInt_140CD1830());
    int nIndex = sub_00000001400D4F90()->aSlots[g_0000000141EBE5EC].nIndex;
    int nSlot = pObject->nSlot;
    if ((nSlot != -1 && (nIndex < 6 ? nIndex : nIndex - 6) == nSlot) || pObject->bForce)
        sub_000000014066DD50(pObject, pObject->nSavedFirst, pObject->nSavedSecond, OptionalInt_140CD1830(), OptionalInt_140CD1830());
    if (Target_1401CA540* pTarget = pObject->pTarget)
        pTarget->bMatches = static_cast<const Map_1401CA540*>(g_0000000141EF6918)->GetInt(0x7D8F57E3857C067Dull) == pObject->nSetting;
}
