struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Node_1412A9D60
{
    Node_1412A9D60* pNext;                       // 0x00
    unsigned long long nKey;                // 0x08
};
struct Object_1412A9D60
{
    void* pVtbl;                            // 0x00
    void* pLock;                            // 0x08
    char pad010[0x38 - 0x10];
    unsigned long long nBuckets;            // 0x38
    Node_1412A9D60** ppBuckets;                  // 0x40

    Node_1412A9D60* Find(unsigned long long nKey)
    {
        if (!ppBuckets)
            return nullptr;
        unsigned long long nHash = nKey;
        nHash ^= nHash >> 33;
        nHash *= 0xFF51AFD7ED558CCDull;
        nHash ^= nHash >> 33;
        nHash *= 0xC4CEB9FE1A85EC53ull;
        nHash ^= nHash >> 33;
        Node_1412A9D60** ppLink = &ppBuckets[nHash & (nBuckets - 1)];
        Node_1412A9D60* p = *ppLink; while (p) { if (nKey == p->nKey) break; ppLink = &p->pNext; p = p->pNext; } return *ppLink;
    }
};

// Whether the map holds the key, under its lock.
// 0x00000001412A9D60
bool sub_00000001412A9D60(Object_1412A9D60* pThis, unsigned long long nKey)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)&pThis->pLock);
    Node_1412A9D60* pFound = pThis->Find(nKey);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)&pThis->pLock);
    return pFound != nullptr;
}
