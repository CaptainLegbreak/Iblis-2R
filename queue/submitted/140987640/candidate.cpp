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
struct Target_140987640
{
    virtual void Destroy(int bFree);
};

// A type-erased callback: 0x28 bytes of storage, copied by 0x1400781C0 and moved by 0x14008F8C0.
struct Callback_140987640 : Storage_1400781C0
{
    Callback_140987640(const Callback_140987640& tSource)
    {
        aWords[0] = 1;
        sub_00000001400781C0(this, const_cast<Callback_140987640*>(&tSource));
    }
    Callback_140987640(Callback_140987640&& tSource)
    {
        aWords[0] = 1;
        sub_000000014008F8C0(aWords, tSource.aWords);
    }
    ~Callback_140987640()
    {
        Reset();
    }
    void Reset()
    {
        Target_140987640* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_140987640*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_140987640*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_140987640& MoveAssign(Callback_140987640&& tSource)
    {
        Reset();
        sub_000000014008F8C0(aWords, tSource.aWords);
        return *this;
    }
    Callback_140987640& operator=(const Callback_140987640& tSource);
};

// Copy assignment by copy and swap.
// 0x0000000140987640
Callback_140987640& Callback_140987640::operator=(const Callback_140987640& tSource)
{
    Callback_140987640 tCopy(tSource);
    Callback_140987640 tTemp(std::move(tCopy));
    tCopy.MoveAssign(std::move(*this));
    MoveAssign(std::move(tTemp));
    return *this;
}
