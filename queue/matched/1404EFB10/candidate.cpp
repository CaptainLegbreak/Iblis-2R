struct sub_00000001404F0C10_Key
{
    unsigned long long q00;
    unsigned long long q08;
};

int sub_00000001404FDAB0(void* pTable, sub_00000001404F0C10_Key tKey);   // 0x00000001404FDAB0
int sub_00000001404F1640(void* pTable, sub_00000001404F0C10_Key tKey);   // 0x00000001404F1640

struct Node_1404EFB10
{
    Node_1404EFB10* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    char pad0x10[0x18 - 0x10];
    unsigned int nId;                       // 0x18
    char pad0x1C[4];
    char aPeer[1];                          // 0x20
};

inline unsigned long long Hash_1404EFB10(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1404EFB10** FindLink_1404EFB10(Node_1404EFB10** link, unsigned long long key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Map_1404EFB10
{
    unsigned long long nBucketCount;        // 0x00
    Node_1404EFB10** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    Node_1404EFB10** Bucket(unsigned long long key) { return &ppBuckets[Hash_1404EFB10(key) & (nBucketCount - 1)]; }
    Node_1404EFB10* Find(unsigned long long key)
    {
        if (!ppBuckets)
            return nullptr;
        return *FindLink_1404EFB10(Bucket(key), key);
    }
};

struct Host_1404EFB10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnPeerReady(unsigned int nId);     // slot 6
    char pad0x08[0x20038 - 8];
    int nState;                             // 0x20038
    char pad0x2003C[4];
    Map_1404EFB10 tPeers;                   // 0x20040
};

struct Base_1404EFB10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnReady();                 // slot 2
};

struct Owner_1404EFB10
{
    char pad0x00[0x0C];
    int nState;                             // 0x0C
    void* p10;                              // 0x10
    unsigned long long nKey;                // 0x18
    char pad0x20[0x58 - 0x20];
    char aPeer[0x2E8 - 0x58];               // 0x58
    bool bLocked;                           // 0x2E8
    char pad0x2E9[0x20320 - 0x2E9];
    Host_1404EFB10* pHost;                  // 0x20320

    void sub_00000001404EFB10(unsigned long long nFrom, const sub_00000001404F0C10_Key& tKey);
};

// Looks the key up in the table of the peer it came from: the owner's own peer in state 2, otherwise one of the host's.
// 0x00000001404EFB10
void Owner_1404EFB10::sub_00000001404EFB10(unsigned long long nFrom, const sub_00000001404F0C10_Key& tKey)
{
    if (nState == 2 && nKey == nFrom && nFrom)
    {
        if (!bLocked && sub_00000001404FDAB0(aPeer, tKey) == 1)
            ((Base_1404EFB10*)((char*)this - 8))->OnReady();
        return;
    }
    Host_1404EFB10* pPeers = pHost;
    if (pPeers->nState != 2)
        return;
    Node_1404EFB10* pNode = pPeers->tPeers.Find(nFrom);
    if (pNode && sub_00000001404F1640(pNode->aPeer, tKey) == 1)
        pHost->OnPeerReady(pNode->nId);
}
