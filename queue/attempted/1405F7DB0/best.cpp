// Takes strong copies of the two weak references and the value the object holds, hands them to 0x1405F7010 (the
// first by value), then releases the copies.
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" int __iso_volatile_load32(const volatile int* p);
#pragma intrinsic(__iso_volatile_load32)
struct Control_1405F7DB0
{
    void* pVtbl;
    volatile long nUses;                    // 0x08

    bool Lock()
    {
        long n = __iso_volatile_load32((const volatile int*)&nUses);
        while (n)
        {
            long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
};
struct Weak_1405F7DB0
{
    void* pObject;
    Control_1405F7DB0* pControl;

    Weak_1405F7DB0(const Weak_1405F7DB0& o) : pObject(o.pObject), pControl(o.pControl)
    {
        if (pControl && !pControl->Lock())
            pObject = nullptr;
    }
};
struct Rest_1405F7DB0
{
    Weak_1405F7DB0 tSecond;                 // 0x00
    int nValue;                             // 0x10
};
struct Pair_1405F7DB0
{
    Weak_1405F7DB0 tFirst;                  // 0x00
    Rest_1405F7DB0 tRest;                   // 0x10
};
struct Object_000000014054B4E0;
void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0
void sub_00000001405F7010(Weak_1405F7DB0 tFirst, Rest_1405F7DB0* pRest);   // 0x00000001405F7010
struct Source_1405F7DB0
{
    char aUnk00[0x8];
    Pair_1405F7DB0 tPair;                   // 0x08
};
// 0x00000001405F7DB0
bool sub_00000001405F7DB0(Source_1405F7DB0* pThis)
{
    Pair_1405F7DB0 tPair = pThis->tPair;
    sub_00000001405F7010(tPair.tFirst, &tPair.tRest);
    sub_000000014054B4E0(reinterpret_cast<Object_000000014054B4E0*>(&tPair));
    return true;
}
