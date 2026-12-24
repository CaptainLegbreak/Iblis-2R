// Swaps two 0x30-byte entries (each a pair of arrays of 0x98-byte elements) of the list at +0x38, by copy: both
// halves of the first are copied aside, the second is assigned over the first, and the copies over the second.
struct GlobalAllocator_140530BC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_140548770
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char pad_18[0x98 - 0x18];
};
void sub_0000000140548770(Element_140548770* pBegin, Element_140548770* pEnd);   // 0x0000000140548770

struct Array_140534510;
void sub_0000000140534D10(Array_140534510* pArray, Array_140534510* pOther);   // 0x0000000140534D10
Array_140534510* sub_0000000140534510(Array_140534510* pArray, Array_140534510* pOther);   // 0x0000000140534510
struct Array_140534510
{
    Element_140548770* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    Array_140534510(Array_140534510& tOther) : pData(nullptr), nCount(0), nCapacity(0)
    {
        sub_0000000140534D10(this, &tOther);
    }
    Array_140534510& operator=(Array_140534510& tOther)
    {
        return *sub_0000000140534510(this, &tOther);
    }
    __forceinline ~Array_140534510()
    {
        Element_140548770* pElements = pData;
        sub_0000000140548770(pElements, pElements + nCount);
        if (nCapacity >= 0 && pElements)
            reinterpret_cast<GlobalAllocator_140530BC0*>(&g_0000000141C1DCD0)->Free(pElements);
    }
};

struct Pair_140530BC0
{
    Array_140534510 tFirst;                 // 0x00
    Array_140534510 tSecond;                // 0x18

};

struct Owner_140530BC0
{
    char pad00[0x38];
    Pair_140530BC0* pEntries;               // 0x38
};

// 0x0000000140530BC0
void sub_0000000140530BC0(Owner_140530BC0* pOwner, long long nFirst, long long nSecond)
{
    Pair_140530BC0* pA = &pOwner->pEntries[nFirst];
    Pair_140530BC0* pB = &pOwner->pEntries[nSecond];
    Pair_140530BC0 tTemp(*pA);
    *pA = *pB;
    *pB = tTemp;
}
