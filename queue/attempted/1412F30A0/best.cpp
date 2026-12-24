struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Lock_1412F30A0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1412F30A0
{
    Lock_1412F30A0* p;

    Guard_1412F30A0(Lock_1412F30A0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1412F30A0() { p->Leave(); }
};

struct Address_1412BF430
{
    int nCode;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short n34;                     // 0x34

    Address_1412BF430(int nIPv4, unsigned short nPort) : n30(nIPv4) { nCode = 2; n34 = nPort; }
};
struct Object_141310500
{
    void sub_0000000141310310(Address_1412BF430 tAddress);   // 0x0000000141310310
};
struct Peer_1412F30A0
{
    virtual void Slot0();
    virtual void Close();
};
struct Object_00000001404DCC80;
void sub_00000001404DCC80(Object_00000001404DCC80* pSlot);   // 0x00000001404DCC80
struct Node_1412F30A0
{
    Node_1412F30A0* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    char aSlot[0x10];                       // 0x10
    Peer_1412F30A0* pPeer;                 // 0x20
};
struct Map_1412F30A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1412F30A0** ppBuckets;            // 0x08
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
struct Iterator_1412F30A0
{
    Node_1412F30A0* pNode;
    Node_1412F30A0** ppBucket;
    Node_1412F30A0** ppEnd;
};
struct Hash_1412F30A0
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
inline Iterator_1412F30A0 Find_1412F30A0(Map_1412F30A0& tMap, unsigned long long nKey)
{
    Iterator_1412F30A0 t = {nullptr, nullptr, nullptr};
    Node_1412F30A0** ppBuckets = tMap.ppBuckets;
    const unsigned long long nBuckets = tMap.nBuckets;
    t.ppEnd = ppBuckets + nBuckets;
    if (!ppBuckets)
        return t;
    Hash_1412F30A0 tHash;
    Node_1412F30A0** ppBucket = &ppBuckets[tHash(nKey) & (nBuckets - 1)];
    Node_1412F30A0** ppLink = ppBucket;
    for (Node_1412F30A0* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    t.pNode = *ppLink;
    t.ppBucket = ppBucket;
    return t;
}
inline void Erase_1412F30A0(Map_1412F30A0& tMap, Iterator_1412F30A0 t)
{
    Node_1412F30A0** ppLink = t.ppBucket;
    for (Node_1412F30A0* pNode = *ppLink; pNode;)
    {
        Node_1412F30A0* pNext = pNode->pNext;
        if (pNode == t.pNode)
        {
            sub_00000001404DCC80(reinterpret_cast<Object_00000001404DCC80*>(pNode->aSlot));
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --tMap.nCount;
            break;
        }
        ppLink = &pNode->pNext;
        pNode = pNext;
    }
}
struct Service_1412F30A0
{
    char unk0x00[0x20];
    Lock_1412F30A0* pLock;                 // 0x20
    char unk0x28[0x268 - 0x28];
    Object_141310500* pRelay;               // 0x268
    char unk0x270[0x3F8 - 0x270];
    Map_1412F30A0 tPeers;                  // 0x3F8
};

// Closes the connection to an address (IPv4 in the upper half, port in the lower) and forgets it.
// 0x00000001412F30A0
void sub_00000001412F30A0(Service_1412F30A0* pService, unsigned long long nAddress)
{
    Guard_1412F30A0 tGuard(pService->pLock);
    if (pService->pRelay)
        pService->pRelay->sub_0000000141310310(Address_1412BF430((int)(nAddress >> 32), (unsigned short)nAddress));
    Iterator_1412F30A0 tFound = Find_1412F30A0(pService->tPeers, nAddress);
    if (tFound.pNode)
    {
        tFound.pNode->pPeer->Close();
        Erase_1412F30A0(pService->tPeers, tFound);
    }
}
