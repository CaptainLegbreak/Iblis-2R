// Iblis-Codex's OBJECTS_OperateFunction02_Shrine (1.14d 0x00583C70, Source/D2Game/OBJECTS/ObjMode.cpp), D2R form: the
// shrine's hover text is the shrine's own string, and the anim-end event comes first.
#include <string.h>
#include <intrin.h>
#include "D2Assert.h"

struct D2HoverTextStrc
{
    unsigned int dwDisplayTime;             // 0x00
    unsigned int dwExpireTime;              // 0x04
    unsigned char nLangId;                  // 0x08
    char unk0x09[0x0F];
    char szMsg[0x100];                      // 0x18
};

struct D2ObjectDataStrc
{
    char unk0x00[0x18];
    int dwOperateGUID;                      // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2ObjectDataStrc* pObjectData;          // 0x010
    char unk0x18[0xE0];
    D2HoverTextStrc* pHoverText;            // 0x0F8
    char unk0x100[0x24];
    unsigned int dwFlagEx;                  // 0x124
};

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* hObject;                    // 0x08
    D2UnitStrc* hPlayer;                    // 0x10
    char unk0x18[0x08];
    int nObjectIdx;                         // 0x20
};

struct D2TxtRecord_0000000140254330
{
    char unk0x000[0x9C];
    unsigned int dwFrameCnt1;               // 0x09C
    char unk0x0A0[0x29];
    unsigned char nCycleAnim1;              // 0x0C9
    char unk0x0CA[0x36];
    unsigned char nMode2;                   // 0x100
};

struct D2ShrinesTxt
{
    unsigned char bCode;                    // 0x00
    char unk0x01[0x0F];
    unsigned char nResetTimeInMins;         // 0x10
    char unk0x11[0x03];
    unsigned short wStringId;               // 0x14
};

typedef void (*SHRINECALLBACK)(unsigned char nVersion, D2ObjOperateFnStrc* pOp, D2ShrinesTxt* pShrinesTxtRecord);
struct D2ShrineTableStrc
{
    SHRINECALLBACK pfShrineCallback;
    void* pUnused;
};
extern const D2ShrineTableStrc g_00000001415737F0[0x18];   // 0x00000001415737F0

struct Allocator_1403927B0
{
    virtual void Slot00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);   // 0x08
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);       // 0x20
};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char, unsigned); // 0x0000000140254330
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
void* sub_0000000140239E80(D2UnitStrc* pUnit);   // 0x0000000140239E80
__declspec(noalias) unsigned long long sub_0000000140B50070(char* b, unsigned long long size, unsigned u);   // 0x0000000140B50070
int sub_0000000140477F20();   // 0x0000000140477F20
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
struct Op;
struct ShrineRecord;
void D2GAME_SHRINES_Refill(unsigned char dataset, Op* op, ShrineRecord* record);   // 0x0000000140390150

inline Allocator_1403927B0* GetAllocator_1403927B0()
{
    sub_000000014075F1C0();
    return reinterpret_cast<Allocator_1403927B0*>((char*)&allocator);
}

inline D2ObjectDataStrc* OBJECT_GetObjectData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 2);
    return pUnit->pObjectData;
}

inline void CHAT_FreeHoverMsg(D2HoverTextStrc* pHoverMsg)
{
    GetAllocator_1403927B0()->Free(pHoverMsg);
}

inline void SStrCopyN(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount)
{
    const char* p = szSource;
    while (p < szSource + nCount && *p)
    {
        ++p;
    }
    const unsigned long long nFound = p - szSource;
    const unsigned long long nMax = nDestSize - 1;
    const unsigned long long nLength = nFound < nMax ? nFound : nMax;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = '\0';
}

inline D2HoverTextStrc* CHAT_AllocHoverMsg(const char* szText, int nTimeout)
{
    unsigned long long nLength = strlen(szText);
    if (!nLength)
    {
        return nullptr;
    }
    if (nLength >= 255)
    {
        nLength = 255 - 1;
    }
    D2HoverTextStrc* pHoverMsg = (D2HoverTextStrc*)GetAllocator_1403927B0()->Alloc(sizeof(D2HoverTextStrc), 16);
    memset(pHoverMsg, 0, sizeof(D2HoverTextStrc));
    const unsigned int nDisplayTime = 8 * (int)nLength + 125;
    __iso_volatile_store32((volatile int*)&pHoverMsg->dwDisplayTime, nDisplayTime);
    __iso_volatile_store32((volatile int*)&pHoverMsg->dwExpireTime, nDisplayTime + nTimeout);
    SStrCopyN(pHoverMsg->szMsg, sizeof(pHoverMsg->szMsg), szText, nLength + 1);
    pHoverMsg->szMsg[nLength + 1] = '\0';
    pHoverMsg->nLangId = (unsigned char)sub_0000000140477F20();
    return pHoverMsg;
}

