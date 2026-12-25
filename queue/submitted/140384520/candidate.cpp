#include "D2Assert.h"
#include "D2R/SkillLevel.h"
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
struct CountMap
{
    unsigned long long nBuckets;            // 0x00
    CountNode** ppBuckets;                  // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    CountNode* Find(long long nKey) const
    {
        if (!ppBuckets)
            return 0;
        CountNode** ppSlot = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (CountNode* pNode = *ppSlot; pNode && (short)nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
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
    char unk0x174[0x2230 - 0x174];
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

Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
void sub_0000000140383970(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCount);   // 0x0000000140383970
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same object, seen through the types this unit names
int SKILLS_StartSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nLevel, int bSkipMana);   // 0x0000000140365D70
void sub_00000001403660C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nLevel, int a5, int a6, int a7);   // 0x00000001403660C0
int sub_0000000140366020(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nLevel);   // 0x0000000140366020

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline const int& Max(const int& a, const int& b)
{
    return a >= b ? a : b;
}

inline const int& Min(const int& a, const int& b)
{
    return b < a ? b : a;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

// Whether the monster's record names the skill.
inline int AIUTIL_MonsterHasSkill(D2UnitStrc* pUnit, short nSkillId)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return 0;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    for (int i = 0; i < 8; ++i)
    {
        if (pRecord->nSkill[i] == nSkillId)
            return 1;
    }
    return 0;
}

// The skill's highest level that isn't bound to an item's charges, one of the unit's own before one an item gives.
inline D2SkillStrc* SKILLS_GetHighestLevelSkill(D2UnitStrc* pUnit, int nSkillId, int bCharges)
{
    D2SkillListStrc* pList = pUnit->pSkills;
    if (!pList)
        return nullptr;
    D2SkillStrc* pSkill = pList->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && (bCharges || !pSkill->nCharges))
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill;
        }
    }
    return pBest;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0);
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion));
}

// The number of the game's next skill use.
inline unsigned int GAME_NextSkillUse(D2GameStrc* pGame)
{
    if (!pGame)
        return 0xFFFFFFFF;
    unsigned int nUse = pGame->nSkillUseCounter + 1;
    if (nUse == 0x7FFFFFFF)
        nUse = 1;
    pGame->nSkillUseCounter = nUse;
    return nUse;
}

inline void UNITS_SetUsedSkill(D2UnitStrc* pUnit, D2SkillStrc* pSkill, unsigned int nUse)
{
    if (pUnit->pSkills)
        pUnit->pSkills->pUsedSkill = pSkill;
    pUnit->dwOwnerGUID = nUse;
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

void SUNITDMG_KillMonster(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill);   // 0x000000014034E540
bool sub_0000000140384130(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140384130
int sub_0000000140426A30(D2GameStrc* pGame, D2UnitStrc* pUnit, int nParam3, int nParam4);   // 0x0000000140426A30

struct NullOptional
{
};
inline void* operator new(size_t, void* pWhere, NullOptional) { return pWhere; }

template <class T> struct Optional
{
    alignas(T) char m_value[sizeof(T)];     // 0x00
    bool m_init;                            // 0x04

    Optional(NullOptional) : m_init(false) {}
    Optional(T&& value) : m_init(true) { new (m_value, NullOptional()) T(static_cast<T&&>(value)); }
    ~Optional()
    {
        if (m_init)
            reinterpret_cast<T*>(m_value)->~T();
    }
    explicit operator bool() const { return m_init; }
    T& operator*()
    {
        D2_ASSERT(m_init);
        return *reinterpret_cast<T*>(m_value);
    }
};

// The monster's place among the four ancients, if it is one of them.
inline Optional<int> ANCIENTS_GetIndex(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    int nIndex = (short)pUnit->dwClassId - 0x2E9;
    if (nIndex >= 0 && nIndex <= 3)
        return Optional<int>(static_cast<int&&>(nIndex));
    return Optional<int>(NullOptional());
}

inline int* Remove(int* pFirst, int* pLast, const int& nItem)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (!(*pFirst != nItem))
            break;
    }
    int* pOut = pFirst;
    for (; pFirst != pLast; ++pFirst)
    {
        if (*pFirst != nItem)
        {
            *pOut = *pFirst;
            ++pOut;
        }
    }
    return pOut;
}

inline int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int nFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlagEx |= nFlag;
    else
        pUnit->dwFlagEx &= ~nFlag;
}

// Takes a dead ancient off the list of the ones that take turns, and gives the turn to the last one left.
// 0x0000000140384520
void sub_0000000140384520(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    Optional<int> tIndex = ANCIENTS_GetIndex(pGame, pUnit);
    if (tIndex)
        pGame->tAncients.aDeathFrames[*tIndex] = pGame->frame;
    if (pGame->tAncients.tUnitIds.size() == 1)
    {
        for (const int& nSpawnedId : pGame->tAncients.tSpawnedIds)
        {
            D2UnitStrc* pSpawned = SUNIT_GetServerUnit(pGame, 1, nSpawnedId);
            if (pSpawned)
                SUNITDMG_KillMonster(pGame, pSpawned, nullptr, 1);
        }
        pGame->tAncients.tSpawnedIds.clear();
    }
    else
        sub_0000000140384130(pGame, pUnit);
    Array_000000014009C390& tUnitIds = pGame->tAncients.tUnitIds;
    const int nUnitId = pUnit->dwUnitId;
    tUnitIds.erase(Remove(tUnitIds.begin(), tUnitIds.end(), nUnitId), tUnitIds.end());
    if (pGame->tAncients.tUnitIds.size() == 1)
        pGame->tAncients.bTurnDone = true;
    if (pGame->tAncients.bTurnDone)
    {
        D2UnitStrc* pNext = SUNIT_GetServerUnit(pGame, 1, pGame->tAncients.tUnitIds.front());
        if (pNext)
            pNext->dwFlagEx &= 0xFFFDFFFF;
    }
    if (pGame->tAncients.tUnitIds.empty())
    {
        const short nSkillId = pUnit->pMonsterData->pMonstatsTxt->nSkill[6];
        D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pUnit, nSkillId, 0);
        if (AIUTIL_MonsterHasSkill(pUnit, nSkillId))
        {
            const int nLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
            sub_0000000140426A30(pGame, pUnit, nSkillId, nLevel);
        }
    }
}
