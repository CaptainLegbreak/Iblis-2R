struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct Info_14046CAD0
{
    char unk0x00[0x20];
    int nMode;                              // 0x20
    int nValue;                             // 0x24
    unsigned char nLevel;                   // 0x28
};
struct MonsterData_14046CAD0
{
    char unk0x00[0x38];
    Info_14046CAD0* pInfo;                  // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x08];
    MonsterData_14046CAD0* pMonsterData;    // 0x10
    char unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct Linked_140067150
{
    char unk0x00[0xF0];
    unsigned char nMonFlagsF0[8];                // 0xF0
};
struct AiPetParams
{
    char unk0x00[0x3C];
    int n3C;                                // 0x3C
    int n40;                                // 0x40
};
struct PetAura
{
    D2UnitStrc* pTarget;                    // 0x00
    char unk0x08[0x24 - 0x08];
    unsigned char nKind;                    // 0x24
};

inline Info_14046CAD0* GetInfo_14046CAD0(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    MonsterData_14046CAD0* pData = pUnit->pMonsterData;
    if (!pData)
        return nullptr;
    return pData->pInfo;
}

// The callee's own verified body, so that the registers it leaves alone are known to the caller.
// 0x000000014046CAD0
static __declspec(noinline) void sub_000000014046CAD0(D2UnitStrc* pUnit, int nValue, unsigned char nLevel, int nMode)
{
    Info_14046CAD0* pInfo = GetInfo_14046CAD0(pUnit);
    pInfo->nMode = 0;
    pInfo->nValue = 0;
    pInfo->nLevel = 0;
    if (nMode == 1)
        nMode = 7;
    pInfo = GetInfo_14046CAD0(pUnit);
    if (nMode)
        pInfo->nMode = nMode;
    if (nValue)
        pInfo->nValue = nValue;
    if (nLevel)
        {
            int n = nLevel;
            pInfo->nLevel = (unsigned char)(n < 0x4E ? n : 0x4D);
        }
}

int sub_00000001403BAC50(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403BAC50
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
int sub_000000014023BF10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMask);   // 0x000000014023BF10
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
bool sub_000000014046CEB0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pValue, int nQuery);   // 0x000000014046CEB0
// iblis: differs the callee's own file names the same game and unit records Game and Unit_14046CAD0
int sub_00000001403D4E40(void* pGame, void* pUnit, int nX, int nY, unsigned char nDistance, int nZero, short nFlags);   // 0x00000001403D4E40
void sub_000000014046CB80(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014046CB80

__forceinline int UNITS_GetXPosition(const D2UnitStrc* pUnit)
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
__forceinline int UNITS_GetYPosition(const D2UnitStrc* pUnit)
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
inline int UNITS_GetClassId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}
__forceinline int AIUTIL_GetDistanceSquared(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    const int nY = UNITS_GetYPosition(pTarget);
    const int nX = UNITS_GetXPosition(pTarget);
    return sub_00000001403BAC50(pUnit, nX, nY);
}
inline int MONSTATS_CheckFlag(unsigned char nVersion, int nClassId, int nFlag)
{
    Linked_140067150* pMonStatsTxt = sub_0000000140067150(nVersion, nClassId);
    if (!pMonStatsTxt)
        return 0;
    return pMonStatsTxt->nMonFlagsF0[nFlag >> 3] & (1 << (nFlag & 7));
}
inline bool AIPET_WalkTo(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, unsigned char nDistance)
{
    sub_000000014046CAD0(pUnit, 0, 0, 0);
    if (sub_00000001403D4E40(pGame, pUnit, nX, nY, nDistance, 0, 4))
    {
        sub_000000014046CB80(pGame, pUnit);
        return true;
    }
    return false;
}

// Brings a pet into place for an order: up to its target, or away from it. 0: it moves, 1: it stands right, 2: it can't.
// 0x000000014046DAE0
int sub_000000014046DAE0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiPetParams* pParams, PetAura* pOrder)
{
    switch (pOrder->nKind)
    {
    case 4:
    case 12:
        if (pOrder->pTarget)
        {
            const int nDistance = AIUTIL_GetDistanceSquared(pUnit, pOrder->pTarget);
            if (nDistance > 16 || !UNITS_IsInMeleeRange(pUnit, pOrder->pTarget, 0, nullptr))
            {
                const bool bRun = MONSTATS_CheckFlag(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit), 15) && nDistance > 36;
                if (sub_000000014046CEB0(pGame, pUnit, pOrder->pTarget, bRun ? 1 : 0))
                    return 0;
                return 2;
            }
        }
        break;
    case 5:
    case 11:
    {
        const int nDistance = AIUTIL_GetDistanceSquared(pUnit, pOrder->pTarget);
        if (nDistance > pParams->n40 || sub_000000014023BF10(pUnit, pOrder->pTarget, 4))
        {
            const bool bRun = MONSTATS_CheckFlag(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit), 15) && nDistance > 36;
            if (sub_000000014046CEB0(pGame, pUnit, pOrder->pTarget, bRun ? 1 : 0))
                return 0;
            return 2;
        }
        if (nDistance < pParams->n3C)
        {
            const int nAway = pParams->n3C - nDistance;
            const int nY = UNITS_GetYPosition(pOrder->pTarget);
            const int nX = UNITS_GetXPosition(pOrder->pTarget);
            if (AIPET_WalkTo(pGame, pUnit, nX, nY, (unsigned char)nAway))
                return 0;
            return 2;
        }
        break;
    }
    }
    return 1;
}
