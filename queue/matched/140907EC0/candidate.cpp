// iblis: std:c++17
// adds an empty element at the end and gives it back
#include <new>
struct IMemory_140907EC0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140907EC0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140907EC0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140907EC0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Text_140907EC0
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x40];                       // 0x18

    __forceinline Text_140907EC0()
    {
        nLength = 0;
        pText = aText;
        nRoom = 15;
        bBorrowed = 1;
        *pText = 0;
        nRoom = 63;
    }};
struct Hash_140907EC0
{
    unsigned int nHash;                     // 0x00

    __forceinline Hash_140907EC0() : nHash(0x811C9DC5) {}
};
struct sub_00000001405554E0
{
    unsigned int nHash;                     // 0x00

    sub_00000001405554E0();   // 0x00000001405554E0
};
struct Item_140907EC0
{
    Text_140907EC0 tFirst;                          // 0x00
    Text_140907EC0 tSecond;                         // 0x58
    Text_140907EC0 tThird;                          // 0xB0
    Hash_140907EC0 tHash;                           // 0x108
    sub_00000001405554E0 aHash[3];          // 0x10C
    Hash_140907EC0 tLast;                           // 0x118
    int n11C = 0;                           // 0x11C
    float r120 = 1.0f;                      // 0x120
    bool b124 = false;                      // 0x124
    bool b125 = false;                      // 0x125
    bool b126 = false;                      // 0x126
    long long n128 = -1;                    // 0x128
    int n130 = -1;                          // 0x130
};
Item_140907EC0* sub_00000001405C0CF0(Item_140907EC0* pTo, Item_140907EC0* pFrom);   // 0x00000001405C0CF0
void sub_00000001405B72A0(Item_140907EC0* pFirst, Item_140907EC0* pLast);   // 0x00000001405B72A0
// iblis: differs the same function, seen through the types this unit names

struct Vector_140907EC0
{
    Item_140907EC0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140907EC0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140907EC0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140907EC0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140907EC0* p, Item_140907EC0* pEnd, Item_140907EC0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            sub_00000001405C0CF0(pTo, p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140907EC0* const pNew = static_cast<Item_140907EC0*>(Allocate(nNew * sizeof(Item_140907EC0), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001405B72A0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_140907EC0* Add();
};

// 0x0000000140907EC0
Item_140907EC0* Vector_140907EC0::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140907EC0* const pTo = pData + nSize;
    new (pTo) Item_140907EC0();
    ++nSize;
    return pTo;
}
