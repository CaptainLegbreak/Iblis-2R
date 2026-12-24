#include "D2Assert.h"

struct D2GameStrc;
struct D2SkillsTxt;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
};

struct PointU_140244D00
{
    unsigned x, y;
};
struct PointI_140244D00
{
    int x, y;
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    D2CoordStrc tCoord;                     // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct ArcAttack
{
    D2CoordStrc tOrigin;                    // 0x00
    char unk0x08[0x8];
    D2SkillsTxt* pSkillsTxt;                // 0x10
    int nSkillId;                           // 0x18
    int nSkillLevel;                        // 0x1C
    int nMinDirection;                      // 0x20
    int nMaxDirection;                      // 0x24
    int nDamagePct;                         // 0x28
    unsigned char nField2C;                 // 0x2C
};

struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pOwner;                      // 0x08
    char unk0x10[0x8];
    ArcAttack* pArgs;                       // 0x18
};

void sub_0000000140244D00(PointU_140244D00 from, PointU_140244D00 to, PointI_140244D00* step, unsigned* direction);   // 0x0000000140244D00
struct GamePrefix;
int GenericAttack(GamePrefix* pGame, D2UnitStrc* pOwner, D2UnitStrc* pTarget, D2SkillsTxt const* pSkillsTxt, int nSkillId, int nSkillLevel, int nDamagePct, unsigned char nArg8, bool bArg9);   // 0x00000001404231C0
struct GamePrefix;
bool Drain(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFlags, bool bKnockback);   // 0x000000014034FC30

inline void UNITS_GetCoords(D2UnitStrc* pOwner, int* pX, int* pY)
{
    D2_ASSERT(pOwner);
    switch (pOwner->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        const D2CoordStrc tCoord = pOwner->pStaticPath->tCoord;
        *pX = tCoord.nX;
        *pY = tCoord.nY;
        break;
    default:
        if (pOwner->pDynamicPath)
        {
            *pX = pOwner->pDynamicPath->wPosX;
            *pY = pOwner->pDynamicPath->wPosY;
        }
        else
        {
            *pX = 0;
            *pY = 0;
        }
        break;
    }
}

inline bool IsInArc(int nDir, int nMin, int nMax)
{
    if (nMin == nMax)
        return true;
    if (nMin < nMax)
        return nDir >= nMin && nDir <= nMax;
    return nDir >= nMin || nDir <= nMax;
}

// Attacks a target that lies in the arc between two directions; the arc may pass over direction 0.
// 0x000000014040C380
int sub_000000014040C380(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pTarget)
{
    ArcAttack* pArgs = pAuraCallback->pArgs;
    int nX;
    int nY;
    UNITS_GetCoords(pTarget, &nX, &nY);
    PointI_140244D00 tStep;
    unsigned nDirection;
    PointU_140244D00 tFrom;
    PointU_140244D00 tTo;
    tFrom.x = (pArgs->tOrigin.nX << 16) + 0x8000;
    tFrom.y = (pArgs->tOrigin.nY << 16) + 0x8000;
    tTo.x = (nX << 16) + 0x8000;
    tTo.y = (nY << 16) + 0x8000;
    sub_0000000140244D00(tFrom, tTo, &tStep, &nDirection);
    if (!IsInArc(nDirection, pArgs->nMinDirection, pArgs->nMaxDirection))
        return 0;
    GenericAttack(reinterpret_cast<GamePrefix*>(pAuraCallback->pGame), pAuraCallback->pOwner, pTarget, reinterpret_cast<D2SkillsTxt const*>(pArgs->pSkillsTxt), pArgs->nSkillId, pArgs->nSkillLevel, pArgs->nDamagePct, pArgs->nField2C, false);
    Drain((D2GameStrc*)(reinterpret_cast<GamePrefix*>(pAuraCallback->pGame)), pAuraCallback->pOwner, pTarget, pArgs->nDamagePct, true);
    return 1;
}
