struct D2UnitStrc;
struct D2GameStrc;

struct Count
{
    int nLevelId;                           // 0x00
    int nPlayers;                           // 0x04
};

typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

void sub_0000000140329C60(D2GameStrc* pGame, D2UnitStrc* pUnit, Count* pArg);   // 0x0000000140329C60
void sub_000000014032D800(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x000000014032D800
void sub_0000000140329BB0(D2GameStrc* pGame, void* pUnused, unsigned char nAct, int bEmpty);   // 0x0000000140329BB0
// iblis: differs the definition calls the game an owner of the entries it walks
void sub_000000014031E770(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nAct);   // 0x000000014031E770
void sub_00000001403CF610(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403CF610

inline int IsTownEmpty(D2GameStrc* pGame, Count* pArg)
{
    sub_000000014032D800(pGame, reinterpret_cast<PLAYERCALLBACK>(&sub_0000000140329C60), pArg);
    return pArg->nPlayers == 0;
}

// A player goes from one level to another: what a town does when it empties and when somebody comes in.
// 0x0000000140329CA0
void sub_0000000140329CA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOldLevel, int nNewLevel)
{
    Count tArg = { nOldLevel, 0 };
    // the second argument of 0x140329BB0 is never read and the link removed it, so its value here is not known
    switch (nOldLevel)
    {
    case 1:
        sub_0000000140329BB0(pGame, nullptr, 0, IsTownEmpty(pGame, &tArg));
        break;
    case 40:
        sub_0000000140329BB0(pGame, nullptr, 1, IsTownEmpty(pGame, &tArg));
        break;
    case 75:
        sub_0000000140329BB0(pGame, nullptr, 2, IsTownEmpty(pGame, &tArg));
        break;
    case 103:
        sub_0000000140329BB0(pGame, nullptr, 3, IsTownEmpty(pGame, &tArg));
        break;
    case 109:
        sub_0000000140329BB0(pGame, nullptr, 4, IsTownEmpty(pGame, &tArg));
        break;
    }
    switch (nNewLevel)
    {
    case 1:
        sub_000000014031E770(pGame, pUnit, 0);
        break;
    case 40:
        sub_000000014031E770(pGame, pUnit, 1);
        sub_00000001403CF610(pGame, pUnit);
        break;
    case 75:
        sub_000000014031E770(pGame, pUnit, 2);
        break;
    case 109:
        sub_000000014031E770(pGame, pUnit, 4);
        break;
    }
}
