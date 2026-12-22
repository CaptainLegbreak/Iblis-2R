#include <utility>

struct Storage_1400781C0
{
    unsigned long long aWords[5];
};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The callable a callback holds (inline, or on the heap with bit 0 of the first word set).
struct Target_140C32000
{
    virtual void Destroy(int bFree);
};

struct Half_140C32000
{
    unsigned long long a[2];
};

// The functor this callback is assigned: 0x18 bytes of captures.
struct Functor_140C32000
{
    unsigned long long n00;                 // 0x00
    Half_140C32000 t08;                     // 0x08
};

// The functor stored inline in a callback, behind the vtable of its holder.
struct Holder_140C32000
{
    const void* pVtbl;
    Functor_140C32000 tFunctor;
};
extern void* g_000000014178E778[];   // 0x000000014178E778

// A type-erased callback: 0x28 bytes of storage, copied by 0x1400781C0 and moved by 0x14008F8C0.
struct Callback_140C32000 : Storage_1400781C0
{
    Callback_140C32000(const Callback_140C32000& tSource)
    {
        aWords[0] = 1;
        sub_00000001400781C0(this, const_cast<Callback_140C32000*>(&tSource));
    }
    Callback_140C32000(Callback_140C32000&& tSource)
    {
        aWords[0] = 1;
        sub_000000014008F8C0(aWords, tSource.aWords);
    }
    ~Callback_140C32000()
    {
        Reset();
    }
    void Reset()
    {
        Target_140C32000* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_140C32000*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_140C32000*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_140C32000& MoveAssign(Callback_140C32000&& tSource)
    {
        Reset();
        sub_000000014008F8C0(aWords, tSource.aWords);
        return *this;
    }
    Callback_140C32000()
    {
    }
    Callback_140C32000& operator=(const Functor_140C32000& tFunctor);
};

// Assigns a functor: builds a callback holding it, then swaps it in.
// 0x0000000140C32000
Callback_140C32000& Callback_140C32000::operator=(const Functor_140C32000& tFunctor)
{
    Callback_140C32000 tCopy;
    Holder_140C32000* pHolder = reinterpret_cast<Holder_140C32000*>(tCopy.aWords);
    pHolder->tFunctor.n00 = tFunctor.n00;
    pHolder->tFunctor.t08 = tFunctor.t08;
    pHolder->pVtbl = g_000000014178E778;
    Callback_140C32000 tTemp(std::move(tCopy));
    tCopy.MoveAssign(std::move(*this));
    MoveAssign(std::move(tTemp));
    return *this;
}
