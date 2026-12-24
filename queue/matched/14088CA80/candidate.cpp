// iblis: std:c++17
// closes the open run: keeps it when it holds anything, otherwise gives the slot back
#include <new>
struct IMemory_14088CA80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14088CA80* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_14088CA80
{
    int n00;                                // 0x00
    void* p08;                              // 0x08
};

struct Vector_14088CA80
{
    Item_14088CA80* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_14088CA80& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_14088CA80* p, Item_14088CA80* pEnd, Item_14088CA80* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14088CA80(static_cast<Item_14088CA80&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14088CA80* const pNew = static_cast<Item_14088CA80*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_14088CA80), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Item_14088CA80& tValue);
};

__forceinline void Vector_14088CA80::PushBack(const Item_14088CA80& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14088CA80* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_14088CA80(pData[nIndex]);
    else
        new (pTo) Item_14088CA80(tValue);
    ++nSize;
}

struct Owner_14088FB00
{
    void Add(void* pItem);   // 0x000000014088FB00
};
struct Owner_14088CA80
{
    char* pHost;                            // 0x00
    void* p08;                              // 0x08
    void* pRun;                             // 0x10
    void* pSlot;                            // 0x18
    void* p20;                              // 0x20
    int nCount;                             // 0x28
    Vector_14088CA80 tRuns;                               // 0x30

    void Close();
};
void sub_00000001409A3300(void* pTable, int nKind, void* pRun);   // 0x00000001409A3300
// iblis: differs the same function, seen through the types this unit names

// 0x000000014088CA80
void Owner_14088CA80::Close()
{
    if (nCount)
    {
        Item_14088CA80 tRun;
        tRun.n00 = nCount;
        tRun.p08 = pRun;
        tRuns.PushBack(tRun);
        nCount = 0;
    }
    else
        sub_00000001409A3300(pHost + 0x13B8, 0xE, pRun);
    pRun = nullptr;
    char* const& pAt = pHost;
    void* const& pItem = pSlot;
    reinterpret_cast<Owner_14088FB00*>(pAt + 0x348)->Add(pItem);
    pSlot = nullptr;
}
