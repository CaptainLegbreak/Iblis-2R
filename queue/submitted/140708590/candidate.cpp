#include <intrin.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        return tValue;
    }
    __forceinline T operator=(T t)
    {
        tValue = t;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
struct Control_140708590
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    Atomic<long> strong;                   // 0x08
    Atomic<long> weak;                     // 0x0C
};

struct SharedRef_140708590
{
    Control_140708590* pRep;

    __forceinline explicit SharedRef_140708590(Control_140708590* p) : pRep(p)
    {
        if (p)
        {
            for (long n = p->strong; n != 0;)
            {
                const long nOld = _InterlockedCompareExchange(&p->strong, n + 1, n);
                if (nOld == n)
                    break;
                n = nOld;
            }
        }
    }

    __forceinline ~SharedRef_140708590()
    {
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->strong, -1) == 1)
            {
                pRep->Destroy();
                long nWeak = _InterlockedExchangeAdd(&pRep->weak, -1);
                if (nWeak - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

struct Object_140708590
{
    char pad00[0x40];
    Control_140708590* pControl;            // 0x40
    char pad48[0x74];
    bool bDisabled;                         // 0xBC

    void Get(int nValue, int* pOut);
};

// Takes and drops a strong reference on the control block at 0x40 (unless disabled), then writes nValue to *pOut.
// 0x0000000140708590
void Object_140708590::Get(int nValue, int* pOut)
{
    if (!bDisabled)
    {
        SharedRef_140708590 tRef(pControl);
    }
    *pOut = nValue;
}
