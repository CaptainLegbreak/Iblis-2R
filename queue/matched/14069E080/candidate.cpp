// iblis: std:c++17
// makes room for a number of elements, moving the old ones over
#include <new>
struct IMemory_14069E080
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_14069E080
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14069E080* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_14069E080* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_14025D300
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0xA0];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    __forceinline ~String_14025D300()
    {
        if (!bBorrowed)
        {
            struct W_pOld_0 { char* v; }; W_pOld_0 w_pOld; w_pOld.v = pText;
            sub_0000000140B3AC60()->Free(w_pOld.v);
        }
    }
};
struct Four_14069E080
{
    float a[4];
};
struct Item_14069E080
{
    String_14025D300 sName;                 // 0x00
    int nB8;                                // 0xB8
    Four_14069E080 tBC;                     // 0xBC
    int nCC;                                // 0xCC

    __forceinline Item_14069E080(Item_14069E080&& t) : sName(static_cast<String_14025D300&&>(t.sName)), nB8(t.nB8), tBC(t.tBC), nCC(t.nCC) {}
};

struct Vector_14069E080
{
    Item_14069E080* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14069E080* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_14069E080*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_14069E080**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_14069E080* p, Item_14069E080* pEnd, Item_14069E080* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_14069E080(static_cast<Item_14069E080&&>(*p));
    }
    static __forceinline void DestroyRange(Item_14069E080* p, Item_14069E080* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_14069E080();
    }
    void Reserve(unsigned long long nWanted);
};

// 0x000000014069E080
void Vector_14069E080::Reserve(unsigned long long nWanted)
{
    if (nWanted > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nWanted)
            nNew = nWanted;
        nCapacity = nNew;
        Item_14069E080* const pNew = static_cast<Item_14069E080*>(Allocate(nNew * sizeof(Item_14069E080), 16));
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
