// A shared object found by its number in a locked hash map; the reference is empty when there is none.
#include <atomic>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern char g_0000000141CFB090[];   // 0x0000000141CFB090
struct Object_1407CF2F0
{
    char aUnk00[0xE38];                     // 0x00
    std::atomic<int> nUsers;                // 0xE38
};
struct Ref_1407CF2F0
{
    Object_1407CF2F0* p;
    Ref_1407CF2F0() : p(nullptr) {}
    Ref_1407CF2F0(Object_1407CF2F0* pObject) : p(pObject)
    {
        if (p)
            p->nUsers.fetch_add(1);
    }
};
struct Node_1407CF2F0
{
    Node_1407CF2F0* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Object_1407CF2F0* pValue;               // 0x10
};
struct BlzHashTable
{
    unsigned long long nBuckets;            // 0x00
    Node_1407CF2F0** ppBuckets;             // 0x08
    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    Node_1407CF2F0* Find(unsigned int nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node_1407CF2F0** ppNode = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1407CF2F0* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppNode = &pNode->pNext;
        return *ppNode;
    }
};
extern BlzHashTable g_0000000141C1C3D0;   // 0x0000000141C1C3D0
struct Guard_1407CF2F0
{
    Guard_1407CF2F0() { AcquireSRWLockExclusive(g_0000000141CFB090); }
    ~Guard_1407CF2F0() { ReleaseSRWLockExclusive(g_0000000141CFB090); }
};
// 0x00000001407CF2F0
Ref_1407CF2F0 sub_00000001407CF2F0(unsigned int nId)
{
    Guard_1407CF2F0 tGuard;
    if (Node_1407CF2F0* pNode = g_0000000141C1C3D0.Find(nId))
        return Ref_1407CF2F0(pNode->pValue);
    return Ref_1407CF2F0();
}
