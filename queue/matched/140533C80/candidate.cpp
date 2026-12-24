struct GlobalAllocator_140533C80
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

struct Array_140533C80
{
    Element_140548770* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    __forceinline void Destroy()
    {
        sub_0000000140548770(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<GlobalAllocator_140533C80*>(&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Pair_140533C80
{
    Array_140533C80 tFirst;                 // 0x00
    Array_140533C80 tSecond;                // 0x18
};


// Destroys both arrays, the second first: their elements, then the storage each owns.
// 0x0000000140533C80
void sub_0000000140533C80(Pair_140533C80* pPair)
{
    pPair->tSecond.Destroy();
    pPair->tFirst.Destroy();
}
