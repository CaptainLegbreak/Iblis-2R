#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x65];
    int nSkillUseCounter;                   // 0x16C
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    char unk0x24[0x44];
    D2StatListStrc* pNextList;              // 0x68
    char unk0x70[0x60];
    D2StatListStrc* pLastList;              // 0xD0
    D2StatListStrc* pMyLastList;            // 0xD8
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2SkillIdStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillIdStrc* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x28];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int nFlags4C;                           // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2MissileDataStrc
{
    char unk0x00[0x38];
    int nValueKind;                         // 0x38
    int nValue;                             // 0x3C
    char unk0x40[0x4];
    int nExtra;                             // 0x44
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    union
    {
        D2MonsterDataStrc* pMonsterData;    // 0x010
        D2MissileDataStrc* pMissileData;    // 0x010
    };
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct D2MissileCallbackObject
{
    virtual ~D2MissileCallbackObject();
    virtual void Call(D2UnitStrc*& pMissile);
};

// What the caller has done with each missile: a small function object, or the tagged pointer to one.
struct D2MissileCallback
{
    union
    {
        unsigned char aInlineData[0x208];   // 0x000
        unsigned long long nTaggedObject;   // 0x000
    };

    __forceinline D2MissileCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<D2MissileCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<D2MissileCallbackObject*>(this);
    }

    __forceinline ~D2MissileCallback()
    {
        if (D2MissileCallbackObject* pObject = GetObject())
        {
            pObject->~D2MissileCallbackObject();
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Record_1401B7560
{
    char unk0x00[0x190];
    int aCalcs[4];                          // 0x190
    char unk0x1A0[0x40];
    int aParams[2];                         // 0x1E0
};
struct Meta_1403C9FF0;
struct Arg1_L { int v; };
struct Unit;
struct Table_140250C10;
struct Entry_140250C10
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Object_1402019A0;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
Entry_140250C10* sub_0000000140250C10(Table_140250C10* pTable, int nKey);   // 0x0000000140250C10
void SetStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
bool sub_0000000140284900(D2UnitStrc* pUnit);   // 0x0000000140284900
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
bool ResolveProjectileAim(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMissileId, int nSkillLevel, int* pX, int* pY);   // 0x00000001402DC430
void sub_00000001402DCDD0(D2UnitStrc* pUnit, Arg1_L tAmount);   // 0x00000001402DCDD0
void sub_00000001402DD3E0(D2UnitStrc* pUnit, int nValue);   // 0x00000001402DD3E0
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2UnitStrc* sub_00000001403AF750(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nSkillUse, int nX, int nY, int nTargetX, int nTargetY, int bCheckQuantity);   // 0x00000001403AF750
D2UnitStrc* sub_00000001403AFAF0(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nSkillUse, int nX, int nY, int nTargetX, int nTargetY, int bCheckQuantity);   // 0x00000001403AFAF0
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
bool sub_00000001403C9FF0(const Meta_1403C9FF0* pMeta);   // 0x00000001403C9FF0

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

// Where the missiles go; the point aimed at has its x written twice when the target gives it.
inline bool SKILLS_GetAim(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId, int nSkillLevel, int& nX, int& nY)
{
    if (sub_0000000140284900(pUnit))
    {
        D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
        if (pTarget && ResolveProjectileAim(pUnit, pTarget, nMissileId, nSkillLevel, &nX, &nX))
            return true;
    }
    return sub_00000001403B4750(pGame, pUnit, &nX, &nY) != 0;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline int D2GAME_GetNextSkillUse(D2GameStrc* pGame)
{
    const int nSkillUse = pGame->nSkillUseCounter == 0x7FFFFFFE ? 1 : pGame->nSkillUseCounter + 1;
    pGame->nSkillUseCounter = nSkillUse;
    return nSkillUse;
}

inline void MISSILE_SetValue(D2UnitStrc* pMissile, int nValue)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        pMissile->pMissileData->nValue = nValue;
}

inline void MISSILE_SetValueKind(D2UnitStrc* pMissile, int nKind)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        pMissile->pMissileData->nValueKind = nKind;
}

inline void MISSILE_SetExtra(D2UnitStrc* pMissile, int nExtra)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        pMissile->pMissileData->nExtra = nExtra;
}

// The entry of a stat in the unit's own list, the full list of a unit with one.
inline Entry_140250C10* STATLIST_FindStat(D2UnitStrc* pUnit, int nStat)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (!sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat))
        return nullptr;
    return sub_0000000140250C10(reinterpret_cast<Table_140250C10*>(reinterpret_cast<char*>(pStatList) + (pStatList->dwFlags < 0 ? 0xE8 : 0x30)), nStat << 16);
}

