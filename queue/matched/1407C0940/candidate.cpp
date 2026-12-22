#include <new>
// The destructor leaves the slot empty (1), so assignment moves straight in.

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Target_1407C0940
{
    virtual void Destroy(int nFlags);
};

// A callable kept in place (bit 0 clear) or on the heap (bit 0 set; 1 alone is empty).
struct Callback_1407C0940
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Callback_1407C0940(Callback_1407C0940&& tSource)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &tSource.nValue);
    }
    ~Callback_1407C0940()
    {
        Target_1407C0940* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1) ? reinterpret_cast<Target_1407C0940*>(nValue & ~1ull) : reinterpret_cast<Target_1407C0940*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    Callback_1407C0940& operator=(Callback_1407C0940&& tSource)
    {
        this->~Callback_1407C0940();
        sub_000000014008F8C0(&nValue, &tSource.nValue);
        return *this;
    }
};

struct Optional_1407C0940
{
    Callback_1407C0940 tValue;              // 0x00
    bool bHasValue;                         // 0x28

    void Reset()
    {
        if (bHasValue)
            tValue.~Callback_1407C0940();
        bHasValue = false;
    }
    void Emplace(Callback_1407C0940&& tSource)
    {
        new (&tValue) Callback_1407C0940(static_cast<Callback_1407C0940&&>(tSource));
        bHasValue = true;
    }
};

// Swaps two optional callables.
// 0x00000001407C0940
void sub_00000001407C0940(Optional_1407C0940* pA, Optional_1407C0940* pB)
{
    if (pA->bHasValue && pB->bHasValue)
    {
        Callback_1407C0940 tTemp(static_cast<Callback_1407C0940&&>(pA->tValue));
        pA->tValue = static_cast<Callback_1407C0940&&>(pB->tValue);
        pB->tValue = static_cast<Callback_1407C0940&&>(tTemp);
    }
    else if (pA->bHasValue)
    {
        pB->Emplace(static_cast<Callback_1407C0940&&>(pA->tValue));
        pA->Reset();
    }
    else if (pB->bHasValue)
    {
        pA->Emplace(static_cast<Callback_1407C0940&&>(pB->tValue));
        pB->Reset();
    }
}
