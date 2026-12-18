// 0x0000000140411E70  Source/D2Game/Player/PlrMsgCheats.cpp
// The "killhirable" cheat handler (D2R-only): puts the player into mode 0 aimed at itself (StartModeID with its own
// type and id). Handler signature as the cheat table's other entries use it: (game, player, arguments).
// StartModeID after Iblis-Codex's 1.14d declaration; D2R adds an eighth argument.
struct D2GameStrc;
struct D2UnitStrc;
struct D2SkillStrc;

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
void StartModeID(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2SkillStrc* pSkill, int nMode, int nUnitType, int nTargetGUID, int bAllowReEnter, int nUnk);   // 0x000000014042D020

// 0x0000000140411E70
int PLRMSGCHEATS_CheatKillhirable(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
#line 5138 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    const int nUnitId = UNITS_GetUnitId(pPlayer, __FILE__, __LINE__);
    StartModeID(pGame, pPlayer, nullptr, 0, UNITS_GetUnitType(pPlayer), nUnitId, 0, 0);
    return 1;
}
