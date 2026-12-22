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
struct Target_140518940
{
    virtual void Destroy(int bFree);
};

struct Half_140518940
{
    unsigned long long a[2];
};

// The functor this callback is assigned: 0x20 bytes of captures.
struct Functor_140518940
{
    Half_140518940 t00;                     // 0x00
    Half_140518940 t10;                     // 0x10
};

// The functor stored inline in a callback, behind the vtable of its holder.
struct Holder_140518940
{
    const void* pVtbl;
    Functor_140518940 tFunctor;
};
extern void* g_0000000141737D18[];   // 0x0000000141737D18

// A type-erased callback: 0x28 bytes of storage, copied by 0x1400781C0 and moved by 0x14008F8C0.
struct Callback_140518940 : Storage_1400781C0
{
    Callback_140518940(const Callback_140518940& tSource)
    {
        aWords[0] = 1;
        sub_00000001400781C0(this, const_cast<Callback_140518940*>(&tSource));
    }
    Callback_140518940(Callback_140518940&& tSource)
    {
        aWords[0] = 1;
        sub_000000014008F8C0(aWords, tSource.aWords);
    }
    ~Callback_140518940()
    {
        Reset();
    }
    void Reset()
    {
        Target_140518940* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_140518940*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_140518940*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_140518940& MoveAssign(Callback_140518940&& tSource)
    {
        Reset();
        sub_000000014008F8C0(aWords, tSource.aWords);
        return *this;
    }
    Callback_140518940()
    {
    }
    Callback_140518940& operator=(const Functor_140518940& tFunctor);
};

// Assigns a functor: builds a callback holding it, then swaps it in.
// 0x0000000140518940
Callback_140518940& Callback_140518940::operator=(const Functor_140518940& tFunctor)
{
    Callback_140518940 tCopy;
    Holder_140518940* pHolder = reinterpret_cast<Holder_140518940*>(tCopy.aWords);
    Functor_140518940 tLocal;
    tLocal.t00 = tFunctor.t00;
    tLocal.t10 = tFunctor.t10;
    pHolder->tFunctor = tLocal;
    pHolder->pVtbl = g_0000000141737D18;
    Callback_140518940 tTemp(std::move(tCopy));
    tCopy.MoveAssign(std::move(*this));
    MoveAssign(std::move(tTemp));
    return *this;
}
