#include <intrin.h>

struct RefCount_140AE98B0
{
    void* pVtbl;
    volatile long nUses;
    volatile long nWeaks;
};

template <class T>
struct SharedPtr_140AE98B0
{
    T* p;
    RefCount_140AE98B0* pRep;

    SharedPtr_140AE98B0(const SharedPtr_140AE98B0& tOther) : p(tOther.p), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nUses, 1);
    }
};

struct Object_140AE98B0;

struct Block40_140AE98B0
{
    float af[10];
};

struct Block16_140AE98B0
{
    float af[4];
};

struct Record_140AE98B0
{
    void* p00;                                  // 0x00
    SharedPtr_140AE98B0<Object_140AE98B0> pObject;// 0x08
    void* p18;                                  // 0x18
    void* p20;                                  // 0x20
    Block40_140AE98B0 tFirst;                   // 0x28
    void* p50;                                  // 0x50
    int n58;                                    // 0x58
    bool b5C;                                   // 0x5C
    bool b5D;                                   // 0x5D
    void* p60;                                  // 0x60
    Block40_140AE98B0 tSecond;                  // 0x68
    Block16_140AE98B0 tThird;                   // 0x90
    Block16_140AE98B0 tFourth;                  // 0xA0

    Record_140AE98B0(const Record_140AE98B0& tOther);
};

// The implicit member-wise copy.
// 0x0000000140AE98B0
Record_140AE98B0::Record_140AE98B0(const Record_140AE98B0& tOther) = default;
