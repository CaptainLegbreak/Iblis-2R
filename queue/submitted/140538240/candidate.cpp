struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14053CBF0;
void sub_000000014053CBF0(Element_14053CBF0* pFirst, Element_14053CBF0* pLast);   // 0x000000014053CBF0

// The top bit of the capacity word marks storage the array does not own.
struct Array_0000000140538240
{
    Element_14053CBF0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_0000000140538240()
    {
        sub_000000014053CBF0(pData, reinterpret_cast<Element_14053CBF0*>(reinterpret_cast<char*>(pData) + nCount * 0x20));
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Entry_0000000140538240
{
    void* pKey;                                 // 0x00
    Array_0000000140538240 tValues;             // 0x08
};

// Destroys every 0x20-byte entry in [pFirst, pLast): each entry's array of shared references is released and its
// storage freed unless the array does not own it.
// 0x0000000140538240
void sub_0000000140538240(Entry_0000000140538240* pFirst, Entry_0000000140538240* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_0000000140538240();
}
