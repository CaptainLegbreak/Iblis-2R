// StartModeID (D2R build 95032). Structure from Iblis-Codex's StartModeID (1.14d 0x00580A70, PlrModes.cpp),
// reworked from the D2R disassembly: the skill lookup, the target resolver and the skill-use bookkeeping are new.
#include "D2Assert.h"

struct D2SkillsTxt_1403398C0
{
    short nSkillId;                  // 0x00
    char unk0x02[0x22];
    unsigned char nFlags[0x10];      // 0x24, a bit set
    char nUseType;                   // 0x34
};
static inline int SkillHasFlag_1403398C0(const D2SkillsTxt_1403398C0* pTxt, int nFlag)
{
    return pTxt->nFlags[nFlag >> 3] & (1 << (nFlag & 7));
}
struct D2SkillStrc_1403398C0
{
    D2SkillsTxt_1403398C0* pSkillsTxt;   // 0x00
};
struct D2PlayerData_1403398C0
{
    char unk0x00[0x18];
    D2SkillStrc_1403398C0* pLastSkill;   // 0x18
};
struct D2Unit_1403398C0
{
    int dwUnitType;                  // 0x00
    char unk0x04[0x8];
    int dwAnimMode;                  // 0x0C
    char unk0x10[0x78];
    void* pStatList;                 // 0x88
    char unk0x90[0x70];
    D2PlayerData_1403398C0* pPlayerData;   // 0x100
    char unk0x108[0x24];
    int nSkillUseId;                 // 0x12C
    char unk0x130[0x8D];
    unsigned char nTableSet;         // 0x1BD
};
struct D2Game_1403398C0
{
    char unk0x00[0x106];
    unsigned char nTableSet;         // 0x106
    char unk0x107[0x65];
    int nSkillUseCounter;            // 0x16C
    int nFrame;                      // 0x170
};
struct D2PlayerModeChart_1403398C0
{
    void (*pfnStartID)(D2Game_1403398C0* pGame, D2Unit_1403398C0* pUnit, int nMode, D2Unit_1403398C0* pTarget);
    void* pfnStartXY;
    void* pfnUnused;
};
struct Unused_1403398C0 {};

