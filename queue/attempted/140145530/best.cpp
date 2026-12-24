#include "D2Assert.h"

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct _RTL_SRWLOCK
{
    void* Ptr;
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Item_140145530
{
    long long n00;
    long long n08;
};

// An item list with room for 64 items inside it; a negative capacity (top bit set) marks the inline storage.
struct ItemList_140145530
{
    Item_140145530* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    Item_140145530 aInline[64];             // 0x18

    ItemList_140145530() : pData(aInline), nSize(0), nCapacity((long long)0x8000000000000040ull) {}
    ~ItemList_140145530()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Record_140145530
{
    wchar_t aName[20];                      // 0x000
    ItemList_140145530 tItems;              // 0x028
    unsigned long long n440;                // 0x440
    unsigned long long n448;                // 0x448
    int n450;                               // 0x450
    int n454;                               // 0x454

    Record_140145530& operator=(Record_140145530&& tOther);   // 0x00000001400E0EE0
};

struct Unit_140145530
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x74];
    Record_140145530* pRecord;              // 0x78
};

void sub_00000001400E2A20(Unit_140145530* pUnit);   // 0x00000001400E2A20

struct sub_0000000140BC7BB0_Object;
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
extern sub_0000000140BC7BB0_Object g_0000000141E11F50;   // 0x0000000141E11F50
extern _RTL_SRWLOCK g_0000000141E11FE8;   // 0x0000000141E11FE8

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Gives the unit a fresh record from the pool, resets it, and refreshes the graphics of players, monsters and objects.
// 0x0000000140145530
void sub_0000000140145530(Unit_140145530* pUnit)
{
    AcquireSRWLockExclusive(&g_0000000141E11FE8);
    void* pMemory = sub_0000000140BC8000(&g_0000000141E11F50);
    ReleaseSRWLockExclusive(&g_0000000141E11FE8);
    Record_140145530* pRecord = new (pMemory) Record_140145530();
    D2_ASSERT(pRecord);
    *pRecord = Record_140145530();
    pRecord->n450 = 2;
    pRecord->n454 = 2;
    pUnit->pRecord = pRecord;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 2:
        sub_00000001400E2A20(pUnit);
        break;
    case 3:
    case 4:
        break;
    default:
        D2_ASSERT(false);
    }
}
