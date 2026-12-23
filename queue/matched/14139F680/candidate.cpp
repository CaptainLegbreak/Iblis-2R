#include <chrono>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*GetSystemTimeFn_14139F680)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_14139F680 g_0000000141D1CA40;   // 0x0000000141D1CA40
// The time since 1970.
inline std::chrono::nanoseconds Now_14139F680()
{
    D2FileTimeStrc tFile;
    g_0000000141D1CA40(&tFile);
    union { D2FileTimeStrc t; long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks(tValue.n);
    t -= Ticks(116444736000000000ll);
    return t;
}
inline unsigned int NowMilliseconds_14139F680() { return (unsigned int)std::chrono::duration_cast<std::chrono::milliseconds>(Now_14139F680()).count(); }
struct String_14139F680
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_14139F680()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        pData[0] = 0;
    }
    ~String_14139F680()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Address_13463A0;
bool sub_0000000141346230(Address_13463A0* self, Address_13463A0* other);   // 0x0000000141346230
struct Host_1413465A0
{
    unsigned int GetAddress();   // 0x00000001413465A0
};
// A network address: a name, or an IPv4 address (kind 2), and a port.
struct Address_14139F680
{
    int nKind;                              // 0x00
    String_14139F680 tText;                // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34

    Address_14139F680(unsigned int nAddress, unsigned short n)
    {
        nIPv4 = nAddress;
        nPort = n;
        nKind = 2;
    }
    unsigned int GetAddress() { return reinterpret_cast<Host_1413465A0*>(this)->GetAddress(); }
};
struct Key_141379330;
struct KeyHash_141379330
{
    unsigned long long operator()(const Key_141379330& tKey) const;   // 0x0000000141379330
};
struct Node_14139F680
{
    Node_14139F680* pNext;                 // 0x00
    Address_14139F680 tKey;                // 0x08
    Address_14139F680 tReal;               // 0x40
    char unk0x78[4];                        // 0x78
    unsigned int nWhen;                     // 0x7C
    char unk0x80[8];                        // 0x80
    double dSent;                           // 0x88
    double dLost;                           // 0x90
};
struct Map_14139F680
{
    unsigned long long nBuckets;            // 0x00
    Node_14139F680** ppBuckets;            // 0x08
    unsigned long long nCount;              // 0x10

    Node_14139F680* Find(const Address_14139F680& t) const
    {
        Node_14139F680* pFound = nullptr;
        if (ppBuckets)
        {
        const unsigned long long nHash = (*static_cast<const KeyHash_141379330*>(nullptr))(reinterpret_cast<const Key_141379330&>(t));
        Node_14139F680** pp = &ppBuckets[(nBuckets - 1) & nHash];
        for (Node_14139F680* p = *pp; p; p = p->pNext)
        {
            if (sub_0000000141346230((Address_13463A0*)&t, (Address_13463A0*)&p->tKey))
                break;
            pp = &p->pNext;
        }
        pFound = *pp;
        }
        return pFound;
    }
};
struct Service_14139F680
{
    char unk0x00[0x38];
    Map_14139F680 tMap;                    // 0x38

    bool sub_000000014139F680(unsigned int* pAddress, unsigned short* pPort, bool bAnyTime);
};

// Replaces an IPv4 address and its port by the ones that the table has for them: not when most of what was sent is lost
// or when the entry is over a second old, unless bAnyTime is set.
// 0x000000014139F680
bool Service_14139F680::sub_000000014139F680(unsigned int* pAddress, unsigned short* pPort, bool bAnyTime)
{
    Node_14139F680* pNode = tMap.Find(Address_14139F680(*pAddress, *pPort));
    if (!pNode || pNode->tReal.nKind != 2)
        return false;
    if (!bAnyTime)
    {
        if (pNode->dSent != 0.0 && pNode->dLost != 0.0 && pNode->dLost > pNode->dSent)
            return false;
        const unsigned int nNow = NowMilliseconds_14139F680();
        if (!pNode->nWhen || nNow - pNode->nWhen >= 1000)
            return false;
    }
    if (!pNode->tReal.GetAddress() || !pNode->tReal.nPort)
        return false;
    *pAddress = pNode->tReal.GetAddress();
    *pPort = pNode->tReal.nPort;
    return *pAddress && *pPort;
}
