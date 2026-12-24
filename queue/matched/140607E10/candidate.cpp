#include <new>

struct Object_140226DC0;
void sub_0000000140226DC0(Object_140226DC0* pObject);   // 0x0000000140226DC0
struct Unit_140213940;
void sub_000000014020DA40(Unit_140213940*,void*,int,int); // 0x000000014020DA40
void* sub_0000000140236D60(unsigned char nFirst, int nSecond);   // 0x0000000140236D60
// iblis: differs the first argument is a byte: the original narrows it again at the call
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Extra_140607E10
{
    unsigned long long aValues[5];
};

struct Unit_140607E10
{
    char aUnknown00[0x38];
    Extra_140607E10* pExtra;                // 0x38
};

struct Array_1400850D0
{
    Unit_140607E10** pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Append(Unit_140607E10* const& pUnit);
};
void sub_00000001400850D0(Array_1400850D0* pThis, unsigned long long nRequired);   // 0x00000001400850D0

inline void Array_1400850D0::Append(Unit_140607E10* const& pUnit)
{
    unsigned long long nIndex = &pUnit - pData;
    if (nCount == nCapacity)
        sub_00000001400850D0(this, nCapacity + 1);
    Unit_140607E10** pSlot = &pData[nCount];
    if (nIndex < nCount)
        *pSlot = pData[nIndex];
    else
        *pSlot = pUnit;
    ++nCount;
}

// Makes an item of the given kind, keeps it in the list and gives it a zeroed extra block when it has none.
// 0x0000000140607E10
Unit_140607E10* sub_0000000140607E10(Array_1400850D0* pItems, unsigned char nCode)
{
    unsigned int nKind = nCode;
    Unit_140607E10* pUnit = (Unit_140607E10*)sub_0000000140236D60((unsigned char)nKind, 4);
    if (pUnit)
    {
        pItems->Append(pUnit);
        sub_0000000140226DC0((Object_140226DC0*)pUnit);
        if (!pUnit->pExtra)
        {
            sub_000000014075F1C0();
            pUnit->pExtra = new (((D2AllocatorStrc*)((char*)&allocator))->Alloc(sizeof(Extra_140607E10), 0x10)) Extra_140607E10();
        }
        sub_000000014020DA40((Unit_140213940*)pUnit, nullptr, 0, 0);
    }
    return pUnit;
}
