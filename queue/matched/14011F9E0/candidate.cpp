#include "D2Assert.h"

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct _RTL_SRWLOCK
{
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Item_14011F9E0
{
    long long n00;
    long long n08;
};

// An item list with room for 64 items inside it; a negative capacity (top bit set) marks the inline storage.
struct ItemList_14011F9E0
{
    Item_14011F9E0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    union                                   // 0x10
    {
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nWord;
    };
    Item_14011F9E0 aInline[64];             // 0x18

    ItemList_14011F9E0()
    {
        nSize = 0;
        nWord = 0x8000000000000040ull;
        pData = aInline;
    }
    void Init()
    {
        pData = aInline;
        nWord = 0x8000000000000040ull;
        nSize = 0;
    }
    ~ItemList_14011F9E0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Record_14011F9E0
{
    wchar_t aName[20];                      // 0x000
    ItemList_14011F9E0 tItems;              // 0x028
    unsigned long long n440;                // 0x440
    unsigned long long n448;                // 0x448
    int n450;                               // 0x450
    int n454;                               // 0x454

    Record_14011F9E0& operator=(Record_14011F9E0&& tOther);   // 0x00000001400C97B0
};

struct Unit_14011F9E0
{
    int dwUnitType;                         // 0x00
    int id;                                 // 0x08
    int mode;                               // 0x0C
    char pad10[0x68];
    Record_14011F9E0* pRecord;              // 0x78
};

void sub_00000001400CB3B0(Unit_14011F9E0* pUnit, int nMode);   // 0x00000001400CB3B0
// iblis: differs the same parameters, under the types this unit uses

struct sub_0000000140B4D810_Object;
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
extern sub_0000000140B4D810_Object g_0000000141D22D10;   // 0x0000000141D22D10
extern _RTL_SRWLOCK g_0000000141D22DA8;   // 0x0000000141D22DA8

inline int UNITS_GetUnitType(Unit_14011F9E0* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

// Gives the unit a fresh record from the pool, resets it, and refreshes the graphics of players, monsters and objects.
// 0x000000014011F9E0
void sub_000000014011F9E0(Unit_14011F9E0* pUnit)
{
    AcquireSRWLockExclusive(&g_0000000141D22DA8);
    void* pMemory = sub_0000000140B4DC60(&g_0000000141D22D10);
    ReleaseSRWLockExclusive(&g_0000000141D22DA8);
    Record_14011F9E0* pRecord = (Record_14011F9E0*)pMemory;
    memset(pRecord, 0, sizeof(Record_14011F9E0));
    pRecord->tItems.Init();
    D2_ASSERT(pRecord);
    *pRecord = Record_14011F9E0{};
    pRecord->n450 = 2;
    pRecord->n454 = 2;
    pUnit->pRecord = pRecord;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 2:
        sub_00000001400CB3B0(pUnit, pUnit->mode);
        break;
    case 3:
    case 4:
        break;
    default:
        D2_ASSERT(false);
    }
}
