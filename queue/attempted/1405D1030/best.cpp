extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct ControlBlock_1405D1030
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

inline void* operator new(unsigned long long, void* pWhere) noexcept
{
    return pWhere;
}

struct Head_1405D1030
{
    // 0x00000001405D1450
    Head_1405D1030(const Head_1405D1030& tOther);
    char aData[0x318];
};

struct WeakRef_1405D1030
{
    void* pObject;                          // 0x00
    ControlBlock_1405D1030* pControl;       // 0x08

    WeakRef_1405D1030(const WeakRef_1405D1030& tOther)
    {
        pObject = tOther.pObject;
        pControl = tOther.pControl;
        if (pControl)
            _InterlockedExchangeAdd(&pControl->nWeaks, 1);
    }
};

struct Element_1405D0FA0
{
    Head_1405D1030 tHead;                   // 0x000
    WeakRef_1405D1030 tWeak;                // 0x318
};

void sub_0000000140597240(void* pFirst, void* pLast);   // 0x0000000140597240

// Destroys what was built so far if the copy stops early (the backout guard of an uninitialized copy).
struct Backout_1405D1030
{
    Element_1405D0FA0* pFirst;
    Element_1405D0FA0* pLast;

    ~Backout_1405D1030()
    {
        sub_0000000140597240(pFirst, pLast);
    }
};

// Copy-constructs [pFirst, pLast) into the raw storage at pDest: the head through 0x1405D1450, then the weak
// reference at 0x318, adding one to its weak count.
// 0x00000001405D1030
void sub_00000001405D1030(void* pUnused, const Element_1405D0FA0* pFirst, const Element_1405D0FA0* pLast, Element_1405D0FA0* pDest)
{
    Backout_1405D1030 tBackout = { pDest, pDest };
    for (; pFirst != pLast; ++pFirst)
    {
        Element_1405D0FA0* pNew = tBackout.pLast;
        new (&pNew->tHead) Head_1405D1030(pFirst->tHead);
        new (&pNew->tWeak) WeakRef_1405D1030(pFirst->tWeak);
        ++tBackout.pLast;
    }
    tBackout.pFirst = tBackout.pLast;
}
