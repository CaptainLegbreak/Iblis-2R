// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1410BDF40
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1410BDF40* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Text_1410BDF40
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x10];                       // 0x18

    __forceinline Text_1410BDF40()
    {
        nLength = 0;
        pText = aText;
        *reinterpret_cast<unsigned long long*>(&pText + 2) = 0x800000000000000F;
        aText[0] = 0;
    }
    void sub_000000014005CDB0(const char* pFrom, unsigned long long nCount);   // 0x000000014005CDB0
    __forceinline Text_1410BDF40(const Text_1410BDF40& t)
    {
        sub_000000014005CDB0(t.pText, t.nLength);
    }
    __forceinline ~Text_1410BDF40()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Item_1410BDF40
{
    void* p00;                              // 0x00
    Text_1410BDF40 tText;                           // 0x08
};

struct Vector_1410BDF40
{
    Item_1410BDF40* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1410BDF40& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1410BDF40* p, Item_1410BDF40* pEnd, Item_1410BDF40* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1410BDF40(*p);
    }
    static __forceinline void DestroyRange(Item_1410BDF40* p, Item_1410BDF40* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1410BDF40();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1410BDF40* const pNew = static_cast<Item_1410BDF40*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1410BDF40), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_1410BDF40& tValue);
};

// 0x00000001410BDF40
void Vector_1410BDF40::PushBack(const Item_1410BDF40& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1410BDF40* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1410BDF40(pData[nIndex]);
    else
        new (pTo) Item_1410BDF40(tValue);
    ++nSize;
}
