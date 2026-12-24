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
struct Target_1404AA690
{
    virtual void Destroy(int bFree);
};

struct Half_1404AA690
{
    unsigned long long a[2];
};

// The functor this callback is assigned: 0x20 bytes of captures.
struct Functor_1404AA690
{
    Half_1404AA690 t00;                     // 0x00
    Half_1404AA690 t10;                     // 0x10
};

// The functor stored inline in a callback, behind the vtable of its holder.
struct Holder_1404AA690
{
    const void* pVtbl;
    Functor_1404AA690 tFunctor;
};
extern void* g_000000014164B298[];   // 0x000000014164B298

// A type-erased callback: 0x28 bytes of storage, copied by 0x14006E5A0 and moved by 0x14007FF80.
struct Callback_1404AA690 : Storage_14006E5A0
{
    Callback_1404AA690(const Callback_1404AA690& tSource)
    {
        aWords[0] = 1;
        sub_000000014006E5A0(this, const_cast<Callback_1404AA690*>(&tSource));
    }
    Callback_1404AA690(Callback_1404AA690&& tSource)
    {
        aWords[0] = 1;
        sub_000000014007FF80(aWords, tSource.aWords);
    }
    ~Callback_1404AA690()
    {
        Reset();
    }
    void Reset()
    {
        Target_1404AA690* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_1404AA690*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1404AA690*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_1404AA690& MoveAssign(Callback_1404AA690&& tSource)
    {
        Reset();
        sub_000000014007FF80(aWords, tSource.aWords);
        return *this;
    }
    Callback_1404AA690()
    {
    }
    Callback_1404AA690& operator=(const Functor_1404AA690& tFunctor);
};

// Assigns a functor: builds a callback holding it, then swaps it in.
// 0x00000001404AA690
Callback_1404AA690& Callback_1404AA690::operator=(const Functor_1404AA690& tFunctor)
{
    Callback_1404AA690 tCopy;
    Holder_1404AA690* pHolder = reinterpret_cast<Holder_1404AA690*>(tCopy.aWords);
    Functor_1404AA690 tLocal;
    tLocal.t00 = tFunctor.t00;
    tLocal.t10 = tFunctor.t10;
    pHolder->tFunctor = tLocal;
    pHolder->pVtbl = g_000000014164B298;
    Callback_1404AA690 tTemp(std::move(tCopy));
    tCopy.MoveAssign(std::move(*this));
    MoveAssign(std::move(tTemp));
    return *this;
}
