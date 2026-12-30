#include "D2Assert.h"
#include <string.h>
#include <new>

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00
{
    virtual void Slot0() = 0;
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign) = 0;
};
struct AllocatorStorage { void* pVtbl; };
extern AllocatorStorage allocator;   // 0x0000000141C1BEE0
// iblis: differs called through its virtual functions here
struct Table;
Table* sub_00000001402814D0();   // 0x00000001402814D0
struct FlagMask_140299380
{
    unsigned short nWord;                   // 0x00
    unsigned short nMask;                   // 0x02
};
extern FlagMask_140299380 g_0000000141900F70[];   // 0x0000000141900F70
// iblis: differs the same table, seen through the types this unit names
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D25E60;   // 0x0000000141D25E60
extern _RTL_SRWLOCK g_0000000141D25EF8;   // 0x0000000141D25EF8
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPoolArg);   // 0x0000000140B4DC60
struct sub_000000014023A850_Value
{
    int nA;                                 // 0x00
    int nB;                                 // 0x04
    bool bSet;                              // 0x08
};
sub_000000014023A850_Value* sub_000000014023A850(sub_000000014023A850_Value* pValue);   // 0x000000014023A850

// A hash map with nothing in it.
struct EmptyMap
{
    unsigned long long nBuckets;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nCount;              // 0x10
    float flMaxLoad;                        // 0x18

    __forceinline EmptyMap() : nBuckets(8) 
    {
        nCount = 0;
        pBuckets = nullptr;
        flMaxLoad = 1.0f;
    }
};
struct Slots_14023A530
{
    sub_000000014023A850_Value aValues[16]; // 0x00
    void* pTail;                            // 0xC0

    __forceinline Slots_14023A530()
    {
        memset(this, 0, 0xC0);
        sub_000000014023A850_Value* pValue = aValues;
        for (unsigned long long n = 16; n; --n, ++pValue)
            sub_000000014023A850(pValue);
        pTail = nullptr;
    }
};

struct Maps_14023A530
{
    EmptyMap a[3];
};
struct D2PlayerDataStrc
{
    char szName[0x40];
    Table* pQuestFlags[3];                   // 0x040
    unsigned short* pWaypointData[3];       // 0x058
    char unk0x70[8];
    int nPortalFlags;                       // 0x078
    char unk0x7C[0xA0 - 0x7C];
    int nValueA0;                                // 0x0A0
    int nPortalId;                                // 0x0A4
    char unk0xA8[0xF8 - 0xA8];
    int nOwnerId;                                // 0x0F8
    int nValueFC;                                // 0x0FC
    bool nState;                             // 0x100
    char unk0x101[7];
    void* p108 = nullptr;                   // 0x108
    char a110[0x100];                       // 0x110
    void* p210 = nullptr;                   // 0x210
    Slots_14023A530* pSlots = nullptr;      // 0x218
    Maps_14023A530 tMaps;                   // 0x220

    __forceinline D2PlayerDataStrc() = default;
};
struct D2UnitStrc
{
    char unk0x000[0x10];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x1BD - 0x18];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0000[0x18A8];
    int* pPortalLevels;                     // 0x18A8
    unsigned long long nPortalLevels;       // 0x18B0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int DATATBLS_GetPortalLevelFlag(unsigned char nVersion, int nLevelId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    const int nLevels = (int)pDataTables->nPortalLevels;
    const int* pLevels = pDataTables->pPortalLevels;
    for (int i = 0; i < nLevels; ++pLevels, ++i)
    {
        if (*pLevels == nLevelId)
            return 1 << i;
    }
    return 0;
}
__forceinline void* D2Alloc(unsigned long long nSize)
{
    sub_000000014075F1C0();
    return reinterpret_cast<IAllocator_415AEB00*>(&allocator)->Allocate(nSize, 16);
}
__forceinline void WAYPOINTS_Set(unsigned short* pFlags, int nFlag)
{
    pFlags[g_0000000141900F70[nFlag].nWord] |= g_0000000141900F70[nFlag].nMask;
}
__forceinline unsigned short* WAYPOINTS_Create()
{
    unsigned short* pFlags = static_cast<unsigned short*>(D2Alloc(16));
    memset(pFlags, 0, 16);
    pFlags[0] = 0x102;
    WAYPOINTS_Set(pFlags, 0);
    return pFlags;
}
__forceinline D2PlayerDataStrc* CreateData()
{
    return new (D2Alloc(sizeof(D2PlayerDataStrc))) D2PlayerDataStrc();
}

// Makes the data of a new player: quests and waypoints for each difficulty, no portals but the first town's.
// 0x000000014023A530
void sub_000000014023A530(D2UnitStrc* pUnit)
{
    // non-original: an object with an empty destructor; the assert blocks stand in the order they have in such a function.
    struct Scope { ~Scope() {} } tScope;
    D2_ASSERT(pUnit);
    D2_ASSERT(!pUnit->pPlayerData);

    pUnit->pPlayerData = CreateData();
    pUnit->pPlayerData->szName[0] = 0;

    for (int i = 0; i < 3; ++i)
    {
        pUnit->pPlayerData->pQuestFlags[i] = sub_00000001402814D0();
        pUnit->pPlayerData->pWaypointData[i] = WAYPOINTS_Create();
    }
    pUnit->pPlayerData->nValueA0 = -1;
    pUnit->pPlayerData->nPortalId = -1;
    pUnit->pPlayerData->nPortalFlags = DATATBLS_GetPortalLevelFlag(pUnit->nItemsTxtVersion, 1);
    pUnit->pPlayerData->nValueFC = -1;
    pUnit->pPlayerData->nOwnerId = -1;
    pUnit->pPlayerData->nState = false;
    AcquireSRWLockExclusive(&g_0000000141D25EF8);
    void* pMemory = sub_0000000140B4DC60(&g_0000000141D25E60);
    ReleaseSRWLockExclusive(&g_0000000141D25EF8);
    pUnit->pPlayerData->pSlots = new (pMemory) Slots_14023A530;
}
