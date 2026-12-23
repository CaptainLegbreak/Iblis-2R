#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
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
    char unk0x40[0xE4];
    unsigned int dwFlags;                   // 0x124
};
struct D2GameStrc
{
    char unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};
struct AiData
{
    char unk0x00[0x44];
    int bStarted;                           // 0x44
    int nNextFrame;                         // 0x48
};
struct AiParams
{
    AiData* pAiData;                        // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nDistance;                          // 0x20
    int bInCombat;                          // 0x24
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int y;                                  // 0x1C
    unsigned char nDirection;               // 0x20
    unsigned char nEvent;                   // 0x21
    unsigned short unk22;                   // 0x22
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short unk2A;                   // 0x2A
};

void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nArg);   // 0x00000001403E4A40
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0

inline void UNITS_SetFlags(D2UnitStrc* pUnit, unsigned int dwFlags)
{
    D2_ASSERT(pUnit);
    pUnit->dwFlags |= dwFlags;
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = pUnit->pDynamicPath->wPosX;
            pCoord->nY = pUnit->pDynamicPath->wPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

inline void AI_ChangeMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget, ModeChange& tChange)
{
    sub_00000001403E5120(pUnit, nMode, &tChange);
    tChange.target = pTarget;
    sub_00000001403E4A40(pGame, &tChange, 1);
}

// Think step of a monster that rises when a target comes near and then turns or strikes by where the target stands.
// 0x0000000140488360
void sub_0000000140488360(D2GameStrc* pGame, D2UnitStrc* pUnit, AiParams* pParams)
{
    D2UnitStrc* pTarget = pParams->pTarget;
    const int nDistance = pParams->nDistance;
    const int bInCombat = pParams->bInCombat;
    AiData* pAiData = pParams->pAiData;
    ModeChange tChange;
    UNITS_SetFlags(pUnit, 0x20000);
    D2CoordStrc tUnit;
    UNITS_GetCoords(pUnit, &tUnit);
    const unsigned int nUnitX = tUnit.nX;
    const unsigned int nUnitY = tUnit.nY;
    if (pTarget && nDistance < 5)
    {
        if (!pAiData->bStarted)
        {
            pAiData->bStarted = 1;
            pAiData->nNextFrame = pGame->dwGameFrame;
            AI_ChangeMode(pGame, pUnit, 9, pTarget, tChange);
            return;
        }
        if (bInCombat && pGame->dwGameFrame > pAiData->nNextFrame)
        {
            D2CoordStrc tTarget;
            UNITS_GetCoords(pTarget, &tTarget);
            const unsigned int nTargetX = tTarget.nX;
            const unsigned int nTargetY = tTarget.nY;
            int nMode;
            if (nUnitX >= nTargetX && nUnitY <= nTargetY)
                nMode = 4;
            else if (nUnitX <= nTargetX && nUnitY >= nTargetY)
                nMode = 5;
            else
            {
                AI_ChangeMode(pGame, pUnit, 8, pTarget, tChange);
                pAiData->nNextFrame = pGame->dwGameFrame + 5;
                return;
            }
            AI_ChangeMode(pGame, pUnit, nMode, pTarget, tChange);
            pAiData->nNextFrame = pGame->dwGameFrame + 35;
            return;
        }
    }
    else if (!pAiData->bStarted)
    {
        sub_000000014042C5B0(pGame, pUnit, 15);
        return;
    }
    AI_ChangeMode(pGame, pUnit, 8, pTarget, tChange);
}
