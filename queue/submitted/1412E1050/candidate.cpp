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

// Blizzard's string with its 16-byte inline buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the inline buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Fll;
        *pData = 0;
    }
    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412E1050
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E1050
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_1412E1050* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412E1050*>(nTagged & ~1ull) : reinterpret_cast<Target_1412E1050*>(this);
    }
    ~Callback_1412E1050()
    {
        if (Target_1412E1050* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct LobbyV1Impl;
struct Impl_1412E1050
{
    LobbyV1Impl* pLobby;                    // 0x00
    unsigned long long nRequest;            // 0x08
};
// The captured words as the caller makes them, 16-byte aligned (the original loads both with one movaps).
struct alignas(16) Capture_1412E1050 : Impl_1412E1050
{
    Capture_1412E1050(LobbyV1Impl* p, unsigned long long n) { pLobby = p; nRequest = n; }
};
struct ImplBase_1412E1050
{
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Forward();   // 0x00000001412E3DB0
    virtual void* MoveTo(void* pTo);   // 0x000000014005F0C0
    virtual void* CopyTo(void* pTo);   // 0x00000001412E3D70
};
struct Functor_1412E1050 : ImplBase_1412E1050, Impl_1412E1050
{
    Functor_1412E1050(const Impl_1412E1050& t) : Impl_1412E1050(t) {}
};
struct Handler_1412E1050 : Callback_1412E1050
{
    Handler_1412E1050(const Impl_1412E1050& t) { ::new ((void*)&nTagged) Functor_1412E1050(t); }
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern const char g_0000000141711E98[];   // 0x0000000141711E98
struct GenericRequest_1412E1050
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nLobbyId;            // 0x38

    GenericRequest_1412E1050()
    {
        nCachedSize = 0;
        nLobbyId = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pVtbl = g_0000000141711E98;
    }
    ~GenericRequest_1412E1050();   // 0x000000014137A430
    void set_lobby_id(unsigned long long n)
    {
        aHasBits[0] |= 1;
        nLobbyId = n;
    }
};

struct ILock_1412E1050
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412E1050
{
    ILock_1412E1050* pLock;

    Guard_1412E1050(ILock_1412E1050* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_1412E1050() { pLock->Unlock(); }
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
struct Client_1412E1050
{
    void* pVtbl;                            // 0x00
    void* aUnknown[3];

    void AcceptLobbyInvite(GenericRequest_1412E1050* pRequest, Callback_1412E1050& tHandler);   // 0x0000000141372640
};
struct Listener_1412E1050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void OnError(unsigned long long nRequest, unsigned long long nError, const char* szText);
};
struct LobbyV1Impl
{
    void* pVtbl;                            // 0x00
    Client_1412E1050 tClient;               // 0x08
    ILock_1412E1050* pLock;                 // 0x28
    Listener_1412E1050 tListener;           // 0x30
    char unk0x38[0x38];
    bool bConnected;                        // 0x70
    char unk0x71[0xB0 - 0x78];
    Map_1404A9D50 tInvites;                 // 0xB0

    void AcceptLobbyInvite(unsigned long long nRequest, unsigned long long nInviteId);
};

// 0x00000001412E1050
void LobbyV1Impl::AcceptLobbyInvite(unsigned long long nRequest, unsigned long long nInviteId)
{
    Guard_1412E1050 tGuard(pLock);
    if (!bConnected)
    {
        tListener.OnError(nRequest, 0x50000000Cull, "[INTERNAL] Not Connected");
        return;
    }
    Iterator_1404A9D50 tFound = tInvites.Find(nInviteId);
    if (tFound.pNode && reinterpret_cast<Invite_1404A9D50*>(tFound.pNode)->nExpires >= GetUnixTime())
    {
        tInvites.Erase(tFound);
        GenericRequest_1412E1050 tRequest;
        tRequest.set_lobby_id(nInviteId);
        tClient.AcceptLobbyInvite(&tRequest, Handler_1412E1050(Capture_1412E1050(this, nRequest)));
    }
    else
        tListener.OnError(nRequest, 0x500000007ull, "[INTERNAL] Invalid Invite");
}
