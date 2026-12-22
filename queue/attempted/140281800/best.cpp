#include "D2Assert.h"

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct Allocator_140281800
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

inline Allocator_140281800* GetAllocator()
{
    sub_00000001407D0100();
    return reinterpret_cast<Allocator_140281800*>(g_0000000141D0B100);
}

struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E150E0;   // 0x0000000141E150E0
extern _RTL_SRWLOCK g_0000000141E15178;   // 0x0000000141E15178
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

struct Inventory;
void sub_0000000140284FD0(Inventory* self);   // 0x0000000140284FD0
struct Table_140281800
{
    char unk0x00[0x20];
    void Clear();   // 0x0000000140085E30
    ~Table_140281800() { Clear(); }
};
struct Waypoints_140281800 { unsigned short wSignature; };
struct Quests_140281800 { void* pBuffer; };

struct PlayerData_140281800
{
    char unk0x00[0x40];
    Quests_140281800* apQuests[3];          // 0x40
    Waypoints_140281800* apWaypoints[3];    // 0x58
    char unk0x70[0x108 - 0x70];
    Inventory* pTrade;                      // 0x108
    char unk0x110[0x218 - 0x110];
    char* pNode;                            // 0x218
    Table_140281800 t220;                   // 0x220
    Table_140281800 t240;                   // 0x240
    Table_140281800 t260;                   // 0x260

    void Destroy() { t260.Clear(); t240.Clear(); t220.Clear(); if (pTrade) sub_0000000140284FD0(pTrade); }
};
struct Unit_140281800
{
    char unk0x00[0x10];
    PlayerData_140281800* pPlayerData;      // 0x10
};

inline void FreeNode(char* pNode)
{
    if (pNode)
    {
        struct G_ { decltype(&g_0000000141E15178) p; G_(decltype(&g_0000000141E15178) q) : p(q) { AcquireSRWLockExclusive(p); } ~G_() { ReleaseSRWLockExclusive(p); } } g_(&g_0000000141E15178);
        sub_0000000140BC8180(&g_0000000141E150E0, pNode);
    }
}
inline void FreeQuests(Quests_140281800* pQuests)
{
    if (pQuests)
    {
        Allocator_140281800* pAllocator = GetAllocator();
        void* pBuffer = pQuests->pBuffer;
        if (pBuffer)
            pAllocator->Free(pBuffer);
        GetAllocator()->Free(pQuests);
    }
}
inline void FreeWaypoints(Waypoints_140281800* pWaypoints)
{
    if (pWaypoints->wSignature != 0x102)
    {
        D2_ASSERT(pWaypoints->wSignature == 0 || pWaypoints->wSignature == 0x101);
        pWaypoints->wSignature = 0x102;
    }
    GetAllocator()->Free(pWaypoints);
}

template <class T> inline void Delete(Allocator_140281800* pAllocator, T* pData)
{
    if (pData)
    {
        pData->Destroy();
        pAllocator->Free(pData);
    }
}

// Frees the unit's player data: the node, three quest records, three waypoint records, the trade inventory and the data itself.
// 0x0000000140281800
void sub_0000000140281800(Unit_140281800* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->pPlayerData);
    FreeNode(pUnit->pPlayerData->pNode);
    for (long long i = 0; i < 3; ++i)
    {
        FreeQuests(pUnit->pPlayerData->apQuests[i]);
        FreeWaypoints(pUnit->pPlayerData->apWaypoints[i]);
    }
    Delete(GetAllocator(), pUnit->pPlayerData);
    pUnit->pPlayerData = nullptr;
}
