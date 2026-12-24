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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

class RefCount_00000001407D5F40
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

struct Owner_14131C420
{
    virtual bool Lock();
    virtual void Unlock();
};

// A counted reference to the owner; a copy is taken only while the owner is still alive.
struct OwnerRef_14131C420
{
    Owner_14131C420* pObject;               // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    OwnerRef_14131C420(Owner_14131C420* p, RefCount_00000001407D5F40* pCount) : pObject(p), pRefCount(pCount) {}
    OwnerRef_14131C420(const OwnerRef_14131C420& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline OwnerRef_14131C420(OwnerRef_14131C420&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    __forceinline ~OwnerRef_14131C420()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

extern void* g_00000001417161C0[];   // 0x00000001417161C0
struct Target_14131C420
{
    virtual void Destroy(int nFlags);
};
// What to call once the frame is sent, kept inline behind its vtable: it holds the owner.
struct Bound_14131C420
{
    OwnerRef_14131C420 tOwner;
    __forceinline Bound_14131C420(const OwnerRef_14131C420& t) : tOwner(t) {}
    __forceinline Bound_14131C420(Bound_14131C420&& t) : tOwner(static_cast<OwnerRef_14131C420&&>(t.tOwner)) {}
};
struct Callback_14131C420
{
    unsigned long long aWords[5];

    __forceinline Callback_14131C420(Bound_14131C420 tBound)
    {
        new (aWords + 1) Bound_14131C420(static_cast<Bound_14131C420&&>(tBound));
        aWords[0] = (unsigned long long)g_00000001417161C0;
    }
    __forceinline ~Callback_14131C420()
    {
        Target_14131C420* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_14131C420*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_14131C420*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Stream_14131C420;
void sub_000000014131B2F0(Stream_14131C420* pStream, unsigned char nOpcode, const void* pData, unsigned long long nSize, Callback_14131C420* pCallback);   // 0x000000014131B2F0
// iblis: differs the data and its size, which the other unit has as plain pointers, and the callback by its own type here

struct Sink_14131C420
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    bool bValue;                            // 0x179

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
// A console variable's setting.
struct Setting_14131C420
{
    char pad00[0x38];
    Sink_14131C420* pSink;                  // 0x38
};
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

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
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

// Microseconds since 1970 from the system clock.
inline long long NowMicroseconds_14131C420()
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    const long long nNanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return nNanos / 1000ll;
}

struct Connection_14131C420
{
    Setting_14131C420* pPingCheck;          // 0x00
    char unk0x08[0x78];
    Owner_14131C420* pOwner;                // 0x80
    RefCount_00000001407D5F40* pOwnerCount; // 0x88
    Stream_14131C420* pStream;              // 0x90
    char unk0x98[0x30];
    long long nLastPing;                    // 0xC8
    unsigned int nMissed;                   // 0xD0
};
struct Pinger_14131C420
{
    Connection_14131C420* pConnection;      // 0x00
};
inline bool IsOn_14131C420(const Setting_14131C420* pSetting)
{
    if (pSetting->pSink && pSetting->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pSetting->pSink->bValue;
}

// Sends a ping (opcode 9, the time as its data) while the connection's owner is alive and can be locked. When more than
// three pings went unanswered it closes the owner instead. Returns whether the connection goes on.
// 0x000000014131C420
bool sub_000000014131C420(Pinger_14131C420* pThis)
{
    if (!IsOn_14131C420(pThis->pConnection->pPingCheck))
        return false;
    Connection_14131C420* pConnection = pThis->pConnection;
    RefCount_00000001407D5F40* pCount = pConnection->pOwnerCount;
    Owner_14131C420* pOwner = nullptr;
    if (pCount)
    {
        if (pCount->LockWeak())
            pOwner = pConnection->pOwner;
        else
            pCount = nullptr;
    }
    OwnerRef_14131C420 tOwner(pOwner, pCount);
    bool bOn;
    if (tOwner.pObject && tOwner.pObject->Lock())
    {
        if (pThis->pConnection->nLastPing != 0 && pThis->pConnection->nMissed > 3)
        {
            tOwner.pObject->Unlock();
            return false;
        }
        ++pThis->pConnection->nMissed;
        pThis->pConnection->nLastPing = NowMicroseconds_14131C420();
        Stream_14131C420* pStream = pThis->pConnection->pStream;
        {
        Callback_14131C420 tCallback((Bound_14131C420(tOwner)));
        sub_000000014131B2F0(pStream, 9, &pThis->pConnection->nLastPing, 8, &tCallback);
        }
        bOn = true;
    }
    else
        bOn = false;
    return bOn;
}
