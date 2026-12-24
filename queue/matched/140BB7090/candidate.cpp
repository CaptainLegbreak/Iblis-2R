#include <utility>

struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The callable a callback holds (inline, or on the heap with bit 0 of the first word set).
struct Target_140BB7090
{
    virtual void Destroy(int bFree);
};

struct Half_140BB7090
{
    unsigned long long a[2];
};

// The functor this callback is assigned: 0x18 bytes of captures.
struct Functor_140BB7090
{
    unsigned long long n00;                 // 0x00
    Half_140BB7090 t08;                     // 0x08
};

// The functor stored inline in a callback, behind the vtable of its holder.
struct Holder_140BB7090
{
    const void* pVtbl;
    Functor_140BB7090 tFunctor;
};
extern void* g_00000001416A1258[];   // 0x00000001416A1258

// A type-erased callback: 0x28 bytes of storage, copied by 0x14006E5A0 and moved by 0x14007FF80.
struct Callback_140BB7090 : Storage_14006E5A0
{
    Callback_140BB7090(const Callback_140BB7090& tSource)
    {
        aWords[0] = 1;
        sub_000000014006E5A0(this, const_cast<Callback_140BB7090*>(&tSource));
    }
    Callback_140BB7090(Callback_140BB7090&& tSource)
    {
        aWords[0] = 1;
        sub_000000014007FF80(aWords, tSource.aWords);
    }
    ~Callback_140BB7090()
    {
        Reset();
    }
    void Reset()
    {
        Target_140BB7090* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_140BB7090*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_140BB7090*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_140BB7090& MoveAssign(Callback_140BB7090&& tSource)
    {
        Reset();
        sub_000000014007FF80(aWords, tSource.aWords);
        return *this;
    }
    Callback_140BB7090()
    {
    }
    Callback_140BB7090& operator=(const Functor_140BB7090& tFunctor);
};

// Assigns a functor: builds a callback holding it, then swaps it in.
// 0x0000000140BB7090
Callback_140BB7090& Callback_140BB7090::operator=(const Functor_140BB7090& tFunctor)
{
    Callback_140BB7090 tCopy;
    Holder_140BB7090* pHolder = reinterpret_cast<Holder_140BB7090*>(tCopy.aWords);
    pHolder->tFunctor.n00 = tFunctor.n00;
    pHolder->tFunctor.t08 = tFunctor.t08;
    pHolder->pVtbl = g_00000001416A1258;
    Callback_140BB7090 tTemp(std::move(tCopy));
    tCopy.MoveAssign(std::move(*this));
    MoveAssign(std::move(tTemp));
    return *this;
}
