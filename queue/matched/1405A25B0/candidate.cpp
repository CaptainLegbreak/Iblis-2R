struct GlobalAllocator_1405A25B0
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

struct Array_1405A25B0
{
    Element_1405B7240* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    __forceinline void Destroy()
    {
        sub_00000001405B7240(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<GlobalAllocator_1405A25B0*>(&g_0000000141D0CEA0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Pair_1405A25B0
{
    Array_1405A25B0 tFirst;                 // 0x00
    Array_1405A25B0 tSecond;                // 0x18
};


// Destroys both arrays, the second first: their elements, then the storage each owns.
// 0x00000001405A25B0
void sub_00000001405A25B0(Pair_1405A25B0* pPair)
{
    pPair->tSecond.Destroy();
    pPair->tFirst.Destroy();
}
