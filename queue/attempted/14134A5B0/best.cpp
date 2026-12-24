#include <atomic>
#include "D2R/Allocator.h"
struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts(const void* p) : nUses(1), nWeaks(1) { pVtbl = p; }
    __forceinline void ReleaseWeak()
    {
        if (nWeaks.fetch_add(-1) == 1)
            ((CountsVirtual*)this)->DeleteThis();
    }
};
template <class T> struct Weak
{
    T* pObject;                             // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline Weak() : pObject(nullptr), pCounts(nullptr) {}
    __forceinline Weak(const Weak& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts)
            pCounts->nWeaks.fetch_add(1);
    }
    __forceinline Weak(Weak&& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        t.pObject = nullptr;
        t.pCounts = nullptr;
            for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: it settles which registers the callback is copied through
    }
    __forceinline ~Weak()
    {
        if (pCounts)
            pCounts->ReleaseWeak();
    }
    __forceinline void Set(T* p, Counts* c)
    {
        if (c)
            c->nWeaks.fetch_add(1);
        Counts* const pOld = pCounts;
        pObject = p;
        pCounts = c;
        if (pOld)
            pOld->ReleaseWeak();
    }
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern void* g_00000001417F9F28[];   // 0x00000001417F9F28
extern void* g_00000001417F9FD8[];   // 0x00000001417F9FD8
struct IPayload
{
    virtual void Destroy(int nFlags);
};
struct Pair
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    __forceinline Pair(const Pair& t) : pFirst(t.pFirst), pSecond(t.pSecond) {}
};
// Who is told when the job is done.
struct OnSent
{
    Weak<void> tOwner;                      // 0x00
    Pair tTarget;                           // 0x10

    __forceinline OnSent(const OnSent& t) : tOwner(t.tOwner), tTarget(t.tTarget) {}
    __forceinline OnSent(OnSent&& t) : tOwner((Weak<void>&&)t.tOwner), tTarget(t.tTarget) {}
};
struct Callable
{
    void** pVtbl;                           // 0x00
    OnSent tFunction;                       // 0x08

    __forceinline Callable(OnSent&& t) : tFunction((OnSent&&)t) { pVtbl = g_00000001417F9F28; }
};
// A callable, in place or on the heap (bit 0 of the first word).
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
    __forceinline Payload_1413832F0(OnSent t) { new (this) Callable((OnSent&&)t); }
    __forceinline ~Payload_1413832F0()
    {
        IPayload* pObject = (*(unsigned char*)&nValue & 1) ? (IPayload*)(nValue & ~1ull) : (IPayload*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct ByteVector_140104BA0
{
    unsigned char* pBegin;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
unsigned char* sub_000000014024D890(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x000000014024D890
struct Array_1401048D0;
void sub_0000000140644C80(Array_1401048D0* pArray, unsigned long long nCapacity);   // 0x0000000140644C80
struct Bytes : ByteVector_140104BA0
{
    __forceinline Bytes() { pBegin = nullptr; nSize = 0; nCapacity = 0; }
    __forceinline void Append(const unsigned char* pFirst, const unsigned char* pLast) { sub_000000014024D890(this, pBegin + nSize, pFirst, pLast); }
};
// Bytes to be sent.
struct Job
{
    Weak<Job> tSelf;                        // 0x00
    Bytes tBytes;                           // 0x10
    Payload_1413832F0 tDone;                // 0x28

    __forceinline Job(const Payload_1413832F0& t, const unsigned char* pData, unsigned long long nSize) : tDone(t)
    {
        sub_0000000140644C80((Array_1401048D0*)&tBytes, nSize);
        tBytes.Append(pData, pData + nSize);
    }
};
struct CountedJob : Counts
{
    Job tJob;                               // 0x10

    __forceinline CountedJob(const unsigned char* const& pData, const unsigned long long& nSize, const OnSent& t) : Counts(g_00000001417F9FD8), tJob(t, pData, nSize) {}
    static __forceinline void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct SharedJob
{
    Job* pObject;                           // 0x00
    Counts* pCounts;                        // 0x08
};

// Makes a shared job of bytes to send.
// 0x000000014134A5B0
SharedJob* sub_000000014134A5B0(SharedJob* pResult, const unsigned char* const& pData, const unsigned long long& nSize, const OnSent& tDone)
{
    CountedJob* const pNew = new CountedJob(pData, nSize, tDone);
    Job* const pJob = &pNew->tJob;
    pResult->pObject = pJob;
    pResult->pCounts = pNew;
    if (pJob)
        pJob->tSelf.Set(pJob, pNew);
    return pResult;
}
