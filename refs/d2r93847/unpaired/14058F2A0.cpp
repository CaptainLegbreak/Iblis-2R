// 0x000000014058F2A0  Source/D2Game/Objects/ObjMode.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction02_Shrine (1.14d 0x00583C70) with D2GAME_SHRINES_Refill inlined.
// D2R asserts the shrine has no operator yet (line 2412) and that it ended in the operating mode (line 2440), builds
// the hover text from the shrine's string id through a bounded integer format, and calls the shrine table's
// functions with the data set.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2AnimDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    char _unk0x18[0x8];
    int nObjectIdx;                                  // +0x20
};

struct D2ObjectsTxt
{
    char _unk0x00[0x9C];
    unsigned int dwFrameCnt1;                        // +0x9C
    char _unk0xA0[0x29];
    unsigned char nCycleAnim1;                       // +0xC9
    char _unk0xCA[0x36];
    unsigned char nMode2;                            // +0x100
};

struct D2ShrinesTxt
{
    unsigned char bCode;                             // +0x00
    char _unk0x01[0xF];
    unsigned char nResetTimeInMins;                  // +0x10
    char _unk0x11[0x3];
    unsigned short wStringId;                        // +0x14
};

typedef void (*ObjShrineFunction)(unsigned char nDataSet, D2ObjOperateFnStrc* pOp, const D2ShrinesTxt* pShrinesTxtRecord);

struct D2ShrineTableStrc
{
    ObjShrineFunction pfShrineCallback;              // +0x00
    int nStatId;                                     // +0x08
    int nStateId;                                    // +0x0C
};

extern const D2ShrineTableStrc sgcptShrineChart[];   // 0x0000000141D3F1D0

typedef unsigned long long size_t;

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_000000014034ACF0(D2UnitStrc* pUnit);   // 0x000000014034ACF0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void UNITS_SetObjectOperatorGUID(D2UnitStrc* pUnit, int nOperatorGUID);   // 0x000000014034E970
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2AnimDataStrc* sub_0000000140349830(D2UnitStrc* pUnit);   // 0x0000000140349830
void sub_00000001403CBB00(D2AnimDataStrc* pAnimData);   // 0x00000001403CBB00
const D2ShrinesTxt* sub_000000014034B520(D2UnitStrc* pObject);   // 0x000000014034B520
size_t sub_00000001412329E0(char* szBuffer, size_t nSize, unsigned int nValue);   // 0x00000001412329E0
D2AnimDataStrc* sub_00000001403CBA10(const char* szName, int nContext);   // 0x00000001403CBA10
void sub_000000014034DDE0(D2UnitStrc* pUnit, D2AnimDataStrc* pAnimData);   // 0x000000014034DDE0
void sub_000000014034DD70(D2UnitStrc* pUnit, int nValue);   // 0x000000014034DD70
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001402F4D20(D2UnitStrc* pUnit);   // 0x00000001402F4D20
int sub_00000001402F4E20(D2UnitStrc* pUnit);   // 0x00000001402F4E20
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0

static __forceinline void D2GAME_SHRINES_Refill(D2ObjOperateFnStrc* pOp)
{
    const int nLifeDiff = sub_00000001402F4D20(pOp->hPlayer) - STATLIST_UnitGetStatValue(pOp->hPlayer, 6, 0);
    if (nLifeDiff)
    {
        sub_00000001402F34F0(pOp->hPlayer, 6, nLifeDiff, 0);
    }

    const int nManaDiff = sub_00000001402F4E20(pOp->hPlayer) - STATLIST_UnitGetStatValue(pOp->hPlayer, 8, 0);
    if (nManaDiff)
    {
        sub_00000001402F34F0(pOp->hPlayer, 8, nManaDiff, 0);
    }
}

// 0x000000014058F2A0
int OBJECTS_OperateFunction02_Shrine(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

#line 2412 "D2Game\\src\\Objects\\ObjMode.cpp"
    D2_ASSERT(sub_000000014034ACF0(pOp->hObject) == -1);
#line 2413 "D2Game\\src\\Objects\\ObjMode.cpp"
    UNITS_SetObjectOperatorGUID(pOp->hObject, UNITS_GetUnitId(pOp->hPlayer, __FILE__, __LINE__));
    UNITS_ChangeAnimMode(pOp->hObject, 1);

    const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
    if (!pObjectsTxtRecord->nCycleAnim1 && pObjectsTxtRecord->nMode2)
    {
        EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + 1 + (pObjectsTxtRecord->dwFrameCnt1 >> 8), 0, 0, 0);
    }

    D2AnimDataStrc* pOldHoverText = sub_0000000140349830(pOp->hObject);
    if (pOldHoverText)
    {
        sub_00000001403CBB00(pOldHoverText);
    }

    const D2ShrinesTxt* pShrinesTxtRecord = sub_000000014034B520(pOp->hObject);

    char szText[20];
    const size_t nLength = sub_00000001412329E0(szText, 20, pShrinesTxtRecord->wStringId);
    char* pEnd = szText;
    pEnd[nLength < 20 ? nLength : 0] = '\0';

    sub_000000014034DDE0(pOp->hObject, sub_00000001403CBA10(szText, pOp->pGame->dwGameFrame));
    sub_000000014034DD70(pOp->hObject, 1);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 6, pOp->pGame->dwGameFrame + 300, 0, 0, 0);

    const unsigned char nId = pShrinesTxtRecord->bCode;
    if (nId < 24 && sgcptShrineChart[nId].pfShrineCallback)
    {
        sgcptShrineChart[nId].pfShrineCallback(pOp->pGame->nDataSet, pOp, pShrinesTxtRecord);
    }
    else
    {
        D2GAME_SHRINES_Refill(pOp);
    }

    if (pShrinesTxtRecord->nResetTimeInMins)
    {
        EVENT_SetEvent(pOp->pGame, pOp->hObject, 5, pOp->pGame->dwGameFrame + 1 + 1200 * pShrinesTxtRecord->nResetTimeInMins, 0, 0, 0);
    }

#line 2440 "D2Game\\src\\Objects\\ObjMode.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) == 1);
    return 1;
}
