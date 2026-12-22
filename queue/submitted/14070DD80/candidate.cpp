// iblis: std:c++17
// makes room for a number of elements, moving the old ones over
#include <new>
struct IMemory_14070DD80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_14070DD80
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14070DD80* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_14070DD80* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1402A5050
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0xA0];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    __forceinline ~String_1402A5050()
    {
        if (!bBorrowed)
        {
            struct W_pOld_0 { char* v; }; W_pOld_0 w_pOld; w_pOld.v = pText;
            sub_0000000140BB4BD0()->Free(w_pOld.v);
        }
    }
};
struct Four_14070DD80
{
    float a[4];
};
struct Item_14070DD80
{
    String_1402A5050 sName;                 // 0x00
    int nB8;                                // 0xB8
    Four_14070DD80 tBC;                     // 0xBC
    int nCC;                                // 0xCC

    __forceinline Item_14070DD80(Item_14070DD80&& t) : sName(static_cast<String_1402A5050&&>(t.sName)), nB8(t.nB8), tBC(t.tBC), nCC(t.nCC) {}
};

struct Vector_14070DD80
{
    Item_14070DD80* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14070DD80* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_14070DD80*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_14070DD80**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_14070DD80* p, Item_14070DD80* pEnd, Item_14070DD80* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_14070DD80(static_cast<Item_14070DD80&&>(*p));
    }
    static __forceinline void DestroyRange(Item_14070DD80* p, Item_14070DD80* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_14070DD80();
    }
    void Reserve(unsigned long long nWanted);
};

// 0x000000014070DD80
void Vector_14070DD80::Reserve(unsigned long long nWanted)
{
    if (nWanted > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nWanted)
            nNew = nWanted;
        nCapacity = nNew;
        Item_14070DD80* const pNew = static_cast<Item_14070DD80*>(Allocate(nNew * sizeof(Item_14070DD80), 16));
        MoveRange(pData, pData + nSize, pNew);
        DestroyRange(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
