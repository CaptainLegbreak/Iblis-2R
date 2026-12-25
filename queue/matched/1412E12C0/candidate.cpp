// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412E12C0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E12C0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_1412E12C0* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412E12C0*>(nTagged & ~1ull) : reinterpret_cast<Target_1412E12C0*>(this);
    }
    ~Callback_1412E12C0()
    {
        if (Target_1412E12C0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Empty_1412E12C0 : Callback_1412E12C0
{
    Empty_1412E12C0()
    {
        nTagged = 1;
        for (int i = 0; i < 8; ++i)
            reinterpret_cast<int*>(aStorage)[i] = 0;
    }
};
extern void* g_0000000141712010[];   // 0x0000000141712010
extern "C" unsigned long long strlen(const char* szText);
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
// Blizzard's string with its 16-byte inline buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the inline buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    void* assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    void assign(const char* szText)
    {
        unsigned long long nLength = 0;
        if (*szText)
            nLength = strlen(szText);
        assign(szText, nLength);
    }
};
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
inline String_1400357E0* GetEmptyStringAlreadyInited() { return reinterpret_cast<String_1400357E0*>(g_0000000141CFBD30); }

inline String_1400357E0* CreateString()
{
    void* const p = GetAllocator()->Allocate(sizeof(String_1400357E0), 0x10);
    if (!p)
        return nullptr;
    return ::new (p) String_1400357E0;
}
struct Object_14137A6B0
{
    const void* pVtbl;                      // 0x00
    char tUnknownFields[0x28];              // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nInviteId;           // 0x38
    String_1400357E0* pReason;              // 0x40

    Object_14137A6B0();   // 0x000000014137A6B0
};
struct RejectInviteRequest_1412E12C0 : Object_14137A6B0
{
    RejectInviteRequest_1412E12C0() { pVtbl = g_0000000141712010; }
    ~RejectInviteRequest_1412E12C0();   // 0x000000014137A710
    void set_invite_id(unsigned long long n)
    {
        aHasBits[0] |= 1;
        nInviteId = n;
    }
    void set_reason(const char* szText)
    {
        aHasBits[0] |= 2;
        if (pReason == GetEmptyStringAlreadyInited())
            pReason = CreateString();
        pReason->assign(szText);
    }
};

struct ILock_1412E12C0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412E12C0
{
    ILock_1412E12C0* pLock;

    Guard_1412E12C0(ILock_1412E12C0* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_1412E12C0() { pLock->Unlock(); }
};
struct Node_1404A9D50
{
    Node_1404A9D50* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    int nState;                                 // 0x10
};
struct Iterator_1404A9D50
{
    Node_1404A9D50* pNode;                      // 0x00
    Node_1404A9D50** ppBucket;                  // 0x08
    Node_1404A9D50** ppEnd;                     // 0x10
};
struct Map_1404A9D50
{
    unsigned long long nBuckets;                // 0x00
    Node_1404A9D50** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    static unsigned long long Hash(unsigned long long x)
    {
        x ^= x >> 33;
        x *= 0xff51afd7ed558ccdULL;
        x ^= x >> 33;
        x *= 0xc4ceb9fe1a85ec53ULL;
        x ^= x >> 33;
        return x;
    }
    __forceinline static Node_1404A9D50** FindLink(Node_1404A9D50** ppLink, unsigned long long nKey)
    {
        for (Node_1404A9D50* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    __forceinline Iterator_1404A9D50 Find(unsigned long long nKey)
    {
        Iterator_1404A9D50 tResult;
        const unsigned long long nCount = nBuckets;
        if (!ppBuckets)
        {
            tResult.pNode = nullptr;
            tResult.ppBucket = ppBuckets + nCount;
            tResult.ppEnd = ppBuckets + nCount;
            return tResult;
        }
        // non-original: an empty loop (no code is left of it), for the choice of registers
        for (int nOnce = 1; nOnce < 2; ++nOnce) {}
        Node_1404A9D50** ppBucket = &ppBuckets[Hash(nKey) & (nCount - 1)];
        Node_1404A9D50* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            ppBucket = ppBuckets + nCount;
        tResult.pNode = pNode;
        tResult.ppBucket = ppBucket;
        tResult.ppEnd = ppBuckets + nCount;
        return tResult;
    }
    Iterator_1404A9D50 Erase(Iterator_1404A9D50 tWhere);   // 0x00000001404A9D50
};

struct Invite_1404A9D50
{
    void* pNext;                            // 0x00
    unsigned long long nKey;                // 0x08
    int nExpires;                           // 0x10
};
struct D2FileTimeStrc
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
union ULARGE_INTEGER
{
    struct
    {
        unsigned long LowPart;
        unsigned long HighPart;
    };
    unsigned long long QuadPart;
};
// Seconds since 1970.
inline int GetUnixTime()
{
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    ULARGE_INTEGER tStamp;
    tStamp.HighPart = tTime.dwHighDateTime;
    tStamp.LowPart = tTime.dwLowDateTime;
    const long long nNanoseconds = (long long)(tStamp.QuadPart * 100 + 0x5E6684F4B3960000ull);
    return (int)(nNanoseconds / 1000000000);
}
struct Client_1412E12C0
{
    void* pVtbl;                            // 0x00
    void* aUnknown[3];

    void RejectInvite(RejectInviteRequest_1412E12C0* pRequest, const Callback_1412E12C0& tHandler);   // 0x0000000141372750
};
struct LobbyV1Impl
{
    void* pVtbl;                            // 0x00
    Client_1412E12C0 tClient;               // 0x08
    ILock_1412E12C0* pLock;                 // 0x28
    char unk0x30[0x40];
    bool bConnected;                        // 0x70
    char unk0x71[0xB0 - 0x78];
    Map_1404A9D50 tInvites;                 // 0xB0

    void DeclineLobbyInvite(unsigned long long nInviteId, const char* szReason);
};

// 0x00000001412E12C0
void LobbyV1Impl::DeclineLobbyInvite(unsigned long long nInviteId, const char* szReason)
{
    Guard_1412E12C0 tGuard(pLock);
    if (!bConnected)
        return;
    Iterator_1404A9D50 tFound = tInvites.Find(nInviteId);
    if (!tFound.pNode)
        return;
    const int nExpires = reinterpret_cast<Invite_1404A9D50*>(tFound.pNode)->nExpires;
    tInvites.Erase(tFound);
    if (nExpires < GetUnixTime())
        return;
    RejectInviteRequest_1412E12C0 tRequest;
    tRequest.set_invite_id(nInviteId);
    if (szReason)
        tRequest.set_reason(szReason);
    tClient.RejectInvite(&tRequest, Empty_1412E12C0());
}
