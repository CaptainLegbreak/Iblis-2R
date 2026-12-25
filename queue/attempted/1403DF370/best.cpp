#include "D2Assert.h"
#include <new>

struct D2ActiveRoomStrc;
struct D2CoordListStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    void* pMonsterData;                     // 0x010
};

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void* pfMember0;
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct D2BucketTable;
struct BlzIntHashTable;

DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
void sub_0000000140086A40_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140086A40

struct Node_1403D7030
{
    Node_1403D7030* pNext;                  // 0x00
    unsigned long long nEntry;              // 0x08
};

struct Map_1403D7030
{
    unsigned long long nBuckets;            // 0x00
    Node_1403D7030** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
    float flMaxLoad;                        // 0x18

    __forceinline Map_1403D7030() : flMaxLoad(1.0f)
    {
        nBuckets = 8;
        nSize = 0;
        pBuckets = nullptr;
    }

    __forceinline Map_1403D7030(const Map_1403D7030& tOther) : nBuckets(tOther.nBuckets), pBuckets(nullptr), nSize(tOther.nSize), flMaxLoad(tOther.flMaxLoad)
    {
        sub_0000000140086A40_Rehash(reinterpret_cast<BlzIntHashTable*>(this), nBuckets);
        CopyBuckets(tOther.pBuckets, pBuckets, nBuckets);
    }

    static __forceinline void CopyBuckets(Node_1403D7030** ppFrom, Node_1403D7030** ppTo, unsigned long long nCount)
    {
        if (!ppFrom)
            return;
        for (; nCount; --nCount, ++ppFrom, ++ppTo)
        {
            for (Node_1403D7030* pNode = *ppFrom; pNode; pNode = pNode->pNext)
            {
                DamageAllocator* pAllocator = sub_0000000140B3AC60();
                Node_1403D7030* pNew = static_cast<Node_1403D7030*>(pAllocator->pVTable->pfAlloc(pAllocator, sizeof(Node_1403D7030), 16));
                pNew->pNext = *ppTo;
                pNew->nEntry = pNode->nEntry;
                *ppTo = pNew;
            }
        }
    }

    ~Map_1403D7030()
    {
        Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this));
    }
};

D2UnitStrc* sub_00000001403D8060(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordListStrc* pCoordList, int nX, int nY, int nClassId, int a7, short nFlags);   // 0x00000001403D8060
void sub_00000001403D6E50(D2GameStrc* pGame, D2UnitStrc* pUnit, Map_1403D7030* pBonus);   // 0x00000001403D6E50
void sub_00000001403D76D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int bChampion, int nMin, int nMax, Map_1403D7030 tBonus);   // 0x00000001403D76D0
void sub_00000001403D81F0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordListStrc* pCoordList, D2UnitStrc* pUnit, int nMin, int nMax, short nFlags);   // 0x00000001403D81F0
void sub_00000001403DAC10(D2UnitStrc* pUnit);   // 0x00000001403DAC10
void sub_00000001403DACD0(D2UnitStrc* pUnit);   // 0x00000001403DACD0

struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];
};

struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};

struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    if (!pUnit)
        return tStyle;
    if (pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

// Spawns a monster in a room and makes it a unique one: random modifiers for the difficulty, three to six minions and a name.
// 0x00000001403DF370
D2UnitStrc* sub_00000001403DF370(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordListStrc* pCoordList, int nClassId, int bChampion, int a6, int a7, int a8, short nFlags)
{
    D2UnitStrc* pUnit = sub_00000001403D8060(pGame, pRoom, pCoordList, 0, 0, nClassId, 1, nFlags);
    if (!pUnit)
        return nullptr;
    const unsigned char nDifficulty = GetStyle(pGame, pUnit).nFirst;
    Map_1403D7030 tBonus;
    sub_00000001403D6E50(pGame, pUnit, &tBonus);
    sub_00000001403D76D0(pGame, pUnit, bChampion, nDifficulty + 1, nDifficulty + 1, tBonus);
    sub_00000001403D81F0(pGame, nullptr, pCoordList, pUnit, 3, 6, nFlags);   // the room no longer reaches the callee
    sub_00000001403DAC10(pUnit);
    sub_00000001403DACD0(pUnit);
    return pUnit;
}
