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
struct Target_140914AA0
{
    virtual void Destroy(int bFree);
};

// A type-erased callback: 0x28 bytes of storage, copied by 0x14006E5A0 and moved by 0x14007FF80.
struct Callback_140914AA0 : Storage_14006E5A0
{
    Callback_140914AA0(const Callback_140914AA0& tSource)
    {
        aWords[0] = 1;
        sub_000000014006E5A0(this, const_cast<Callback_140914AA0*>(&tSource));
    }
    Callback_140914AA0(Callback_140914AA0&& tSource)
    {
        aWords[0] = 1;
        sub_000000014007FF80(aWords, tSource.aWords);
    }
    ~Callback_140914AA0()
    {
        Reset();
    }
    void Reset()
    {
        Target_140914AA0* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_140914AA0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_140914AA0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_140914AA0& MoveAssign(Callback_140914AA0&& tSource)
    {
        Reset();
        sub_000000014007FF80(aWords, tSource.aWords);
        return *this;
    }
    Callback_140914AA0& operator=(const Callback_140914AA0& tSource);
};

// Copy assignment by copy and swap.
// 0x0000000140914AA0
Callback_140914AA0& Callback_140914AA0::operator=(const Callback_140914AA0& tSource)
{
    Callback_140914AA0 tCopy(tSource);
    Callback_140914AA0 tTemp(std::move(tCopy));
    tCopy.MoveAssign(std::move(*this));
    MoveAssign(std::move(tTemp));
    return *this;
}
