// iblis: std:c++17
// lists the name of every record, each in its own language
#include <new>
struct IMemory_14051BA90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_14051BA90
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14051BA90* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_14051BA90* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_14051BA90
{
    char a00[0x28];                         // 0x00
};

struct Vector_14051BA90
{
    Item_14051BA90* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14051BA90* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_14051BA90*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_14051BA90**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_14051BA90* p, Item_14051BA90* pEnd, Item_14051BA90* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14051BA90* const pNew = static_cast<Item_14051BA90*>(Allocate(nNew * sizeof(Item_14051BA90), 16));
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
    __forceinline Item_14051BA90& Add();
};

__forceinline Item_14051BA90& Vector_14051BA90::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14051BA90* const pTo = pData + nSize;
    new (pTo) Item_14051BA90();
    ++nSize;
    return *pTo;
}

extern "C" unsigned long long strlen(const char* sz);
extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nBytes);
#pragma intrinsic(strlen, memcpy)
struct Record_14051BA90
{
    char szName[0x60];                      // 0x00
};
struct DataTables_1400AB780
{
    char a0000[0x18C8];                     // 0x0000
    Record_14051BA90* pRecords;                     // 0x18C8
    unsigned long long nRecords;            // 0x18D0
};
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
// iblis: differs the same global, seen through the types this unit names
static __forceinline const Record_14051BA90* Find(int n)
{
    DataTables_1400AB780* const p = g_0000000141E14C70;
    if (static_cast<unsigned long long>(n) >= p->nRecords || n < 0)
        return nullptr;
    return &p->pRecords[n];
}
static __forceinline const unsigned long long& Smaller(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
template<unsigned long long N> static __forceinline void Copy(char (&aTo)[N], const char* sz)
{
    const unsigned long long nLength = strlen(sz);
    const unsigned long long nRoom = N - 1;
    const unsigned long long n = nLength < nRoom ? nLength : nRoom;
    memcpy(aTo, sz, n);
    aTo[n] = 0;
}
struct Text_14051BA90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nBits;               // 0x10
    char aRoom[0x28];                       // 0x18

    __forceinline Text_14051BA90() : nSize(0)
    {
        pData = aRoom;
        aRoom[0] = 0;
        nBits = 0x8000000000000027;
    }
    __forceinline ~Text_14051BA90()
    {
        if (!(nBits & 0x8000000000000000))
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
void sub_0000000140519EF0(const char* sz, Text_14051BA90* pOut);   // 0x0000000140519EF0
struct Owner_14051BA90
{
    char a00[0xA8];                         // 0x00
    Vector_14051BA90 tNames;                              // 0xA8

    void ListNames();
};

// 0x000000014051BA90
void Owner_14051BA90::ListNames()
{
    tNames.nSize = 0;
    for (int n = 0;; n = static_cast<int>(tNames.nSize))
    {
        const Record_14051BA90* const p = Find(n);
        if (!p)
            break;
        Copy(tNames.Add().a00, p->szName);
    }
    for (Item_14051BA90 *p = tNames.pData, *pEnd = tNames.pData + tNames.nSize; p != pEnd; ++p)
    {
        Text_14051BA90 tText;
        sub_0000000140519EF0(p->a00, &tText);
        Copy(p->a00, tText.pData);
    }
}
