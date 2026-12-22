// iblis: std:c++17
// closes the open run: keeps it when it holds anything, otherwise gives the slot back
#include <new>
struct IMemory_1408FE020
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1408FE020* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_1408FE020
{
    int n00;                                // 0x00
    void* p08;                              // 0x08
};

struct Vector_1408FE020
{
    Item_1408FE020* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1408FE020& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1408FE020* p, Item_1408FE020* pEnd, Item_1408FE020* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408FE020(static_cast<Item_1408FE020&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408FE020* const pNew = static_cast<Item_1408FE020*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1408FE020), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Item_1408FE020& tValue);
};

__forceinline void Vector_1408FE020::PushBack(const Item_1408FE020& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1408FE020* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1408FE020(pData[nIndex]);
    else
        new (pTo) Item_1408FE020(tValue);
    ++nSize;
}

struct Owner_1409010A0
{
    void Add(void* pItem);   // 0x00000001409010A0
};
struct Owner_1408FE020
{
    char* pHost;                            // 0x00
    void* p08;                              // 0x08
    void* pRun;                             // 0x10
    void* pSlot;                            // 0x18
    void* p20;                              // 0x20
    int nCount;                             // 0x28
    Vector_1408FE020 tRuns;                               // 0x30

    void Close();
};
void sub_0000000140A15F10(void* pTable, int nKind, void* pRun);   // 0x0000000140A15F10
// iblis: differs the same function, seen through the types this unit names

// 0x00000001408FE020
void Owner_1408FE020::Close()
{
    if (nCount)
    {
        Item_1408FE020 tRun;
        tRun.n00 = nCount;
        tRun.p08 = pRun;
        tRuns.PushBack(tRun);
        nCount = 0;
    }
    else
        sub_0000000140A15F10(pHost + 0x13B8, 0xE, pRun);
    pRun = nullptr;
    char* const& pAt = pHost;
    void* const& pItem = pSlot;
    reinterpret_cast<Owner_1409010A0*>(pAt + 0x348)->Add(pItem);
    pSlot = nullptr;
}
