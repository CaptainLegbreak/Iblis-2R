// iblis: std:c++17
// adds an empty element at the end and gives it back
#include <new>
struct IMemory_1408968A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1408968A0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1408968A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1408968A0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Text_1408968A0
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x40];                       // 0x18

    __forceinline Text_1408968A0()
    {
        nLength = 0;
        pText = aText;
        nRoom = 15;
        bBorrowed = 1;
        *pText = 0;
        nRoom = 63;
    }};
struct Hash_1408968A0
{
    unsigned int nHash;                     // 0x00

    __forceinline Hash_1408968A0() : nHash(0x811C9DC5) {}
};
struct sub_00000001404E6C30
{
    unsigned int nHash;                     // 0x00

    sub_00000001404E6C30();   // 0x00000001404E6C30
};
struct Item_1408968A0
{
    Text_1408968A0 tFirst;                          // 0x00
    Text_1408968A0 tSecond;                         // 0x58
    Text_1408968A0 tThird;                          // 0xB0
    Hash_1408968A0 tHash;                           // 0x108
    sub_00000001404E6C30 aHash[3];          // 0x10C
    Hash_1408968A0 tLast;                           // 0x118
    int n11C = 0;                           // 0x11C
    float r120 = 1.0f;                      // 0x120
    bool b124 = false;                      // 0x124
    bool b125 = false;                      // 0x125
    bool b126 = false;                      // 0x126
    long long n128 = -1;                    // 0x128
    int n130 = -1;                          // 0x130
};
Item_1408968A0* Record_140552280(Item_1408968A0* pTo, Item_1408968A0* pFrom);   // 0x0000000140552280
void sub_00000001405487D0(Item_1408968A0* pFirst, Item_1408968A0* pLast);   // 0x00000001405487D0
// iblis: differs the same function, seen through the types this unit names

struct Vector_1408968A0
{
    Item_1408968A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1408968A0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1408968A0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1408968A0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1408968A0* p, Item_1408968A0* pEnd, Item_1408968A0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            Record_140552280(pTo, p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408968A0* const pNew = static_cast<Item_1408968A0*>(Allocate(nNew * sizeof(Item_1408968A0), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001405487D0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_1408968A0* Add();
};

// 0x00000001408968A0
Item_1408968A0* Vector_1408968A0::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1408968A0* const pTo = pData + nSize;
    new (pTo) Item_1408968A0();
    ++nSize;
    return pTo;
}
