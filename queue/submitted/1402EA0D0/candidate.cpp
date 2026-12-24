// iblis: std:c++17
// adds text to the last part of the entry with this number, or to a new part; false when there is no such entry or the part is over its size
#include <new>
struct IMemory_1402EA0D0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1402EA0D0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1402EA0D0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1402EA0D0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_1402EA0D0
{
    char* pData = nullptr;                  // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nBits = 0;           // 0x10

    void sub_0000000140208540(char* pWhere, const char* pFrom, const char* pEnd);   // 0x0000000140208540
};

struct Vector_1402EA0D0;
void sub_00000001402EA870(Vector_1402EA0D0* pVector, Item_1402EA0D0* pTo);   // 0x00000001402EA870
// iblis: differs the same function, seen through the types this unit names

struct Vector_1402EA0D0
{
    Item_1402EA0D0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1402EA0D0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1402EA0D0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1402EA0D0**>(pMemory))->pAllocate;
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
            Item_1402EA0D0* const pNew = static_cast<Item_1402EA0D0*>(Allocate(nNew * sizeof(Item_1402EA0D0), 16));
            sub_00000001402EA870(this, pNew);
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add();
};

__forceinline void Vector_1402EA0D0::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1402EA0D0* const pTo = pData + nSize;
    new (pTo) Item_1402EA0D0();
    ++nSize;
}

struct Entry_1402EA0D0
{
    int nId;                                // 0x000
    char a004[0x27C];                       // 0x004
    Vector_1402EA0D0 tParts;                              // 0x280
    char a2C8[0x248];                       // 0x298
    unsigned int nFlags;                    // 0x4E0
    char a514[0x14C];                       // 0x4E4
    Entry_1402EA0D0* pNext;                         // 0x630
};
extern Entry_1402EA0D0* g_0000000141DEE980[];   // 0x0000000141DEE980
// iblis: differs the same global, seen through the types this unit names

// 0x00000001402EA0D0
bool AddText(int nId, const char* pText, unsigned long long nLength, bool bNewPart)
{
    Entry_1402EA0D0* p = g_0000000141DEE980[static_cast<unsigned char>(nId)];
    while (p && p->nId != nId)
        p = p->pNext;
    if (!p)
        return false;
    Vector_1402EA0D0& t = p->tParts;
    if (bNewPart)
        t.Add();
    if (!t.nSize)
        return false;
    Item_1402EA0D0& tLast = t.pData[t.nSize - 1];
    tLast.sub_0000000140208540(tLast.pData + tLast.nSize, pText, pText + nLength);
    if (t.pData[t.nSize - 1].nSize > 0x4000 && (t.nSize == 1 || *reinterpret_cast<int*>(t.pData[t.nSize - 1].pData) == static_cast<int>(0xAA55AA55)))
        return false;
    if (!nLength)
        p->nFlags |= 8;
    return true;
}
