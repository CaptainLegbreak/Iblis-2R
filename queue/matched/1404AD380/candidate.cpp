// reads the two names of every row of the table into the list, then puts the first name of each through its lookup
#include <new>
#include <string.h>
struct IMemory_1404AD380
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1404AD380
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1404AD380* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1404AD380* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Row_1404AD380
{
    char a00[2];                            // 0x00
    char szFirst[0x72];                     // 0x02
    char szSecond[0x6C];                    // 0x74
};
struct DataTables_14009AA00
{
    char a0000[0x1228];                     // 0x0000
    Row_1404AD380* pRows;                   // 0x1260
    unsigned long long nRows;               // 0x1268
};
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0

struct Item_1404AD380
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
struct Text_1404AD380
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;
    char aRoom[0x30];                       // 0x18

    __forceinline Text_1404AD380() { pData = aRoom; nSize = 0; *pData = 0; *reinterpret_cast<unsigned long long*>(&pData + 2) = 0x800000000000002F; }
    __forceinline ~Text_1404AD380()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void sub_00000001404ABB60(const char* szName, Text_1404AD380* pText);   // 0x00000001404ABB60
// iblis: differs the same function, seen through the types this unit names

struct Vector_1404AD380
{
    Item_1404AD380* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1404AD380* begin() { return pData; }
    __forceinline Item_1404AD380* end() { return pData + nSize; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1404AD380* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1404AD380*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1404AD380**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1404AD380* p, Item_1404AD380* pEnd, Item_1404AD380* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1404AD380(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1404AD380* const pNew = static_cast<Item_1404AD380*>(Allocate(nNew * sizeof(Item_1404AD380), 16));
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
    __forceinline Item_1404AD380* Add()
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_1404AD380* const pTo = pData + nSize;
        new (pTo) Item_1404AD380();
        ++nSize;
        return pTo;
    }
};
struct Owner_1404AD380
{
    char a00[0x90];                         // 0x00
    Vector_1404AD380 tItems;                // 0x90

    void Load();
};
static __forceinline const Row_1404AD380* GetRow(int n)
{
    return static_cast<unsigned long long>(n) < g_0000000141D259F0->nRows && n >= 0 ? &g_0000000141D259F0->pRows[n] : nullptr;
}
static __forceinline const char* GetFirst(int n)
{
    return static_cast<unsigned long long>(n) < g_0000000141D259F0->nRows && n >= 0 ? g_0000000141D259F0->pRows[n].szFirst : nullptr;
}
static __forceinline const char* GetSecond(int n)
{
    return static_cast<unsigned long long>(n) < g_0000000141D259F0->nRows && n >= 0 ? g_0000000141D259F0->pRows[n].szSecond : nullptr;
}

// 0x00000001404AD380
void Owner_1404AD380::Load()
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
        Item_1404AD380* const p = tItems.Add();
        Copy(p->szFirst, szFirst ? szFirst : "");
        Copy(p->szSecond, szSecond ? szSecond : "");
    }
    for (Item_1404AD380& t : tItems)
    {
        Text_1404AD380 tText;
        sub_00000001404ABB60(t.szFirst, &tText);
        Copy(t.szFirst, tText.pData);
    }
}
