#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 128-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1405A24B0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x80];                 // 0x18

    Inner_1405A24B0(Inner_1405A24B0&& tOther);   // 0x00000001404D4A20
    ~Inner_1405A24B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Head_1405A2530
{
    unsigned long long aValues[4];      // 0x00
};

struct Object_1405A2530
{
    Head_1405A2530 tHead;               // 0x00
    void* p20;                          // 0x20
    Inner_1405A24B0 tInner;             // 0x28
    int nC0;                            // 0xC0
    float fC4;                          // 0xC4
    int nC8;                            // 0xC8
    float fCC;                          // 0xCC
    unsigned char bD0;                  // 0xD0

    Object_1405A2530(Object_1405A2530&& o)
        : tHead(o.tHead), p20(o.p20), tInner(std::move(o.tInner)), nC0(o.nC0), fC4(o.fC4), nC8(o.nC8), fCC(o.fCC), bD0(o.bD0)
    {
    }
};
Object_1405A2530* sub_00000001405A2530(Object_1405A2530* pThis, const Object_1405A2530* pOther);   // 0x00000001405A2530

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Owner_14059F200
{
    char pad00[0x38];
    Object_1405A2530* pBegin;           // 0x38
};

// Swaps two records by moving through a temporary.
// 0x000000014059F200
void sub_000000014059F200(Owner_14059F200* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_1405A2530* pA = &pThis->pBegin[nFirst];
    Object_1405A2530* pB = &pThis->pBegin[nSecond];
    Object_1405A2530 tTemp(std::move(*pA));
    sub_00000001405A2530(pA, pB);
    pB->tHead = tTemp.tHead;
    pB->p20 = tTemp.p20;
    reinterpret_cast<String_140088E90*>(&pB->tInner)->MoveFrom(reinterpret_cast<String_140088E90&>(tTemp.tInner));
    pB->nC0 = tTemp.nC0;
    pB->fC4 = tTemp.fC4;
    pB->nC8 = tTemp.nC8;
    pB->fCC = tTemp.fCC;
    pB->bD0 = tTemp.bD0;
}
