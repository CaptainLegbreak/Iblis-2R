#include <new>
#include <atomic>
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

struct Owner_1413AB140
{
    virtual bool Lock();
    virtual void Unlock();
};

// A counted reference to the owner; a copy is taken only while the owner is still alive.
struct OwnerRef_1413AB140
{
    Owner_1413AB140* pObject;               // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    OwnerRef_1413AB140(Owner_1413AB140* p, RefCount_0000000140847080* pCount) : pObject(p), pRefCount(pCount) {}
    OwnerRef_1413AB140(const OwnerRef_1413AB140& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline OwnerRef_1413AB140(OwnerRef_1413AB140&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    __forceinline ~OwnerRef_1413AB140()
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
struct Target_1413AB140
{
    virtual void Destroy(int nFlags);
};
// What to call once the frame is sent, kept inline behind its vtable: it holds the owner.
struct Bound_1413AB140
{
    OwnerRef_1413AB140 tOwner;
    __forceinline Bound_1413AB140(const OwnerRef_1413AB140& t) : tOwner(t) {}
    __forceinline Bound_1413AB140(Bound_1413AB140&& t) : tOwner(static_cast<OwnerRef_1413AB140&&>(t.tOwner)) {}
};
struct Callback_1413AB140
{
    unsigned long long aWords[5];

    __forceinline Callback_1413AB140(Bound_1413AB140 tBound)
    {
        new (aWords + 1) Bound_1413AB140(static_cast<Bound_1413AB140&&>(tBound));
        aWords[0] = (unsigned long long)g_0000000141803290;
    }
    __forceinline ~Callback_1413AB140()
    {
        Target_1413AB140* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1413AB140*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1413AB140*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Stream_1413AB140;
void sub_00000001413AA030(Stream_1413AB140* pStream, unsigned char nOpcode, const void* pData, unsigned long long nSize, Callback_1413AB140* pCallback);   // 0x00000001413AA030
// iblis: differs the data and its size, which the other unit has as plain pointers, and the callback by its own type here

struct Connection_1413AB140
{
    char unk0x00[0x80];
    Owner_1413AB140* pOwner;                // 0x80
    RefCount_0000000140847080* pOwnerCount; // 0x88
    Stream_1413AB140* pStream;              // 0x90
};
struct Closer_1413AB140
{
    Connection_1413AB140* pConnection;      // 0x00
};

// Sends the closing frame (opcode 8, no data) while the connection's owner is alive and can be locked.
// 0x00000001413AB140
void sub_00000001413AB140(Closer_1413AB140* pThis)
{
    Connection_1413AB140* pConnection = pThis->pConnection;
    RefCount_0000000140847080* pCount = pConnection->pOwnerCount;
    if (pCount && pCount->LockWeak())
    {
        OwnerRef_1413AB140 tOwner(pConnection->pOwner, pCount);
        if (tOwner.pObject && tOwner.pObject->Lock())
        {
            {
                Stream_1413AB140* pStream = pThis->pConnection->pStream;
                Callback_1413AB140 tCallback((Bound_1413AB140(tOwner)));
                sub_00000001413AA030(pStream, 8, nullptr, 0, &tCallback);
            }
            tOwner.pObject->Unlock();
        }
    }
}
