// 0x0000000140409690  Source/D2Game/Player/PlrCheats.h
// The "skill" cheat handler (D2R-only): sets the level of the skill named by its first argument (0x140418AA0 looks
// the name up in the game's data set) to its second (0 counts as 1) through 0x14033EFB0 and tells the client
// (0x14047F330). Without both arguments it prints the usage, for an unknown name an error (both through a call
// D2RLoader redirected).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

extern "C" unsigned long long __cdecl strlen(const char* szString);
#pragma intrinsic(strlen)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" char* __cdecl strtok(char* szString, const char* szDelimiters);

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int sub_0000000140418AA0(unsigned char nDataSet, const char* szSkillName);   // 0x0000000140418AA0
void sub_000000014033EFB0(D2UnitStrc* pUnit, int nSkillId, int nArg1, int nArg2, const char* szFile, int nLine);   // 0x000000014033EFB0
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047F330(D2ClientStrc* pClient, D2UnitStrc* pPlayer, unsigned short nSkillId, unsigned char nLevel, int nArg2);   // 0x000000014047F330
// iblis: differs the fourth argument is a byte (this caller zero-extends the level into r9d); 0x140409990 passes 0
void sub_00000001404097EA_Unknown(D2GameStrc* pGame, const char* szMessage, int nLength, int bAppendArgs);

template <unsigned long long N>
inline unsigned long long SStrCopy(char (&szDest)[N], const char* szSource)
{
#line 101 "Storm\\Storm\\include\\SStr.inl"
    D2_ASSERT(szSource);
    const unsigned long long nLength = strlen(szSource);
    const unsigned long long nCount = nLength < N - 1 ? nLength : N - 1;
    memcpy(szDest, szSource, nCount);
    szDest[nCount] = 0;
    return nCount;
}

// 0x0000000140409690
int sub_0000000140409690(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szBuffer[80];
    SStrCopy(szBuffer, szArgs);
    const char* szSkillName = strtok(szBuffer, ",");
    if (szSkillName)
    {
        const char* szLevel = strtok(nullptr, ",");
        if (szLevel)
        {
            int nLevel = sub_00000001412DA3A4(szLevel);
            if (nLevel == 0)
            {
                nLevel = 1;
            }

            const int nSkillId = sub_0000000140418AA0(pGame->nDataSet, szSkillName);
            if (nSkillId != -1)
            {
#line 246 "D2Game\\src\\Player\\PlrCheats.h"
                sub_000000014033EFB0(pPlayer, nSkillId, nLevel, 0, __FILE__, __LINE__);
                sub_000000014047F330(SUNIT_GetClientFromPlayer(pPlayer), pPlayer, static_cast<unsigned short>(nSkillId), static_cast<unsigned char>(nLevel), 0);
                return 1;
            }

            sub_00000001404097EA_Unknown(pGame, "Error: Unknown Skill Name: ", 0x1B, 1);
            return 0;
        }
    }

    sub_00000001404097EA_Unknown(pGame, "Usage: Skill=\"Skill Name\",Level", 0x1F, 0);
    return 0;
}
