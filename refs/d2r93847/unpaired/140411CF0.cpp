// 0x0000000140411CF0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "hirelevel" cheat handler (D2R-only): gives the player's mercenary (pet type 7) its argument, read as a number,
// in experience (0x14044A730); without an amount or a mercenary it reports why and refuses. Handler signature as the
// cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int SStrPrintf(char* szDest, unsigned long long nMaxCount, const char* szFormat, ...);   // 0x000000014123E050
void sub_00000001404F21E0(D2GameStrc* pGame, const char* szMessage, int nArg);   // 0x00000001404F21E0
D2UnitStrc* sub_00000001404FF1A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int bAlive); // 0x00000001404FF1A0
void sub_000000014044A730(D2GameStrc* pGame, D2UnitStrc* pUnit, int nExperience);   // 0x000000014044A730

// 0x0000000140411CF0
int PLRMSGCHEATS_CheatHirelevel(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szMessage[256];
    const int nExperience = sub_00000001412DA3A4(szArgs);
    if (!nExperience)
    {
        SStrPrintf(szMessage, sizeof(szMessage), "HIREUP #XP");
        sub_00000001404F21E0(pGame, szMessage, 1);
        return 0;
    }

    D2UnitStrc* pMercenary = sub_00000001404FF1A0(pGame, pPlayer, 7, 0);
    if (!pMercenary)
    {
        SStrPrintf(szMessage, sizeof(szMessage), "No Mercenary to give experience to");
        sub_00000001404F21E0(pGame, szMessage, 1);
        return 0;
    }

    sub_000000014044A730(pGame, pMercenary, nExperience);
    return 1;
}