// Sends out a volley: one missile at the point aimed at and the others beside it, in turn to either side.
// 0x00000001404587F0
bool sub_00000001404587F0(D2GameStrc* pGame, D2UnitStrc* pUnit, Record_1401B7560* pSkillsTxt, int nSkillId, int nSkillLevel, int nCount, int nPercent, int nMissileId, bool bFree, int nUnused9, bool bUseQuantity, D2MissileCallback tCallback)
{
    int nTargetX = 0;
    int nTargetY = 0;
    if (!SKILLS_GetAim(pGame, pUnit, nMissileId, nSkillLevel, nTargetX, nTargetY))
        return false;
    int nDeltaX = nTargetX - UNITS_GetXPosition(pUnit);
    int nDeltaY = nTargetY - UNITS_GetYPosition(pUnit);
    if (nDeltaX * nDeltaX + nDeltaY * nDeltaY < 4)
    {
        nDeltaX *= 4;
        nDeltaY *= 4;
    }
    if (nDeltaX * nDeltaX + nDeltaY * nDeltaY < 16)
    {
        nDeltaX *= 2;
        nDeltaY *= 2;
    }
    int nStepX = nDeltaY;
    int nStepY = -nDeltaX;
    while (nStepY * nStepY + nStepX * nStepX > 3)
    {
        nStepX /= 2;
        nStepY /= 2;
    }
    int nSide = -1;
    const int nDamage = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->aCalcs[0], nSkillId, nSkillLevel);
    const int nFirstFull = pSkillsTxt->aParams[0];
    const int nOwnUse = pSkillsTxt->aParams[1];
    for (int i = 0; i < nCount; ++i)
    {
        int nOffsetX = 0;
        int nOffsetY = 0;
        int bCheckQuantity = 0;
        if (bUseQuantity && i == 0)
        {
            bCheckQuantity = 1;
        }
        else if (i)
        {
            const int nDistance = (i + 1) / 2 * nSide;
            nOffsetX = nDistance * nStepX;
            nOffsetY = nDistance * nStepY;
            nSide = -nSide;
        }
        const int nSkillUse = nOwnUse ? D2GAME_GetNextSkillUse(pGame) : pUnit->dwOwnerGUID;
        D2UnitStrc* pMissile;
        if (bFree)
            pMissile = sub_00000001403AFAF0(pGame, nMissileId, pUnit, nSkillId, nSkillLevel, nSkillUse, nOffsetX, nOffsetY, nTargetX, nTargetY, bCheckQuantity);
        else
            pMissile = sub_00000001403AF750(pGame, nMissileId, pUnit, nSkillId, nSkillLevel, nSkillUse, nOffsetX, nOffsetY, nTargetX, nTargetY, bCheckQuantity);
        if (!pMissile)
            continue;
        if (nDamage)
        {
            MISSILE_SetValue(pMissile, nDamage);
            MISSILE_SetValueKind(pMissile, 4);
            sub_00000001402DCDD0(pMissile, Arg1_L{ nDamage });
        }
        MISSILE_SetValue(pMissile, i);
        MISSILE_SetValueKind(pMissile, 10);
        sub_00000001402DD3E0(pMissile, i);
        if (!nFirstFull || i)
        {
            if (nPercent != 100)
            {
                int nValue = nPercent;
                Entry_140250C10* pEntry = STATLIST_FindStat(pMissile, 360);
                if (pEntry)
                    nValue = nPercent * pEntry->nValue / 100;
                SetStat(reinterpret_cast<Unit*>(pMissile), 360, nValue, 0);
            }
            if (i)
                MISSILE_SetExtra(pMissile, 1);
        }
        if (sub_00000001403C9FF0(reinterpret_cast<const Meta_1403C9FF0*>(&tCallback)))
            tCallback.GetObject()->Call(pMissile);
    }
    return true;
}
