// 0x0000000140417760  Source/D2Game/Player/PlrMsgCheats.cpp
// iblis: std:c++17
// D2R-only (cheats): runs a cheat command line: the first word (up to a space or '=') names the cheat. With the
// multi-unique switch on (0x142AA6050) every command goes to spawnmode; otherwise the word is looked up (case-
// insensitive) in the 162-entry cheat table (0x14238B120) and its handler gets the rest of the line, refused when
// it needs arguments and has none, or when it is a hidden cheat and bAllowHidden is off.
struct D2GameStrc;
struct D2UnitStrc;

typedef int (*CheatHandler)(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);

struct D2CheatTableEntry
{
    char szName[0x20];                               // +0x00
    CheatHandler pfHandler;                          // +0x20
    int bPublic;                                     // +0x28
    int bNeedsArguments;                             // +0x2C
};

extern D2CheatTableEntry g_000000014238B120[0xA2];   // 0x000000014238B120
extern int gbMultiUnique;   // 0x0000000142AA6050

extern "C" unsigned long long __cdecl strlen(const char* szString);
#pragma intrinsic(strlen)
extern "C" char* __cdecl strtok(char* szString, const char* szDelimiters);
void sub_0000000141227A80(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount);   // 0x0000000141227A80
int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0
int PLRMSGCHEATS_CheatSpawnmode(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);   // 0x000000014040F670

// 0x0000000140417760
int sub_0000000140417760(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szCommand, int bAllowHidden)
{
    char szBuffer[0x102];
    const unsigned long long nLength = strlen(szCommand);
    const unsigned long long nCount = nLength >= 0x100 ? 0x101 : nLength + 1;
    sub_0000000141227A80(szBuffer, sizeof(szBuffer), szCommand, nCount);
    szBuffer[nCount] = '\0';

    const char* szName = strtok(szBuffer, " =");
    if (!szName)
    {
        return 0;
    }

    if (gbMultiUnique)
    {
        PLRMSGCHEATS_CheatSpawnmode(pGame, pPlayer, szName);
        return 1;
    }

    for (int nCheat = 0; nCheat < 0xA2; ++nCheat)
    {
        if (!sub_00000001412277D0(szName, g_000000014238B120[nCheat].szName))
        {
            const char* szArgs = strtok(nullptr, "");
            if (g_000000014238B120[nCheat].bNeedsArguments && (!szArgs || !strlen(szArgs)))
            {
                return 0;
            }

            if (!bAllowHidden && g_000000014238B120[nCheat].bPublic == bAllowHidden)
            {
                return 0;
            }

            return g_000000014238B120[nCheat].pfHandler(pGame, pPlayer, szArgs);
        }
    }

    return 0;
}
