#include <chrono>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*GetSystemTimeFn_141310820)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_141310820 g_0000000141C2D868;   // 0x0000000141C2D868
// The time since 1970.
inline std::chrono::nanoseconds Now_141310820()
{
    D2FileTimeStrc tFile;
    g_0000000141C2D868(&tFile);
    union { D2FileTimeStrc t; long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks(tValue.n);
    t -= Ticks(116444736000000000ll);
    return t;
}
inline unsigned int NowMilliseconds_141310820() { return (unsigned int)std::chrono::duration_cast<std::chrono::milliseconds>(Now_141310820()).count(); }
struct String_141310820
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_141310820()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        pData[0] = 0;
    }
    ~String_141310820()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Address_13463A0;
bool sub_00000001412BF540(Address_13463A0* self, Address_13463A0* other);   // 0x00000001412BF540
struct Host_1412BF8B0
{
    unsigned int GetAddress();   // 0x00000001412BF8B0
};
// A network address: a name, or an IPv4 address (kind 2), and a port.
struct Address_141310820
{
    int nKind;                              // 0x00
    String_141310820 tText;                // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34

    Address_141310820(unsigned int nAddress, unsigned short n)
    {
        nIPv4 = nAddress;
        nPort = n;
        nKind = 2;
    }
    unsigned int GetAddress() { return reinterpret_cast<Host_1412BF8B0*>(this)->GetAddress(); }
};
struct Key_1412EAAD0;
struct KeyHash_1412EAAD0
{
    unsigned long long operator()(const Key_1412EAAD0& tKey) const;   // 0x00000001412EAAD0
};
struct Node_141310820
{
    Node_141310820* pNext;                 // 0x00
    Address_141310820 tKey;                // 0x08
    Address_141310820 tReal;               // 0x40
    char unk0x78[4];                        // 0x78
    unsigned int nWhen;                     // 0x7C
    char unk0x80[8];                        // 0x80
    double dSent;                           // 0x88
    double dLost;                           // 0x90
};
struct Map_141310820
{
    unsigned long long nBuckets;            // 0x00
    Node_141310820** ppBuckets;            // 0x08
    unsigned long long nCount;              // 0x10

    Node_141310820* Find(const Address_141310820& t) const
    {
        Node_141310820* pFound = nullptr;
        if (ppBuckets)
        {
        const unsigned long long nHash = (*static_cast<const KeyHash_1412EAAD0*>(nullptr))(reinterpret_cast<const Key_1412EAAD0&>(t));
        Node_141310820** pp = &ppBuckets[(nBuckets - 1) & nHash];
        for (Node_141310820* p = *pp; p; p = p->pNext)
        {
            if (sub_00000001412BF540((Address_13463A0*)&t, (Address_13463A0*)&p->tKey))
                break;
            pp = &p->pNext;
        }
        pFound = *pp;
        }
        return pFound;
    }
};
struct Service_141310820
{
    char unk0x00[0x38];
    Map_141310820 tMap;                    // 0x38

    bool sub_0000000141310820(unsigned int* pAddress, unsigned short* pPort, bool bAnyTime);
};

// Replaces an IPv4 address and its port by the ones that the table has for them: not when most of what was sent is lost
// or when the entry is over a second old, unless bAnyTime is set.
// 0x0000000141310820
bool Service_141310820::sub_0000000141310820(unsigned int* pAddress, unsigned short* pPort, bool bAnyTime)
{
    Node_141310820* pNode = tMap.Find(Address_141310820(*pAddress, *pPort));
    if (!pNode || pNode->tReal.nKind != 2)
        return false;
    if (!bAnyTime)
    {
        if (pNode->dSent != 0.0 && pNode->dLost != 0.0 && pNode->dLost > pNode->dSent)
            return false;
        const unsigned int nNow = NowMilliseconds_141310820();
        if (!pNode->nWhen || nNow - pNode->nWhen >= 1000)
            return false;
    }
    if (!pNode->tReal.GetAddress() || !pNode->tReal.nPort)
        return false;
    *pAddress = pNode->tReal.GetAddress();
    *pPort = pNode->tReal.nPort;
    return *pAddress && *pPort;
}
