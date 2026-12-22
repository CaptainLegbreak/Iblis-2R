// Swaps two 0x30-byte entries (each a pair of arrays of 0x98-byte elements) of the list at +0x38, by copy: both
// halves of the first are copied aside, the second is assigned over the first, and the copies over the second.
struct GlobalAllocator_14059F4F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Element_1405B7240
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char pad_18[0x98 - 0x18];
};
void sub_00000001405B7240(Element_1405B7240* pBegin, Element_1405B7240* pEnd);   // 0x00000001405B7240

struct Array_1405A2E40;
void sub_00000001405A3640(Array_1405A2E40* pArray, Array_1405A2E40* pOther);   // 0x00000001405A3640
Array_1405A2E40* sub_00000001405A2E40(Array_1405A2E40* pArray, Array_1405A2E40* pOther);   // 0x00000001405A2E40
struct Array_1405A2E40
{
    Element_1405B7240* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    Array_1405A2E40(Array_1405A2E40& tOther) : pData(nullptr), nCount(0), nCapacity(0)
    {
        sub_00000001405A3640(this, &tOther);
    }
    Array_1405A2E40& operator=(Array_1405A2E40& tOther)
    {
        return *sub_00000001405A2E40(this, &tOther);
    }
    __forceinline ~Array_1405A2E40()
    {
        Element_1405B7240* pElements = pData;
        sub_00000001405B7240(pElements, pElements + nCount);
        if (nCapacity >= 0 && pElements)
            reinterpret_cast<GlobalAllocator_14059F4F0*>(&g_0000000141D0CEA0)->Free(pElements);
    }
};

struct Pair_14059F4F0
{
    Array_1405A2E40 tFirst;                 // 0x00
    Array_1405A2E40 tSecond;                // 0x18

};

struct Owner_14059F4F0
{
    char pad00[0x38];
    Pair_14059F4F0* pEntries;               // 0x38
};

// 0x000000014059F4F0
void sub_000000014059F4F0(Owner_14059F4F0* pOwner, long long nFirst, long long nSecond)
{
    Pair_14059F4F0* pA = &pOwner->pEntries[nFirst];
    Pair_14059F4F0* pB = &pOwner->pEntries[nSecond];
    Pair_14059F4F0 tTemp(*pA);
    *pA = *pB;
    *pB = tTemp;
}