D2SkillsTxt_1403398C0* sub_0000000140067390(unsigned char nTableSet, int nSkillId);   // 0x0000000140067390
void* sub_00000001400DD5D0(unsigned char nTableSet, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB00(void* pStatList, int nLayerStat, void* pRecord);   // 0x000000014020BB00
void sub_000000014020E5D0(D2Unit_1403398C0* pUnit, int nStatId, int nValue, int nLayer);   // 0x000000014020E5D0
int sub_000000014023C6E0(D2Unit_1403398C0* pUnit, D2Unit_1403398C0* pTarget, int nValue, int nFlag);   // 0x000000014023C6E0
int sub_000000014023C940(D2Unit_1403398C0* pUnit, D2Unit_1403398C0* pTarget);   // 0x000000014023C940
int sub_0000000140255BE0(D2Unit_1403398C0* pUnit, int nState);   // 0x0000000140255BE0
void sub_0000000140280340(int nA, int nB, int nC, int nFlags, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140280340
int sub_000000014028F730(D2Unit_1403398C0* pUnit);   // 0x000000014028F730
int sub_00000001402F3490(D2Game_1403398C0* pGame, D2Unit_1403398C0* pUnit, D2SkillStrc_1403398C0** ppSkill, int* pTargetGUID, int* pUnitType, int nUnused, int* pMode, int* pOut);   // 0x00000001402F3490
D2Unit_1403398C0* sub_000000014032BC80(D2Game_1403398C0* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
int sub_0000000140334450(D2Game_1403398C0* pGame, D2Unit_1403398C0* pUnit, int nMode, D2SkillStrc_1403398C0* pSkill, int bFlag);   // 0x0000000140334450
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern D2PlayerModeChart_1403398C0 g_0000000141572478[];   // 0x0000000141572478

// 0x00000001403398C0
int sub_00000001403398C0(D2Game_1403398C0* pGame, D2Unit_1403398C0* pUnit, D2SkillStrc_1403398C0* pSkill, int nMode, int nUnitType, int nTargetGUID, int nArg7, int nArg8)
{
    D2_ASSERT(pGame);

    bool bNoTarget = false;
    bool bAlt = false;
    D2SkillStrc_1403398C0* pUseSkill = pSkill;
    if (pSkill)
    {
        D2SkillsTxt_1403398C0* pTxt = sub_0000000140067390(pGame->nTableSet, pSkill->pSkillsTxt->nSkillId);
        if (pTxt)
        {
            bNoTarget = SkillHasFlag_1403398C0(pTxt, 4) != 0;
            if (SkillHasFlag_1403398C0(pTxt, 30) || SkillHasFlag_1403398C0(pTxt, 39))
                bAlt = true;
        }
        if (!pTxt || !SkillHasFlag_1403398C0(pTxt, 4))
        {
            nArg7 = nMode;
            int nResult = sub_00000001402F3490(pGame, pUnit, &pSkill, &nTargetGUID, &nUnitType, 0, &nArg7, &nArg8);
            if (nResult)
                return nResult;
            nMode = nArg7;
            pUseSkill = pSkill;
        }
    }

    D2Unit_1403398C0* pTarget = sub_000000014032BC80(pGame, nUnitType, nTargetGUID);
    if (!pTarget)
    {
        sub_0000000140280340(1, 2, 4, 4, g_0000000141568C30, 0, "StartModeID: Bad Target");
        return 1;
    }

    int nResult = sub_0000000140334450(pGame, pUnit, nMode, pUseSkill, 0);
    if (nResult)
        return nResult;

    if (pUseSkill && !bNoTarget && bAlt && pUseSkill->pSkillsTxt)
    {
        int nType = pUseSkill->pSkillsTxt->nUseType;
        if (nType == 3)
        {
            nType = (sub_000000014028F730(pUnit) != 0) + 1;
            if (pUnit && pUnit->dwUnitType == 0 && nType != 1 && sub_0000000140255BE0(pUnit, 0x27))
                nType = 1;
        }
        if (nType == 1)
        {
            int nValue = sub_000000014023C940(pUnit, pTarget);
            if (!sub_000000014023C6E0(pUnit, pTarget, nValue, 0))
                return 1;
        }
    }

    switch (pUnit->dwAnimMode)
    {
    case 4:
    case 9:
    case 19:
        sub_000000014020E5D0(pUnit, 0xB7, pGame->nFrame, 0);
        break;
    case 13:
        if (pUnit->pPlayerData && pUnit->pPlayerData->pLastSkill && pUnit->pPlayerData->pLastSkill->pSkillsTxt
            && SkillHasFlag_1403398C0(pUnit->pPlayerData->pLastSkill->pSkillsTxt, 4))
            sub_000000014020E5D0(pUnit, 0xB7, pGame->nFrame, 0);
        break;
    }

    if (pUseSkill)
    {
        if (!bNoTarget)
        {
            int nValue = 0;
            void* pRecord = sub_00000001400DD5D0(pUnit->nTableSet, 0x148);
            if (pRecord && pUnit->pStatList)
                nValue = sub_000000014020BB00(pUnit->pStatList, 0x1480000, pRecord);
            sub_000000014020E5D0(pUnit, 0x148, nValue + 1, 0);
        }
        int nUseId = pGame->nSkillUseCounter == 0x7FFFFFFE ? 1 : pGame->nSkillUseCounter + 1;
        pGame->nSkillUseCounter = nUseId;
        if (pUnit->pPlayerData)
            pUnit->pPlayerData->pLastSkill = pUseSkill;
        pUnit->nSkillUseId = nUseId;
    }

    g_0000000141572478[nMode].pfnStartID(pGame, pUnit, nMode, pTarget);
    return 0;
}
