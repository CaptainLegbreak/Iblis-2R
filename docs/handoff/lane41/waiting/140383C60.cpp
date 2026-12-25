#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SkillRecordStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillRecordStrc* pSkillsTxt;          // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x34 - 0x10];
    unsigned char nSkillMode;                  // 0x34
    char unk0x35[0x40 - 0x35];
    int nSkillLevel;                        // 0x40
    char unk0x44[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
    char unk0x50[4];
    int nCharges;                           // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    char unk0x08[0x18 - 0x08];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
};
struct D2MonsterDataStrc
{
    D2MonStatsTxt* pMonstatsTxt;            // 0x00
    char unk0x08[0x30 - 0x08];
    D2AiControlStrc* pAiControl;            // 0x30
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x038
    char unk0x40[0x100 - 0x40];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    unsigned int dwOwnerGUID;              // 0x12C
    char unk0x130[0x158 - 0x130];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct CountNode
{
    CountNode* pNext;                       // 0x00
    short nKey;                             // 0x08
    int nValue;                             // 0x0C
};
struct IAllocator_415AEB00
{
    virtual void Slot00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);       // 0x20
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct CountMap
{
    unsigned long long nBuckets;            // 0x00
    CountNode** ppBuckets;                  // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                CountNode* pNode = ppBuckets[i];
                while (pNode)
                {
                    CountNode* pNext = pNode->pNext;
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};
struct InactiveItemNode
{
    void* p00;                              // 0x00
    InactiveItemNode* pNext;                // 0x08
};
struct InactiveData
{
    void* p00;                              // 0x00
    void* pBuffer;                          // 0x08
};
struct InactiveMonsterNode
{
    char unk0x00[0x0C];
    int dwUnitId;                           // 0x0C
    char unk0x10[0x10];
    InactiveItemNode* pItems;               // 0x20
    struct InactiveData* pInner;            // 0x28
    char unk0x30[0xB0 - 0x30];
    InactiveMonsterNode* pNext;             // 0xB0
};
struct InactiveRoomNode
{
    char unk0x00[0x10];
    InactiveMonsterNode* pMonsters;         // 0x10
    void* pUnits;                           // 0x18
    InactiveRoomNode* pNext;                // 0x20
};
struct Array_000000014009C390
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    unsigned long long size() const { return nCount; }
    bool empty() const { return nCount == 0; }
    int* begin() { return pData; }
    int* end() { return pData + nCount; }
    int& front() { return pData[0]; }
    void clear() { nCount = 0; }
    int* erase(int* pFirst, int* pLast)
    {
        if (pFirst == pLast)
            return pLast;
        int* pNewEnd = Move(pLast, end(), pFirst);
        nCount = pNewEnd - pData;
        return pFirst;
    }
    static int* Move(int* pFirst, int* pLast, int* pDest)
    {
        const long long nItems = pLast - pFirst;
        memmove(pDest, pFirst, nItems * sizeof(int));
        return pDest + nItems;
    }
};
struct ColossalAncients
{
    int aObjectIds[3];                      // 0x00
    int aMonsterIds[3];                     // 0x0C
    int aStates[3];                         // 0x18
    int nState;                             // 0x24
    int nObjectId;                          // 0x28
    Array_000000014009C390 tUnitIds;        // 0x30
    int aCounts[3];                         // 0x48
    Array_000000014009C390 tSpawnedIds;     // 0x58
    bool bTurnDone;                         // 0x70
    CountMap tCounts;                       // 0x78
    char unk0x98[4];
    int aFirstFrames[3];                    // 0x9C
    int aSecondFrames[3];                   // 0xA8
    int aDeathFrames[4];                    // 0xB4
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x16C - 0x107];
    unsigned int nSkillUseCounter;                   // 0x16C
    int frame;                              // 0x170
    char unk0x174[0x1B0 - 0x174];
    InactiveRoomNode** pInactiveUnitList;   // 0x1B0
    char unk0x1B8[0x2230 - 0x1B8];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    char unk0x3630[0x17680 - 0x3630];
    ColossalAncients tAncients;             // 0x17680
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x28 - 0x08];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
};
struct D2DataTablesStrc
{
    char unk0x000[0xF60];
    int nMonStatsTxtRecordCount;            // 0xF60
    char unk0xF64[0x14E0 - 0xF64];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct Record_1400670E0
{
    char unk0x000[0x1C4];
    short nSkill[8];                        // 0x1C4
};

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** UNITS_GetPlayerData(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

// iblis: differs the same object, seen through the types this unit names
// iblis: differs the same object, seen through the types this unit names

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = UNITS_GetPlayerData(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}


bool ACT5Q5_RemoveAncientMonster(D2GameStrc* pGame, unsigned int nUnitId);   // 0x0000000140383AF0
void sub_00000001403307F0(D2GameStrc* pGame, unsigned short nUnitType, unsigned short nClassId, unsigned char nAct);   // 0x00000001403307F0
// iblis: differs the second argument is the unit type, a 16-bit number, and no pointer
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380

inline void HeapFree(void* pMemory)
{
    sub_000000014075F1C0();
    reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pMemory);
}

// The record's own teardown, kept here as the link saw it: it never reads its first argument.
// 0x000000014032F5E0
static __declspec(noinline) void sub_000000014032F5E0(void* pOwner, InactiveMonsterNode* pRecord)
{
    InactiveData* pInner = pRecord->pInner;
    if (pInner)
    {
        sub_000000014075F1C0();
        if (pInner->pBuffer)
            reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pInner->pBuffer);
        HeapFree(pInner);
    }
    HeapFree(pRecord);
}

