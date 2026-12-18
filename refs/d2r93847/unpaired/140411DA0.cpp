// 0x0000000140411DA0  Source/D2Game/Player/PlrMsgCheats.cpp
// The cheat table's "killme" entry (D2R-only), whose body is the HIRELEVEL command: raises the player's mercenary
// (pet type 7) to the level its argument, read as a number, names (0x14044A7F0); without a level, above 98 or
// without a mercenary it reports why and refuses. Handler signature as the cheat table's other entries use it:
// (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int SStrPrintf(char* szDest, unsigned long long nMaxCount, const char* szFormat, ...);   // 0x000000014123E050
void sub_00000001404F21E0(D2GameStrc* pGame, const char* szMessage, int nArg);   // 0x00000001404F21E0
D2UnitStrc* sub_00000001404FF1A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int bAlive); // 0x00000001404FF1A0
void sub_000000014044A7F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nLevel);   // 0x000000014044A7F0

// 0x0000000140411DA0
int PLRMSGCHEATS_CheatKillme(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szMessage[256];
    const int nLevel = sub_00000001412DA3A4(szArgs);
    if (!nLevel)
    {
        SStrPrintf(szMessage, sizeof(szMessage), "HIRELEVEL #Level");
        sub_00000001404F21E0(pGame, szMessage, 1);
        return 0;
    }

    if (nLevel > 98)
    {
        SStrPrintf(szMessage, sizeof(szMessage), "HIRELEVEL only seems to work up to level 98");
        sub_00000001404F21E0(pGame, szMessage, 1);
        return 0;
    }

    D2UnitStrc* pMercenary = sub_00000001404FF1A0(pGame, pPlayer, 7, 0);
    if (!pMercenary)
    {
        SStrPrintf(szMessage, sizeof(szMessage), "No Mercenary to give levels to");
        sub_00000001404F21E0(pGame, szMessage, 1);
        return 0;
    }

    sub_000000014044A7F0(pGame, pMercenary, nLevel);
    return 1;
}
