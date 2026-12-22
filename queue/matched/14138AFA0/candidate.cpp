// iblis: std:c++17
// Under the owner's lock, finds the entry for a 64-bit key in the murmur-hashed chained table and hands it the two arguments.

struct ILock_14138AFA0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Entry_14138AFA0;

struct LockGuard_14138AFA0
{
    ILock_14138AFA0* pLock;
    explicit LockGuard_14138AFA0(ILock_14138AFA0* p) : pLock(p) { pLock->Lock(0); }
    ~LockGuard_14138AFA0() { pLock->Unlock(); }
};

struct Args_14138AFA0
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};

void sub_00000001413ABEE0(Entry_14138AFA0* pEntry, Args_14138AFA0* pArgs);   // 0x00000001413ABEE0

struct Node_14138AFA0
{
    Node_14138AFA0* pNext;            // 0x00
    unsigned long long nKey;          // 0x08
    Entry_14138AFA0* pEntry;          // 0x10
};

static __forceinline unsigned long long Hash_14138AFA0(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

inline Node_14138AFA0** FindLink_14138AFA0(Node_14138AFA0** ppLink, unsigned long long nKey)
{
    Node_14138AFA0* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

class Owner_14138AFA0
{
public:
    void sub_000000014138AFA0(unsigned long long nKey, void* pFirst, void* pSecond);

    char unk0x00[0x20];
    ILock_14138AFA0* pLock;                   // 0x20
    char unk0x28[0x2E0 - 0x28];
    unsigned long long nBucketCount;          // 0x2E0
    Node_14138AFA0** ppBuckets;               // 0x2E8
};

// 0x000000014138AFA0
void Owner_14138AFA0::sub_000000014138AFA0(unsigned long long nKey, void* pFirst, void* pSecond)
{
    LockGuard_14138AFA0 tGuard(pLock);
    if (ppBuckets)
    {
        Node_14138AFA0** ppLink = FindLink_14138AFA0(&ppBuckets[Hash_14138AFA0(nKey) & (nBucketCount - 1)], nKey);
        if (*ppLink)
        {
            Entry_14138AFA0* pEntry = (*ppLink)->pEntry;
            Args_14138AFA0 tArgs{ pFirst, pSecond };
            sub_00000001413ABEE0(pEntry, &tArgs);
        }
    }
}
