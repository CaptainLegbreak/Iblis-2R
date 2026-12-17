// 0x000000014013A220  Source/D2Client/UI/Roster.cpp
// After Iblis-Codex's ROSTER_FillRosterUnit (1.14d); D2R stores more fields and takes pending values for the unit
// from a small table.

#include "D2Assert.h"

struct D2UnitStrc;

struct D2RosterUnitStrc
{
    char szName[0x40];                               // +0x00
    D2UnitStrc* pUnit;                               // +0x40
    int nUnitId;                                     // +0x48
    char _unk0x4C[0x8];
    int nClassId;                                    // +0x54
    unsigned short wLevel;                           // +0x58
    unsigned short wPartyId;                         // +0x5A
    char _unk0x5C[0xC];
    int nPartyFlags;                                 // +0x68
    char _unk0x6C[0x14];
    int nPending1;                                   // +0x80
    int nPending2;                                   // +0x84
    unsigned short wGuildFlags;                      // +0x88
    char szGuildTag[4];                              // +0x8A
    char szGuildName[0x1C];                          // +0x8E
    char szNameEx[0x55];                             // +0xAA
    unsigned char nUnkFF;                            // +0xFF
    char _unk0x100[0x31];
    unsigned char nUnk131;                           // +0x131
    char _unk0x132[0xE];
    unsigned long long nUnk140;                      // +0x140
};

struct D2RosterPendingStrc
{
    int nUnitId;                                     // +0x00
    int nPending1;                                   // +0x04
    int nPending2;                                   // +0x08
};

extern D2RosterPendingStrc gaRosterPending[8];   // 0x0000000142A4DBB0

void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
int sub_0000000140083940(char* szDest, const char* szFormat, ...);   // 0x0000000140083940
void sub_000000014013A283_Unknown(D2RosterUnitStrc* pRec);

// 0x000000014013A220
void ROSTER_FillRosterUnit(D2RosterUnitStrc* pRec, D2UnitStrc* pUnit, int nUnitId, int nClassId, const char* szName, unsigned short wLevel, unsigned short wPartyId, int nUnused, int nPartyFlags, unsigned short wGuildFlags, const char* szGuildTag, const char* szGuildName, unsigned long long nArg13)
{
    sub_0000000141227840(pRec->szName, sizeof(pRec->szName) - 3, szName);
    pRec->wLevel = wLevel;
    pRec->wPartyId = wPartyId;
    pRec->nPartyFlags = nPartyFlags;
    pRec->pUnit = pUnit;
    pRec->nUnitId = nUnitId;
    pRec->nClassId = nClassId;
    pRec->nUnkFF = 0;
    pRec->nUnk131 = 0;
    sub_000000014013A283_Unknown(pRec);
    pRec->wGuildFlags = wGuildFlags;
    sub_0000000141227840(pRec->szGuildTag, sizeof(pRec->szGuildTag), szGuildTag);
    sub_0000000141227840(pRec->szGuildName, sizeof(pRec->szGuildName), szGuildName);
    if (szGuildTag[0])
    {
        sub_0000000140083940(pRec->szNameEx, "%s {%s}", szName, szGuildTag);
    }
    else
    {
        sub_0000000141227840(pRec->szNameEx, sizeof(pRec->szNameEx), szName);
    }

    pRec->nUnk140 = nArg13;
    for (int i = 0; i < 8; ++i)
    {
        if (gaRosterPending[i].nUnitId == nUnitId)
        {
            pRec->nPending1 = gaRosterPending[i].nPending1;
            pRec->nPending2 = gaRosterPending[i].nPending2;
            gaRosterPending[i].nUnitId = 0;
            gaRosterPending[i].nPending1 = 0;
            gaRosterPending[i].nPending2 = 0;
            return;
        }
    }
}
