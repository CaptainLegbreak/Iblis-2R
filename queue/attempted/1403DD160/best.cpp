// Turns a monster into a champion: marks it, counts it on its region unless it is ignored there, rolls its champion
// modifiers at its level (the game's difficulty unless its state says otherwise) with the bonus weights 0x1403D3890
// collects, refreshes it and flags it.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct Region_1403DD160
{
    char unk0x000[0x2D4];
    int nChampions;                         // 0x2D4
};
struct D2GameStrc
{
    char unk0x000[0x104];
    unsigned char nSlot;                    // 0x104
    char unk0x105[0x1D0 - 0x105];
    Region_1403DD160* pRegions[1];          // 0x1D0
};
struct Level_1403DD160
{
    int n00;                                // 0x00
    unsigned char nLevel;                   // 0x04
    char unk0x05[3];
};
struct State_1403DD160
{
    char unk0x00[0x14];
    Level_1403DD160 tLevel;                 // 0x14
    char unk0x1C[0x38 - 0x1C];
};
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned short wTypeFlags;              // 0x1A
    char unk0x1C[0x20 - 0x1C];
    unsigned char nMonUMods[9];             // 0x20
    char unk0x29[0x30 - 0x29];
    unsigned short nFlags30;                // 0x30
    char unk0x32[0x74 - 0x32];
    int nOwnerIndex;                        // 0x74
    State_1403DD160 tState;                 // 0x78
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x10 - 0x04];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x124 - 0x18];
    unsigned int dwFlagEx;                  // 0x124
};

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};
D2AllocatorStrc* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs a typed allocator view with Alloc in slot 1, the same object
struct Pair_1403D3A30
{
    unsigned char nKey;                     // 0x00
    char unk0x01[3];
    int nValue;                             // 0x04
};
struct Node_1403D3A30
{
    Node_1403D3A30* pNext;                  // 0x00
    Pair_1403D3A30 tPair;                   // 0x08
};
struct ByteHashTable_97460;
void sub_0000000140097460_Rehash(ByteHashTable_97460* pMap, unsigned long long nRequested);   // 0x0000000140097460
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Map_1403D3A30
{
    unsigned long long nBuckets;            // 0x00
    Node_1403D3A30** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Map_1403D3A30()
    {
        nBuckets = 8;
        fMaxLoad = 1.0f;
        nSize = 0;
        pBuckets = nullptr;
    }
    __forceinline Map_1403D3A30(const Map_1403D3A30& o)
        : nBuckets(o.nBuckets), pBuckets(nullptr), nSize(o.nSize), fMaxLoad(o.fMaxLoad)
    {
        sub_0000000140097460_Rehash(reinterpret_cast<ByteHashTable_97460*>(this), o.nBuckets);
        if (o.pBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                for (Node_1403D3A30* p = o.pBuckets[i]; p; p = p->pNext)
                {
                    Node_1403D3A30* pNode = static_cast<Node_1403D3A30*>(sub_0000000140BB4BD0()->Alloc(sizeof(Node_1403D3A30), 0x10));
                    pNode->pNext = pBuckets[i];
                    pNode->tPair = p->tPair;
                    pBuckets[i] = pNode;
                }
            }
        }
    }
    ~Map_1403D3A30()
    {
        Member_140079D20(reinterpret_cast<D2BucketTable*>(this));
    }
};

struct Unit;
int STATLIST_GetUnitAlignment(Unit* pUnit);   // 0x0000000140255080
void sub_00000001403D3890(D2GameStrc* pGame, D2UnitStrc* pUnit, Map_1403D3A30* pBonus);   // 0x00000001403D3890
void sub_00000001403D4020(D2GameStrc* pGame, D2UnitStrc* pUnit, int bChampion, int nMin, int nMax, Map_1403D3A30 tBonus);   // 0x00000001403D4020
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_00000001403D7330(D2UnitStrc* pUnit);   // 0x00000001403D7330
void sub_00000001403D7400(D2UnitStrc* pUnit);   // 0x00000001403D7400

__forceinline D2MonsterDataStrc* GetMonsterData(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}
__forceinline unsigned char* MONSTERS_GetUMods(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nMonUMods;
    return nullptr;
}
__forceinline unsigned char* MONSTERS_GetDataUMods(D2MonsterDataStrc* pData)
{
    if (!pData)
        return nullptr;
    return pData->nMonUMods;
}
__forceinline int MONSTERS_GetOwnerIndex(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nOwnerIndex;
    return 0;
}
__forceinline bool MONSTERS_HasTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return (pUnit->pMonsterData->wTypeFlags & nFlag) != 0;
    return false;
}
__forceinline void MONSTERS_SetTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->wTypeFlags |= nFlag;
}

// 0x00000001403DD160
void sub_00000001403DD160(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    if (!MONSTERS_GetDataUMods(GetMonsterData(pUnit)))
        return;
    MONSTERS_SetTypeFlag(pUnit, 1);

    if (pUnit->dwUnitType == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        if (!pData || !(pData->nFlags30 & 2))
        {
            Region_1403DD160* pRegion = pGame->pRegions[MONSTERS_GetOwnerIndex(pUnit)];
            if (pRegion && !MONSTERS_HasTypeFlag(pUnit, 8) && STATLIST_GetUnitAlignment(reinterpret_cast<Unit*>(pUnit)) != 2)
                ++pRegion->nChampions;
        }
        MONSTERS_SetTypeFlag(pUnit, 8);
    }

    unsigned char nLevel = pGame->nSlot;
    D2MonsterDataStrc* pData = GetMonsterData(pUnit);
    if (pData && (pData->nFlags30 & 4))
    {
        const State_1403DD160 tState = pData->tState;
        const Level_1403DD160 tLevel = tState.tLevel;
        nLevel = tLevel.nLevel;
    }

    Map_1403D3A30 tBonus;
    sub_00000001403D3890(pGame, pUnit, &tBonus);
    sub_00000001403D4020(pGame, pUnit, 1, nLevel + 1, nLevel + 1, tBonus);
    UNITS_GetRoom(pUnit);
    sub_00000001403D7330(pUnit);
    sub_00000001403D7400(pUnit);
    pUnit->dwFlagEx |= 0x800;
    pData = GetMonsterData(pUnit);
    if (pData)
        pData->nFlags30 |= 8;
}
