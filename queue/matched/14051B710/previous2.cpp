// reads the two names of every row of the table into the list, then puts the first name of each through its lookup
#include <new>
#include <string.h>
struct IMemory_14051B710
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_14051B710
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14051B710* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_14051B710* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Row_14051B710
{
    char a00[2];                            // 0x00
    char szFirst[0x72];                     // 0x02
    char szSecond[0x6C];                    // 0x74
};
struct DataTables_1400AB780
{
    char a0000[0x1260];                     // 0x0000
    Row_14051B710* pRows;                   // 0x1260
    unsigned long long nRows;               // 0x1268
};
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
// iblis: differs the same global, seen through the types this unit names

struct Item_14051B710
{
    char szFirst[0x30];                     // 0x00
    char szSecond[0x30];                    // 0x30
};
static __forceinline void Copy(char* pTo, const char* pFrom)
{
    unsigned long long n = strlen(pFrom);
    n = n < 0x2F ? n : 0x2F;
    memcpy(pTo, pFrom, n);
    pTo[n] = 0;
}
struct Text_14051B710
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;
    char aRoom[0x30];                       // 0x18

    __forceinline Text_14051B710() { pData = aRoom; nSize = 0; *pData = 0; *reinterpret_cast<unsigned long long*>(&pData + 2) = 0x800000000000002F; }
    __forceinline ~Text_14051B710()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
void sub_0000000140519EF0(const char* szName, Text_14051B710* pText);   // 0x0000000140519EF0
// iblis: differs the same function, seen through the types this unit names

struct Vector_14051B710
{
    Item_14051B710* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_14051B710* begin() { return pData; }
    __forceinline Item_14051B710* end() { return pData + nSize; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14051B710* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_14051B710*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_14051B710**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_14051B710* p, Item_14051B710* pEnd, Item_14051B710* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14051B710(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14051B710* const pNew = static_cast<Item_14051B710*>(Allocate(nNew * sizeof(Item_14051B710), 16));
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
    __forceinline Item_14051B710* Add()
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_14051B710* const pTo = pData + nSize;
        new (pTo) Item_14051B710();
        ++nSize;
        return pTo;
    }
};
struct Owner_14051B710
{
    char a00[0x90];                         // 0x00
    Vector_14051B710 tItems;                // 0x90

    void Load();
};
static __forceinline const Row_14051B710* GetRow(int n)
{
    return static_cast<unsigned long long>(n) < g_0000000141E14C70->nRows && n >= 0 ? &g_0000000141E14C70->pRows[n] : nullptr;
}
static __forceinline const char* GetFirst(int n)
{
    return static_cast<unsigned long long>(n) < g_0000000141E14C70->nRows && n >= 0 ? g_0000000141E14C70->pRows[n].szFirst : nullptr;
}
static __forceinline const char* GetSecond(int n)
{
    return static_cast<unsigned long long>(n) < g_0000000141E14C70->nRows && n >= 0 ? g_0000000141E14C70->pRows[n].szSecond : nullptr;
}

// 0x000000014051B710
void Owner_14051B710::Load()
{
    tItems.nSize = 0;
    int nFirst = 0;
    int nSecond = 0;
    for (;; nSecond = nFirst = static_cast<int>(tItems.nSize))
    {
        const char* const szFirst = GetFirst(nFirst);
        const char* const szSecond = GetSecond(nSecond);
        if (!szFirst && !szSecond)
            break;
        Item_14051B710* const p = tItems.Add();
        Copy(p->szFirst, szFirst ? szFirst : "");
        Copy(p->szSecond, szSecond ? szSecond : "");
    }
    for (Item_14051B710& t : tItems)
    {
        Text_14051B710 tText;
        sub_0000000140519EF0(t.szFirst, &tText);
        Copy(t.szFirst, tText.pData);
    }
}
