// iblis: std:c++17
// adds text to the last part of the entry with this number, or to a new part; false when there is no such entry or the part is over its size
#include <new>
struct IMemory_1403334A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1403334A0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1403334A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1403334A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_1403334A0
{
    char* pData = nullptr;                  // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nBits = 0;           // 0x10

    void sub_000000014024D890(char* pWhere, const char* pFrom, const char* pEnd);   // 0x000000014024D890
};

struct Vector_1403334A0;
void sub_0000000140333C40(Vector_1403334A0* pVector, Item_1403334A0* pTo);   // 0x0000000140333C40
// iblis: differs the same function, seen through the types this unit names

struct Vector_1403334A0
{
    Item_1403334A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1403334A0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1403334A0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1403334A0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1403334A0* const pNew = static_cast<Item_1403334A0*>(Allocate(nNew * sizeof(Item_1403334A0), 16));
            sub_0000000140333C40(this, pNew);
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add();
};

__forceinline void Vector_1403334A0::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1403334A0* const pTo = pData + nSize;
    new (pTo) Item_1403334A0();
    ++nSize;
}

struct Entry_1403334A0
{
    int nId;                                // 0x000
    char a004[0x2AC];                       // 0x004
    Vector_1403334A0 tParts;                              // 0x2B0
    char a2C8[0x248];                       // 0x2C8
    unsigned int nFlags;                    // 0x510
    char a514[0x14C];                       // 0x514
    Entry_1403334A0* pNext;                         // 0x660
};
extern Entry_1403334A0* g_0000000141EDDBE0[];   // 0x0000000141EDDBE0
// iblis: differs the same global, seen through the types this unit names

// 0x00000001403334A0
bool AddText(int nId, const char* pText, unsigned long long nLength, bool bNewPart)
{
    Entry_1403334A0* p = g_0000000141EDDBE0[static_cast<unsigned char>(nId)];
    while (p && p->nId != nId)
        p = p->pNext;
    if (!p)
        return false;
    Vector_1403334A0& t = p->tParts;
    if (bNewPart)
        t.Add();
    if (!t.nSize)
        return false;
    Item_1403334A0& tLast = t.pData[t.nSize - 1];
    tLast.sub_000000014024D890(tLast.pData + tLast.nSize, pText, pText + nLength);
    if (t.pData[t.nSize - 1].nSize > 0x4000 && (t.nSize == 1 || *reinterpret_cast<int*>(t.pData[t.nSize - 1].pData) == static_cast<int>(0xAA55AA55)))
        return false;
    if (!nLength)
        p->nFlags |= 8;
    return true;
}
