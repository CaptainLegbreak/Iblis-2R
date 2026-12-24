// iblis: std:c++17
// lists the name of every record, each in its own language
#include <new>
struct IMemory_1404AD700
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1404AD700
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1404AD700* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1404AD700* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_1404AD700
{
    char a00[0x28];                         // 0x00
};

struct Vector_1404AD700
{
    Item_1404AD700* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1404AD700* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1404AD700*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1404AD700**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1404AD700* p, Item_1404AD700* pEnd, Item_1404AD700* pTo)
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
            Item_1404AD700* const pNew = static_cast<Item_1404AD700*>(Allocate(nNew * sizeof(Item_1404AD700), 16));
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
    __forceinline Item_1404AD700& Add();
};

__forceinline Item_1404AD700& Vector_1404AD700::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1404AD700* const pTo = pData + nSize;
    new (pTo) Item_1404AD700();
    ++nSize;
    return *pTo;
}

extern "C" unsigned long long strlen(const char* sz);
extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nBytes);
#pragma intrinsic(strlen, memcpy)
struct Record_1404AD700
{
    char szName[0x60];                      // 0x00
};
struct DataTables_14009AA00
{
    char a0000[0x1890];                     // 0x0000
    Record_1404AD700* pRecords;                     // 0x18C8
    unsigned long long nRecords;            // 0x18D0
};
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
static __forceinline const Record_1404AD700* Find(int n)
{
    DataTables_14009AA00* const p = g_0000000141D259F0;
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
struct Text_1404AD700
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nBits;               // 0x10
    char aRoom[0x28];                       // 0x18

    __forceinline Text_1404AD700() : nSize(0)
    {
        pData = aRoom;
        aRoom[0] = 0;
        nBits = 0x8000000000000027;
    }
    __forceinline ~Text_1404AD700()
    {
        if (!(nBits & 0x8000000000000000))
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void sub_00000001404ABB60(const char* sz, Text_1404AD700* pOut);   // 0x00000001404ABB60
struct Owner_1404AD700
{
    char a00[0xA8];                         // 0x00
    Vector_1404AD700 tNames;                              // 0xA8

    void ListNames();
};

// 0x00000001404AD700
void Owner_1404AD700::ListNames()
{
    tNames.nSize = 0;
    for (int n = 0;; n = static_cast<int>(tNames.nSize))
    {
        const Record_1404AD700* const p = Find(n);
        if (!p)
            break;
        Copy(tNames.Add().a00, p->szName);
    }
    for (Item_1404AD700 *p = tNames.pData, *pEnd = tNames.pData + tNames.nSize; p != pEnd; ++p)
    {
        Text_1404AD700 tText;
        sub_00000001404ABB60(p->a00, &tText);
        Copy(p->a00, tText.pData);
    }
}
