// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

inline int NowMilliseconds()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000);
}

struct Text_141379330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_141379330() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000FULL; pData[0] = 0; }
    ~Text_141379330()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
// A network address: kind 2 is an IPv4 address with a port.
struct Address_141379330
{
    int nKind;                              // 0x00
    Text_141379330 tName;                   // 0x08
    unsigned int nAddress;                  // 0x30
    unsigned short nPort;                   // 0x34

    Address_141379330(unsigned int n, unsigned short nPortNumber) : nAddress(n), nPort(nPortNumber) { nKind = 2; }
    unsigned int GetAddress() const;   // 0x00000001413465A0
};
struct AddressHash_141379330
{
    unsigned long long operator()(const Address_141379330& tAddress) const;   // 0x0000000141379330
};
struct Address_13463A0;
bool sub_0000000141346230(Address_13463A0* pSelf, Address_13463A0* pOther);   // 0x0000000141346230
struct Entry_14139F680
{
    Address_141379330 tAddress;             // 0x00
    int n38;                                // 0x38
    int nTimestamp;                         // 0x3C
    char unk40[8];
    double fSent;                           // 0x48
    double fReceived;                       // 0x50
};
struct Node_14139F680
{
    Node_14139F680* pNext;                  // 0x00
    Address_141379330 tKey;                 // 0x08
    Entry_14139F680 tEntry;                 // 0x40
};
struct Map_14139F680
{
    unsigned long long nBuckets;            // 0x00
    Node_14139F680** ppBuckets;             // 0x08

    Node_14139F680** FindLink(const Address_141379330& tKey) const
    {
        const unsigned long long nHash = static_cast<const AddressHash_141379330*>(nullptr)->operator()(tKey);
        Node_14139F680** ppLink = &ppBuckets[(nBuckets - 1) & nHash];
        for (Node_14139F680* pNode = *ppLink; pNode && !sub_0000000141346230(reinterpret_cast<Address_13463A0*>(const_cast<Address_141379330*>(&tKey)), reinterpret_cast<Address_13463A0*>(&pNode->tKey)); pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    Node_14139F680* Find(const Address_141379330& tKey) const
    {
        Node_14139F680* pNode = nullptr;
        if (ppBuckets)
            pNode = *FindLink(tKey);
        return pNode;
    }
};
struct Relay_14139F680
{
    char unk00[0x38];
    Map_14139F680 tEntries;                 // 0x38

    bool sub_000000014139F680(unsigned int* pAddress, unsigned short* pPort, bool bAny);
};

// Replaces an address and port by the ones known for them, when those are fresh enough or any will do.
// 0x000000014139F680
bool Relay_14139F680::sub_000000014139F680(unsigned int* pAddress, unsigned short* pPort, bool bAny)
{
    const Node_14139F680* pNode = tEntries.Find(Address_141379330(*pAddress, *pPort));
    if (!pNode)
        return false;
    const Entry_14139F680& tEntry = pNode->tEntry;
    if (tEntry.tAddress.nKind != 2)
        return false;
    if (!bAny)
    {
        if (tEntry.fSent != 0.0 && tEntry.fReceived != 0.0 && tEntry.fReceived > tEntry.fSent)
            return false;
        const int nNow = NowMilliseconds();
        if (tEntry.nTimestamp == 0 || (unsigned int)(nNow - tEntry.nTimestamp) >= 1000)
            return false;
    }
    if (tEntry.tAddress.GetAddress() == 0 || tEntry.tAddress.nPort == 0)
        return false;
    *pAddress = tEntry.tAddress.GetAddress();
    *pPort = tEntry.tAddress.nPort;
    return *pAddress != 0 && *pPort != 0;
}
