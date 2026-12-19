#include <intrin.h>

struct RefCount_140B63810
{
    void* pVtbl;
    volatile long nUses;
    volatile long nWeaks;
};

template <class T>
struct SharedPtr_140B63810
{
    T* p;
    RefCount_140B63810* pRep;

    SharedPtr_140B63810(const SharedPtr_140B63810& tOther) : p(tOther.p), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nUses, 1);
    }
};

struct Object_140B63810;

struct Block40_140B63810
{
    float af[10];
};

struct Block16_140B63810
{
    float af[4];
};

struct Record_140B63810
{
    void* p00;                                  // 0x00
    SharedPtr_140B63810<Object_140B63810> pObject;// 0x08
    void* p18;                                  // 0x18
    void* p20;                                  // 0x20
    Block40_140B63810 tFirst;                   // 0x28
    void* p50;                                  // 0x50
    int n58;                                    // 0x58
    bool b5C;                                   // 0x5C
    bool b5D;                                   // 0x5D
    void* p60;                                  // 0x60
    Block40_140B63810 tSecond;                  // 0x68
    Block16_140B63810 tThird;                   // 0x90
    Block16_140B63810 tFourth;                  // 0xA0

    Record_140B63810(const Record_140B63810& tOther);
};

// The implicit member-wise copy.
// 0x0000000140B63810
Record_140B63810::Record_140B63810(const Record_140B63810& tOther) = default;
