#include <new>
#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline bool LockWeak()
    {
        std::atomic<long>& a = *reinterpret_cast<std::atomic<long>*>(const_cast<long*>(&nUses));
        long n;
        do
        {
            n = a.load(std::memory_order_relaxed);
            if (n == 0)
                return false;
        } while (!a.compare_exchange_strong(n, n + 1));
        return true;
    }

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Owner_1413AB280
{
    virtual bool Lock();
    virtual void Unlock();
};

// A counted reference to the owner; a copy is taken only while the owner is still alive.
struct OwnerRef_1413AB280
{
    Owner_1413AB280* pObject;               // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    OwnerRef_1413AB280(Owner_1413AB280* p, RefCount_0000000140847080* pCount) : pObject(p), pRefCount(pCount) {}
    OwnerRef_1413AB280(const OwnerRef_1413AB280& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline OwnerRef_1413AB280(OwnerRef_1413AB280&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    __forceinline ~OwnerRef_1413AB280()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

extern void* g_0000000141803290[];   // 0x0000000141803290
struct Target_1413AB280
{
    virtual void Destroy(int nFlags);
};
// What to call once the frame is sent, kept inline behind its vtable: it holds the owner.
struct Bound_1413AB280
{
    OwnerRef_1413AB280 tOwner;
    __forceinline Bound_1413AB280(const OwnerRef_1413AB280& t) : tOwner(t) {}
    __forceinline Bound_1413AB280(Bound_1413AB280&& t) : tOwner(static_cast<OwnerRef_1413AB280&&>(t.tOwner)) {}
};
struct Callback_1413AB280
{
    unsigned long long aWords[5];

    __forceinline Callback_1413AB280(Bound_1413AB280 tBound)
    {
        new (aWords + 1) Bound_1413AB280(static_cast<Bound_1413AB280&&>(tBound));
        aWords[0] = (unsigned long long)g_0000000141803290;
    }
    __forceinline ~Callback_1413AB280()
    {
        Target_1413AB280* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1413AB280*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1413AB280*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Stream_1413AB280;
void sub_00000001413AA030(Stream_1413AB280* pStream, unsigned char nOpcode, const void* pData, unsigned long long nSize, Callback_1413AB280* pCallback);   // 0x00000001413AA030
// iblis: differs the data and its size, which the other unit has as plain pointers, and the callback by its own type here

struct Sink_1413AB280
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    bool bValue;                            // 0x179

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
// A console variable's setting.
struct Setting_1413AB280
{
    char pad00[0x38];
    Sink_1413AB280* pSink;                  // 0x38
};
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct D2FileTimeStrc
{
    unsigned long dwLowDateTime;            // 0x00
    unsigned long dwHighDateTime;           // 0x04
};
union ULARGE_INTEGER
{
    struct
    {
        unsigned long LowPart;
        unsigned long HighPart;
    };
    unsigned long long QuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

// Microseconds since 1970 from the system clock.
inline long long NowMicroseconds_1413AB280()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    const long long nNanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return nNanos / 1000ll;
}

struct Connection_1413AB280
{
    Setting_1413AB280* pPingCheck;          // 0x00
    char unk0x08[0x78];
    Owner_1413AB280* pOwner;                // 0x80
    RefCount_0000000140847080* pOwnerCount; // 0x88
    Stream_1413AB280* pStream;              // 0x90
    char unk0x98[0x30];
    long long nLastPing;                    // 0xC8
    unsigned int nMissed;                   // 0xD0
};
struct Pinger_1413AB280
{
    Connection_1413AB280* pConnection;      // 0x00
};
inline bool IsOn_1413AB280(const Setting_1413AB280* pSetting)
{
    if (pSetting->pSink && pSetting->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pSetting->pSink->bValue;
}

// Sends a ping (opcode 9, the time as its data) while the connection's owner is alive and can be locked. When more than
// three pings went unanswered it closes the owner instead. Returns whether the connection goes on.
// 0x00000001413AB280
bool sub_00000001413AB280(Pinger_1413AB280* pThis)
{
    if (!IsOn_1413AB280(pThis->pConnection->pPingCheck))
        return false;
    Connection_1413AB280* pConnection = pThis->pConnection;
    RefCount_0000000140847080* pCount = pConnection->pOwnerCount;
    Owner_1413AB280* pOwner = nullptr;
    if (pCount)
    {
        if (pCount->LockWeak())
            pOwner = pConnection->pOwner;
        else
            pCount = nullptr;
    }
    OwnerRef_1413AB280 tOwner(pOwner, pCount);
    bool bOn;
    if (tOwner.pObject && tOwner.pObject->Lock())
    {
        if (pThis->pConnection->nLastPing != 0 && pThis->pConnection->nMissed > 3)
        {
            tOwner.pObject->Unlock();
            return false;
        }
        ++pThis->pConnection->nMissed;
        pThis->pConnection->nLastPing = NowMicroseconds_1413AB280();
        Stream_1413AB280* pStream = pThis->pConnection->pStream;
        {
        Callback_1413AB280 tCallback((Bound_1413AB280(tOwner)));
        sub_00000001413AA030(pStream, 9, &pThis->pConnection->nLastPing, 8, &tCallback);
        }
        bOn = true;
    }
    else
        bOn = false;
    return bOn;
}