inline void FreeInactiveItems(D2GameStrc* pGame, InactiveItemNode* pItem)
{
    while (pItem)
    {
        InactiveItemNode* pNext = pItem->pNext;
        HeapFree(pItem);
        pItem = pNext;
    }
}

// Drops the record of a monster that waits in a room that isn't active.
inline void SUNITINACTIVE_RemoveMonster(D2GameStrc* pGame, int nUnitId, unsigned char nAct)
{
    for (InactiveRoomNode* pRoom = pGame->pInactiveUnitList[nAct]; pRoom; pRoom = pRoom->pNext)
    {
        InactiveMonsterNode* pPrevious = nullptr;
        for (InactiveMonsterNode* pNode = pRoom->pMonsters; pNode; pNode = pNode->pNext)
        {
            if (pNode->dwUnitId == nUnitId)
            {
                if (pNode == pRoom->pMonsters)
                    pRoom->pMonsters = pNode->pNext;
                else
                    pPrevious->pNext = pNode->pNext;
                FreeInactiveItems(pGame, pNode->pItems);
                sub_000000014032F5E0(pGame, pNode);
                return;
            }
            pPrevious = pNode;
        }
    }
}

// Ends the fight with the colossal ancients: takes them and what they called away, and puts the statues back.
// 0x0000000140383C60
void sub_0000000140383C60(D2GameStrc* pGame)
{
    ColossalAncients* pAncients = &pGame->tAncients;
    if (pAncients->tUnitIds.empty())
        return;
    for (int i = 0; i < 3; ++i)
    {
        if (pAncients->aMonsterIds[i] && !ACT5Q5_RemoveAncientMonster(pGame, pAncients->aMonsterIds[i]))
            sub_00000001403307F0(pGame, 1, (unsigned short)(i + 0x2E9), 4);
        D2UnitStrc* pStatue = SUNIT_GetServerUnit(pGame, 2, pAncients->aObjectIds[i]);
        if (pStatue)
            UNITS_ChangeAnimMode(pStatue, 0);
        pAncients->aStates[i] = 0;
        pAncients->aCounts[i] = 0;
    }
    for (const int& nSpawnedId : pGame->tAncients.tSpawnedIds)
    {
        if (!ACT5Q5_RemoveAncientMonster(pGame, nSpawnedId))
            SUNITINACTIVE_RemoveMonster(pGame, nSpawnedId, 4);
    }
    pAncients->tSpawnedIds.clear();
    pAncients->tUnitIds.clear();
    pAncients->tCounts.Clear();
    pAncients->bTurnDone = false;
    pAncients->nState = 0;
    D2UnitStrc* pAltar = SUNIT_GetServerUnit(pGame, 2, pAncients->nObjectId);
    if (pAltar)
        UNITS_ChangeAnimMode(pAltar, pAncients->nState);
}
