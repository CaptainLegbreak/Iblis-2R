struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Lock_1413818F0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1413818F0
{
    Lock_1413818F0* p;

    Guard_1413818F0(Lock_1413818F0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1413818F0() { p->Leave(); }
};

struct Address_141346120
{
    int nCode;                              // 0x00
    String_140035890 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short n34;                     // 0x34

    Address_141346120(int nIPv4, unsigned short nPort) : n30(nIPv4) { nCode = 2; n34 = nPort; }
};
struct Object_14139F360
{
    void sub_000000014139F170(Address_141346120 tAddress);   // 0x000000014139F170
};
struct Peer_1413818F0
{
    virtual void Slot0();
    virtual void Close();
};
struct Object_000000014054B4E0;
void sub_000000014054B4E0(Object_000000014054B4E0* pSlot);   // 0x000000014054B4E0
struct Node_1413818F0
{
    Node_1413818F0* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    char aSlot[0x10];                       // 0x10
    Peer_1413818F0* pPeer;                 // 0x20
};
struct Map_1413818F0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413818F0** ppBuckets;            // 0x08
    unsigned long long nCount;              // 0x10

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
};
struct Iterator_1413818F0
{
    Node_1413818F0* pNode;
    Node_1413818F0** ppBucket;
    Node_1413818F0** ppEnd;
};
struct Hash_1413818F0
{
    unsigned long long operator()(unsigned long long k) const
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
};
inline Iterator_1413818F0 Find_1413818F0(Map_1413818F0& tMap, unsigned long long nKey)
{
    Iterator_1413818F0 t = {nullptr, nullptr, nullptr};
    Node_1413818F0** ppBuckets = tMap.ppBuckets;
    const unsigned long long nBuckets = tMap.nBuckets;
    t.ppEnd = ppBuckets + nBuckets;
    if (!ppBuckets)
        return t;
    Hash_1413818F0 tHash;
    Node_1413818F0** ppBucket = &ppBuckets[tHash(nKey) & (nBuckets - 1)];
    Node_1413818F0** ppLink = ppBucket;
    for (Node_1413818F0* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    t.pNode = *ppLink;
    t.ppBucket = ppBucket;
    return t;
}
inline void Erase_1413818F0(Map_1413818F0& tMap, Iterator_1413818F0 t)
{
    Node_1413818F0** ppLink = t.ppBucket;
    for (Node_1413818F0* pNode = *ppLink; pNode;)
    {
        Node_1413818F0* pNext = pNode->pNext;
        if (pNode == t.pNode)
        {
            sub_000000014054B4E0(reinterpret_cast<Object_000000014054B4E0*>(pNode->aSlot));
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --tMap.nCount;
            break;
        }
        ppLink = &pNode->pNext;
        pNode = pNext;
    }
}
struct Service_1413818F0
{
    char unk0x00[0x20];
    Lock_1413818F0* pLock;                 // 0x20
    char unk0x28[0x268 - 0x28];
    Object_14139F360* pRelay;               // 0x268
    char unk0x270[0x3F8 - 0x270];
    Map_1413818F0 tPeers;                  // 0x3F8
};

// Closes the connection to an address (IPv4 in the upper half, port in the lower) and forgets it.
// 0x00000001413818F0
void sub_00000001413818F0(Service_1413818F0* pService, unsigned long long nAddress)
{
    Guard_1413818F0 tGuard(pService->pLock);
    if (pService->pRelay)
        pService->pRelay->sub_000000014139F170(Address_141346120((int)(nAddress >> 32), (unsigned short)nAddress));
    Iterator_1413818F0 tFound = Find_1413818F0(pService->tPeers, nAddress);
    if (tFound.pNode)
    {
        tFound.pNode->pPeer->Close();
        Erase_1413818F0(pService->tPeers, tFound);
    }
}
