#include <new>
// The destructor leaves the slot empty (1), so assignment moves straight in.

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Target_140750110
{
    virtual void Destroy(int nFlags);
};

// A callable kept in place (bit 0 clear) or on the heap (bit 0 set; 1 alone is empty).
struct Callback_140750110
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Callback_140750110(Callback_140750110&& tSource)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, &tSource.nValue);
    }
    ~Callback_140750110()
    {
        Target_140750110* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1) ? reinterpret_cast<Target_140750110*>(nValue & ~1ull) : reinterpret_cast<Target_140750110*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    Callback_140750110& operator=(Callback_140750110&& tSource)
    {
        this->~Callback_140750110();
        sub_000000014007FF80(&nValue, &tSource.nValue);
        return *this;
    }
};

struct Optional_140750110
{
    Callback_140750110 tValue;              // 0x00
    bool bHasValue;                         // 0x28

    void Reset()
    {
        if (bHasValue)
            tValue.~Callback_140750110();
        bHasValue = false;
    }
    void Emplace(Callback_140750110&& tSource)
    {
        new (&tValue) Callback_140750110(static_cast<Callback_140750110&&>(tSource));
        bHasValue = true;
    }
};

// Swaps two optional callables.
// 0x0000000140750110
void sub_0000000140750110(Optional_140750110* pA, Optional_140750110* pB)
{
    if (pA->bHasValue && pB->bHasValue)
    {
        Callback_140750110 tTemp(static_cast<Callback_140750110&&>(pA->tValue));
        pA->tValue = static_cast<Callback_140750110&&>(pB->tValue);
        pB->tValue = static_cast<Callback_140750110&&>(tTemp);
    }
    else if (pA->bHasValue)
    {
        pB->Emplace(static_cast<Callback_140750110&&>(pA->tValue));
        pA->Reset();
    }
    else if (pB->bHasValue)
    {
        pA->Emplace(static_cast<Callback_140750110&&>(pB->tValue));
        pB->Reset();
    }
}
