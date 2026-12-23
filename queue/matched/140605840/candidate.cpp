// Copy-constructs a range of 0x30-byte entries into raw storage (each entry's weak reference takes a weak count),
// returning the end of the destination.
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140605840
{
    virtual void Slot0();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C
};

struct Vector3_140605840
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Entry_140605840
{
    void* pObject;                          // 0x00
    RefCount_140605840* pRep;               // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    Vector3_140605840 t20;                  // 0x20
    bool b2C;                               // 0x2C

    Entry_140605840(const Entry_140605840& tOther)
        : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
        p10 = tOther.p10;
        p18 = tOther.p18;
        t20 = tOther.t20;
        b2C = tOther.b2C;
    }
};

// 0x0000000140605840
Entry_140605840* sub_0000000140605840(const Entry_140605840* pFirst, const Entry_140605840* pLast, Entry_140605840* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_140605840(*pFirst);
    return pDest;
}
