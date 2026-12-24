// A shared object found by its number in a locked hash map; the reference is empty when there is none.
#include <atomic>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern char g_0000000141DEA298[];   // 0x0000000141DEA298
struct Object_140840450
{
    char aUnk00[0xE38];                     // 0x00
    std::atomic<int> nUsers;                // 0xE38
};
struct Ref_140840450
{
    Object_140840450* p;
    Ref_140840450() : p(nullptr) {}
    Ref_140840450(Object_140840450* pObject) : p(pObject)
    {
        if (p)
            p->nUsers.fetch_add(1);
    }
};
struct Node_140840450
{
    Node_140840450* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Object_140840450* pValue;               // 0x10
};
struct BlzHashTable
{
    unsigned long long nBuckets;            // 0x00
    Node_140840450** ppBuckets;             // 0x08
    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    Node_140840450* Find(unsigned int nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node_140840450** ppNode = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140840450* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppNode = &pNode->pNext;
        return *ppNode;
    }
};
extern BlzHashTable g_0000000141D0B5A0;   // 0x0000000141D0B5A0
struct Guard_140840450
{
    Guard_140840450() { AcquireSRWLockExclusive(g_0000000141DEA298); }
    ~Guard_140840450() { ReleaseSRWLockExclusive(g_0000000141DEA298); }
};
// 0x0000000140840450
Ref_140840450 sub_0000000140840450(unsigned int nId)
{
    Guard_140840450 tGuard;
    if (Node_140840450* pNode = g_0000000141D0B5A0.Find(nId))
        return Ref_140840450(pNode->pValue);
    return Ref_140840450();
}
