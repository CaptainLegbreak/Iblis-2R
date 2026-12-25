extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

// A hash map from a pointer to a pointer.
struct Node_141285DB0
{
    Node_141285DB0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};
struct Map_141285DB0
{
    unsigned long long nBuckets;            // 0x00
    Node_141285DB0** pBuckets;              // 0x08
    unsigned long long nCount;              // 0x10

    static __forceinline unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    __forceinline Node_141285DB0* Find(unsigned long long nWanted) const
    {
        if (!pBuckets)
            return nullptr;
        Node_141285DB0** ppSlot = &pBuckets[Hash(nWanted) & (nBuckets - 1)];
        for (Node_141285DB0* pNode = *ppSlot; pNode && nWanted != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
    __forceinline void Get(unsigned long long nWanted, void*& pOut) const { Node_141285DB0* const p = Find(nWanted); if (p) pOut = p->pValue; }
};
struct Owner_141285DB0
{
    char pad00[0x130];
    Map_141285DB0 tItems;                   // 0x130
};
extern Map_141285DB0 g_0000000141C38278;   // 0x0000000141C38278
struct Guard_141285DB0 { Guard_141285DB0() { if (g_0000000141DCE268) GetCurrentThreadId(); } ~Guard_141285DB0() {} };
struct Holder_141285DB0 { void* p; Holder_141285DB0() : p(nullptr) {} };

// Looks up the owner's entry in the global map and the item in the owner's own; null when either is missing.
// 0x0000000141285DB0
void* sub_0000000141285DB0(void* pItem, void* pOwner)
{
    if (g_0000000141DCE268)
        GetCurrentThreadId();
    void* pResult = nullptr;
    Node_141285DB0* const pFound = g_0000000141C38278.Find((unsigned long long)pOwner);
    if (pItem && pFound)
        ((Owner_141285DB0*)pFound->pValue)->tItems.Get((unsigned long long)pItem, pResult);
    return pResult;
}
