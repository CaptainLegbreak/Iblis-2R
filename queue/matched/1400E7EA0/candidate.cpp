// After Iblis-Codex's ROSTER_FillRosterUnit (1.14d); D2R stores more fields and takes pending values for the unit
// from a small table.

#include <cstring>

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

extern D2RosterPendingStrc gaRosterPending[8];   // 0x0000000141ED4910

// 0x140BC5EC0 where the link inlined it: copies a string, cut to the buffer.
__forceinline void CopyString(char* pDst, unsigned long long nSize, const char* pSrc)
{
    unsigned long long nLength = strlen(pSrc);
    if (nSize)
    {
        --nSize;
        unsigned long long nCopy = nLength < nSize ? nLength : nSize;
        memcpy(pDst, pSrc, nCopy);
        pDst[nCopy] = 0;
    }
}
int sub_00000001400E7D40(char* szDest, const char* szFormat, ...);   // 0x00000001400E7D40
void sub_00000001400E7DE0(D2RosterUnitStrc* pEntry);   // 0x00000001400E7DE0
// iblis: differs the roster entry, whose string fields that function knows under a type of its own

// 0x00000001400E7EA0
void ROSTER_FillRosterUnit(D2RosterUnitStrc* pRec, D2UnitStrc* pUnit, int nUnitId, int nClassId, const char* szName, unsigned short wLevel, unsigned short wPartyId, int nUnused, int nPartyFlags, unsigned short wGuildFlags, const char* szGuildTag, const char* szGuildName, unsigned long long nArg13)
{
    CopyString(pRec->szName, sizeof(pRec->szName) - 3, szName);
    pRec->wLevel = wLevel;
    pRec->wPartyId = wPartyId;
    pRec->nPartyFlags = nPartyFlags;
    pRec->pUnit = pUnit;
    pRec->nUnitId = nUnitId;
    pRec->nClassId = nClassId;
    pRec->nUnkFF = 0;
    pRec->nUnk131 = 0;
    sub_00000001400E7DE0(pRec);
    pRec->wGuildFlags = wGuildFlags;
    CopyString(pRec->szGuildTag, sizeof(pRec->szGuildTag), szGuildTag);
    CopyString(pRec->szGuildName, sizeof(pRec->szGuildName), szGuildName);
    if (szGuildTag[0])
    {
        sub_00000001400E7D40(pRec->szNameEx, "%s {%s}", szName, szGuildTag);
    }
    else
    {
        CopyString(pRec->szNameEx, sizeof(pRec->szNameEx), szName);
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