inline void UNIT_SetHoverText(D2UnitStrc* pUnit, D2HoverTextStrc* pHoverText)
{
    if (pUnit)
    {
        pUnit->pHoverText = pHoverText;
    }
}

inline void SetUnitFlagMask(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
    {
        pUnit->dwFlagEx |= nFlag;
    }
}

// 0x00000001403927B0
int sub_00000001403927B0(D2ObjOperateFnStrc* pOp, int nOperate)
{
    D2UnitStrc* pObject = pOp->hObject;
    D2_ASSERT(pObject);
    if (pObject->mode != 0)
    {
        return 0;
    }

    D2ObjectDataStrc* pObjectData = OBJECT_GetObjectData(pObject);
    D2_ASSERT(pObjectData->dwOperateGUID == -1);
    D2UnitStrc* pPlayer = pOp->hPlayer;
    struct W_nOperateGUID_10 { int v; }; W_nOperateGUID_10 w_nOperateGUID; w_nOperateGUID.v = -1;
    if (pPlayer)
    {
        w_nOperateGUID.v = pPlayer->dwUnitId;
    }
    pObjectData->dwOperateGUID = w_nOperateGUID.v;
    UNITS_ChangeAnimMode(pOp->hObject, 1);

    D2TxtRecord_0000000140254330* pObjectsTxtRecord = sub_0000000140254330(pOp->pGame->nVersion, pOp->nObjectIdx);
    if (!pObjectsTxtRecord->nCycleAnim1 && pObjectsTxtRecord->nMode2)
    {
        Event(pOp->pGame, pOp->hObject, 1, pOp->pGame->frame + 1 + (pObjectsTxtRecord->dwFrameCnt1 >> 8), nullptr, 0, 0, 0);
    }

    if (pOp->hObject && pOp->hObject->pHoverText)
    {
        CHAT_FreeHoverMsg(pOp->hObject->pHoverText);
    }

    D2ShrinesTxt* pShrinesTxtRecord = (D2ShrinesTxt*)sub_0000000140239E80(pOp->hObject);
    char szText[20];
    unsigned long long nWritten = sub_0000000140B50070(szText, sizeof(szText), pShrinesTxtRecord->wStringId);
    unsigned long long nEnd = 0;
    if (nWritten < sizeof(szText))
    {
        nEnd = nWritten;
    }
    szText[nEnd] = '\0';

    D2HoverTextStrc* pHoverText = CHAT_AllocHoverMsg(szText, pOp->pGame->frame);
    UNIT_SetHoverText(pOp->hObject, pHoverText);
    D2UnitStrc* pHoverUnit = pOp->hObject;
    sub_0000000140262540(pHoverUnit);
    Event(pOp->pGame, pOp->hObject, 6, pOp->pGame->frame + 300, nullptr, 0, 0, 0);
    SetUnitFlagMask(pHoverUnit, 0x100);

    const unsigned char nId = pShrinesTxtRecord->bCode;
    if (nId < 0x18 && g_00000001415737F0[nId].pfShrineCallback)
    {
        g_00000001415737F0[nId].pfShrineCallback(pOp->pGame->nVersion, pOp, pShrinesTxtRecord);
    }
    else
    {
        D2GAME_SHRINES_Refill(pOp->pGame->nVersion, (Op*)pOp, (ShrineRecord*)pShrinesTxtRecord);
    }

    if (pShrinesTxtRecord->nResetTimeInMins)
    {
        Event(pOp->pGame, pOp->hObject, 5, pOp->pGame->frame + 1 + 1200 * pShrinesTxtRecord->nResetTimeInMins, nullptr, 0, 0, 0);
    }

    D2_ASSERT(pOp->hObject && pOp->hObject->mode == 1);
    return 1;
}
