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

struct Owner_14131C2E0
{
    virtual bool Lock();
    virtual void Unlock();
};

// A counted reference to the owner; a copy is taken only while the owner is still alive.
struct OwnerRef_14131C2E0
{
    Owner_14131C2E0* pObject;               // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    OwnerRef_14131C2E0(Owner_14131C2E0* p, RefCount_00000001407D5F40* pCount) : pObject(p), pRefCount(pCount) {}
    OwnerRef_14131C2E0(const OwnerRef_14131C2E0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline OwnerRef_14131C2E0(OwnerRef_14131C2E0&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    __forceinline ~OwnerRef_14131C2E0()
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
struct Target_14131C2E0
{
    virtual void Destroy(int nFlags);
};
// What to call once the frame is sent, kept inline behind its vtable: it holds the owner.
struct Bound_14131C2E0
{
    OwnerRef_14131C2E0 tOwner;
    __forceinline Bound_14131C2E0(const OwnerRef_14131C2E0& t) : tOwner(t) {}
    __forceinline Bound_14131C2E0(Bound_14131C2E0&& t) : tOwner(static_cast<OwnerRef_14131C2E0&&>(t.tOwner)) {}
};
struct Callback_14131C2E0
{
    unsigned long long aWords[5];

    __forceinline Callback_14131C2E0(Bound_14131C2E0 tBound)
    {
        new (aWords + 1) Bound_14131C2E0(static_cast<Bound_14131C2E0&&>(tBound));
        aWords[0] = (unsigned long long)g_00000001417161C0;
    }
    __forceinline ~Callback_14131C2E0()
    {
        Target_14131C2E0* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_14131C2E0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_14131C2E0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Stream_14131C2E0;
void sub_000000014131B2F0(Stream_14131C2E0* pStream, unsigned char nOpcode, const void* pData, unsigned long long nSize, Callback_14131C2E0* pCallback);   // 0x000000014131B2F0
// iblis: differs the data and its size, which the other unit has as plain pointers, and the callback by its own type here

struct Connection_14131C2E0
{
    char unk0x00[0x80];
    Owner_14131C2E0* pOwner;                // 0x80
    RefCount_00000001407D5F40* pOwnerCount; // 0x88
    Stream_14131C2E0* pStream;              // 0x90
};
struct Closer_14131C2E0
{
    Connection_14131C2E0* pConnection;      // 0x00
};

// Sends the closing frame (opcode 8, no data) while the connection's owner is alive and can be locked.
// 0x000000014131C2E0
void sub_000000014131C2E0(Closer_14131C2E0* pThis)
{
    Connection_14131C2E0* pConnection = pThis->pConnection;
    RefCount_00000001407D5F40* pCount = pConnection->pOwnerCount;
    if (pCount && pCount->LockWeak())
    {
        OwnerRef_14131C2E0 tOwner(pConnection->pOwner, pCount);
        if (tOwner.pObject && tOwner.pObject->Lock())
        {
            {
                Stream_14131C2E0* pStream = pThis->pConnection->pStream;
                Callback_14131C2E0 tCallback((Bound_14131C2E0(tOwner)));
                sub_000000014131B2F0(pStream, 8, nullptr, 0, &tCallback);
            }
            tOwner.pObject->Unlock();
        }
    }
}
