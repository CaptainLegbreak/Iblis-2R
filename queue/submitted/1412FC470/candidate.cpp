// iblis: std:c++17
// Under the owner's lock, finds the entry for a 64-bit key in the murmur-hashed chained table and hands it the two arguments.

struct ILock_1412FC470
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Entry_1412FC470;

struct LockGuard_1412FC470
{
    ILock_1412FC470* pLock;
    explicit LockGuard_1412FC470(ILock_1412FC470* p) : pLock(p) { pLock->Lock(0); }
    ~LockGuard_1412FC470() { pLock->Unlock(); }
};

struct Args_1412FC470
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};

void sub_000000014131CB90(Entry_1412FC470* pEntry, Args_1412FC470* pArgs);   // 0x000000014131CB90

struct Node_1412FC470
{
    Node_1412FC470* pNext;            // 0x00
    unsigned long long nKey;          // 0x08
    Entry_1412FC470* pEntry;          // 0x10
};

static __forceinline unsigned long long Hash_1412FC470(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

inline Node_1412FC470** FindLink_1412FC470(Node_1412FC470** ppLink, unsigned long long nKey)
{
    Node_1412FC470* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

class Owner_1412FC470
{
public:
    void sub_00000001412FC470(unsigned long long nKey, void* pFirst, void* pSecond);

    char unk0x00[0x20];
    ILock_1412FC470* pLock;                   // 0x20
    char unk0x28[0x2E8 - 0x28];
    unsigned long long nBucketCount;          // 0x2E8
    Node_1412FC470** ppBuckets;               // 0x2F0
};

// 0x00000001412FC470
void Owner_1412FC470::sub_00000001412FC470(unsigned long long nKey, void* pFirst, void* pSecond)
{
    LockGuard_1412FC470 tGuard(pLock);
    if (ppBuckets)
    {
        Node_1412FC470** ppLink = FindLink_1412FC470(&ppBuckets[Hash_1412FC470(nKey) & (nBucketCount - 1)], nKey);
        if (*ppLink)
        {
            Entry_1412FC470* pEntry = (*ppLink)->pEntry;
            Args_1412FC470 tArgs{ pFirst, pSecond };
            sub_000000014131CB90(pEntry, &tArgs);
        }
    }
}
