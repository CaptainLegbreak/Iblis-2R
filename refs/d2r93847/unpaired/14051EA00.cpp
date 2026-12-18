// 0x000000014051EA00  Source/D2Game/Skills/SkillWar.cpp
// UNITS_GetCoords signature follows D2MOO (MIT); the Warlock context is build-specific.

struct D2GameStrc;
struct D2UnitStrc;

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct WarlockArcHitStrc
{
    D2CoordStrc tOrigin;
    void* pUnknown08;
    void* pArg10;
    int nArg18;
    int nArg1C;
    int nArc20;
    int nArc24;
    int nArg28;
    unsigned char nArg2C;
};

struct WarlockArcCallbackStrc
{
    D2GameStrc* pGame;
    D2UnitStrc* pUnit;
    void* pUnknown10;
    WarlockArcHitStrc* pArcHit;
};

void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords); // 0x000000014034A040
int PATH_GetDirectionBetweenPoints(int nX, int nY, int nTargetX, int nTargetY); // 0x0000000140380B50
bool sub_00000001403C4CE0(int nAngle, int nArc20, int nArc24); // 0x00000001403C4CE0
void sub_0000000140567070(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pArg10, int nArg18, int nArg1C, int nArg28, unsigned char nArg2C, bool bArg40); // 0x0000000140567070
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20); // 0x000000014044B2B0

// 0x000000014051EA00
int sub_000000014051EA00_HitTargetInArc(WarlockArcCallbackStrc* pContext, D2UnitStrc* pTarget)
{
    const auto* pArc = pContext->pArcHit;
    D2CoordStrc tTarget{};
    UNITS_GetCoords(pTarget, &tTarget);
    const int nAngle = PATH_GetDirectionBetweenPoints(pArc->tOrigin.nX, pArc->tOrigin.nY, tTarget.nX, tTarget.nY);
    if (!sub_00000001403C4CE0(nAngle, pArc->nArc20, pArc->nArc24))
        return 0;

    sub_0000000140567070(pContext->pGame, pContext->pUnit, pTarget, pArc->pArg10,
        pArc->nArg18, pArc->nArg1C, pArc->nArg28, pArc->nArg2C, false);
    sub_000000014044B2B0(pContext->pGame, pContext->pUnit, pTarget, pArc->nArg28, true);
    return 1;
}