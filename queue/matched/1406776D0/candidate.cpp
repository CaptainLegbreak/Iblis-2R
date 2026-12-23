#include <new>

struct Object_14026DD00;
void sub_000000014026DD00(Object_14026DD00* pObject);   // 0x000000014026DD00
struct Unit_140213940;
void sub_00000001402537A0(Unit_140213940*,void*,int,int); // 0x00000001402537A0
void* sub_000000014027DC70(unsigned char nFirst, int nSecond);   // 0x000000014027DC70
// iblis: differs the first argument is a byte: the original narrows it again at the call
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Extra_1406776D0
{
    unsigned long long aValues[5];
};

struct Unit_1406776D0
{
    char aUnknown00[0x38];
    Extra_1406776D0* pExtra;                // 0x38
};

struct Array_1400959F0
{
    Unit_1406776D0** pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Append(Unit_1406776D0* const& pUnit);
};
void sub_00000001400959F0(Array_1400959F0* pThis, unsigned long long nRequired);   // 0x00000001400959F0

inline void Array_1400959F0::Append(Unit_1406776D0* const& pUnit)
{
    unsigned long long nIndex = &pUnit - pData;
    if (nCount == nCapacity)
        sub_00000001400959F0(this, nCapacity + 1);
    Unit_1406776D0** pSlot = &pData[nCount];
    if (nIndex < nCount)
        *pSlot = pData[nIndex];
    else
        *pSlot = pUnit;
    ++nCount;
}

// Makes an item of the given kind, keeps it in the list and gives it a zeroed extra block when it has none.
// 0x00000001406776D0
Unit_1406776D0* sub_00000001406776D0(Array_1400959F0* pItems, unsigned char nCode)
{
    unsigned int nKind = nCode;
    Unit_1406776D0* pUnit = (Unit_1406776D0*)sub_000000014027DC70((unsigned char)nKind, 4);
    if (pUnit)
    {
        pItems->Append(pUnit);
        sub_000000014026DD00((Object_14026DD00*)pUnit);
        if (!pUnit->pExtra)
        {
            sub_00000001407D0100();
            pUnit->pExtra = new (((D2AllocatorStrc*)((char*)&allocator))->Alloc(sizeof(Extra_1406776D0), 0x10)) Extra_1406776D0();
        }
        sub_00000001402537A0((Unit_140213940*)pUnit, nullptr, 0, 0);
    }
    return pUnit;
}
