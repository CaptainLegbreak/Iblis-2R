#include "D2Assert.h"
#include <intrin.h>

// GFX_AddUnitOverlay (1.14d 0x00470390 in Source/D2Client/ENGINE/Gfx.cpp, body from Iblis-Codex), D2R form: the overlay
// comes from a locked pool, gets a running id, and is announced to two registries after it is linked in.

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct List_1400CCCA0
{
    char p00[0x1C];
    int nSize;                              // 0x1C
};
struct Tile_1400F55C0
{
    int n00;                                // 0x00
    int nId;                                // 0x04
    int nCurrent;                           // 0x08
    int nNextOverlay;                       // 0x0C
    int nNextState;                         // 0x10
    int nSpeed;                             // 0x14
    int nFrame;                             // 0x18
    int nFrames;                            // 0x1C
    int nXOffset;                           // 0x20
    int nYOffset;                           // 0x24
    int nDelay;                             // 0x28
    unsigned int stamp;
    unsigned int delayStart;
    int bFront;                             // 0x34
    int nState;                             // 0x38
    int bFirst;                             // 0x3C
    List_1400CCCA0* pLight;                 // 0x40
    char p48[0x60];
    int nUniqueId;                          // 0xA8
    Tile_1400F55C0* pNext;                  // 0xB0
};
struct GfxData_1400CAD10
{
    char p000[0x440];
    Tile_1400F55C0* pOverlays;              // 0x440
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;
    int dwAnimMode;
    struct ObjectData* objectData;
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x48];
    GfxData_1400CAD10* pGfxData;            // 0x078
    char p080[0xA4];
    unsigned int flags;
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_140067400
{
    char p00[0xA4];
    unsigned char nPreDraw;                 // 0xA4
    char pA5[0x7];
    int nXOffset;                           // 0xAC
    int nYOffset;                           // 0xB0
    int aHeight[4];                         // 0xB4
    int nAnimRate;                          // 0xC4
    int nInitRadius;                        // 0xC8
    int nRadius;                            // 0xCC
    int nLoopWaitTime;                      // 0xD0
    char pD4;
    unsigned char nRed;                     // 0xD5
    unsigned char nGreen;                   // 0xD6
    unsigned char nBlue;                    // 0xD7
};
struct MonsterStats
{
    char p00[0x4];
    unsigned char nFlags4;                  // 0x04
    char p05[0x7];
    unsigned char nHeight;                  // 0x0C
};
struct sub_0000000140B4D810_Object;
struct _RTL_SRWLOCK { void* Ptr; };
struct Registry_140244490;
struct OverlayEvent_1400CAD10
{
    D2UnitStrc* pUnit;                      // 0x00
    Tile_1400F55C0* pOverlay;               // 0x08
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern _RTL_SRWLOCK g_0000000141D22D08;   // 0x0000000141D22D08
extern sub_0000000140B4D810_Object g_0000000141D22C70;   // 0x0000000141D22C70
extern long g_00000001418E5E84;   // 0x00000001418E5E84
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

Record_140067400* sub_0000000140067400(unsigned char nVersion, int nId);   // 0x0000000140067400
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
// iblis: differs the same object under the type name this unit uses
MonsterStats* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
int sub_00000001400C7010(D2UnitStrc* pOwner, int nId);   // 0x00000001400C7010
// iblis: differs the same object under the type name this unit uses
void sub_00000001400CB260(D2UnitStrc* pUnit, int nUnused, int nId);   // 0x00000001400CB260
// iblis: differs the same object under the type name this unit uses
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPoolArg);   // 0x0000000140B4DC60
int sub_00000001400F55C0(D2UnitStrc* pUnit, const Tile_1400F55C0* pTile);   // 0x00000001400F55C0
List_1400CCCA0* sub_0000000140087830(D2UnitStrc* pOwner, int nKind, unsigned int nCount, char nArg3, char nFirst, char nSecond, char nThird);   // 0x0000000140087830
// iblis: differs the same object under the type name this unit uses
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

__forceinline unsigned char GetVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

__forceinline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

__forceinline int ITEMS_RollLimitedRandomNumber(D2UnitStrc* pPlayer, int nMax)
{
    D2_ASSERT(pPlayer);
    return SEED_RollLimitedRandomNumber(&pPlayer->pSeed, nMax);
}

__forceinline int CheckMonStats2Flag(D2UnitStrc* pUnit, int nFlag)
{
    MonsterStats* pMonStats2TxtRecord = sub_0000000140067150(pUnit->tableIndex, pUnit->dwClassId);
    if (!pMonStats2TxtRecord)
        return 0;
    return pMonStats2TxtRecord->nFlags4 & nFlag;
}

__forceinline int UNITS_GetOverlayHeight(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
            return 1;
        case 1:
        {
            MonsterStats* pMonStats2TxtRecord = sub_0000000140067150(pUnit->tableIndex, pUnit->dwClassId);
            if (pMonStats2TxtRecord)
                return pMonStats2TxtRecord->nHeight - 1;
            break;
        }
        }
    }
    return 0;
}

__forceinline void DLIGHTMAP_SetLightSize(List_1400CCCA0* pLight, int nRadius)
{
    D2_ASSERT(pLight);
    pLight->nSize = (nRadius < 18 ? nRadius : 18) << 3;
}

__forceinline GfxData_1400CAD10* CUNIT_GetGfxData(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return pUnit->pGfxData;
}

__forceinline void GFX_SyncStateOverlay(Tile_1400F55C0* pOverlay, GfxData_1400CAD10* pGfx)
{
    for (Tile_1400F55C0* pOther = pGfx->pOverlays; pOther; pOther = pOther->pNext)
    {
        if (pOther->n00 == 8 && pOther != pOverlay)
        {
            if (pOther->nState == pOverlay->nState)
            {
                pOverlay->bFirst = pOther->bFirst;
                pOverlay->nCurrent = pOther->nCurrent;
                return;
            }
            if (pOther->bFirst)
            {
                pOverlay->bFirst = 0;
                return;
            }
        }
    }
    pOverlay->bFirst = 1;
    pOverlay->nCurrent = 0;
}

__forceinline void AddOverlay(D2UnitStrc* pUnit, int nOverlay, int nType, int nArg4, int nArg5, int nArg6, int nArg7)
{
    Record_140067400* pTxt = sub_0000000140067400(GetVersion(pUnit), nOverlay);
    if (!pTxt)
        return;

    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pUnit)
    {
        if (pUnit->secondaryFlags & 0x40000)
            return;

        if (pUnit->dwUnitType == 1 && CheckMonStats2Flag(pUnit, 4))
            return;
    }

    if (nType == 8 && sub_00000001400C7010(pUnit, nOverlay))
        return;

    switch (nOverlay)
    {
    case 0x8C:
    case 0x8D:
    case 0x8E:
    case 0x9E:
        break;
    default:
        sub_00000001400CB260(pUnit, 0, nOverlay);
        break;
    }

    AcquireSRWLockExclusive(&g_0000000141D22D08);
    Tile_1400F55C0* pNew = (Tile_1400F55C0*)sub_0000000140B4DC60(&g_0000000141D22C70);
    ReleaseSRWLockExclusive(&g_0000000141D22D08);
    D2_ASSERT(pNew);
    *pNew = {};
    pNew->nUniqueId = _InterlockedIncrement(&g_00000001418E5E84);
    pNew->n00 = nType;
    pNew->nId = nOverlay;
    if (pUnit && pNew->nFrames <= 0)
        pNew->nFrames = sub_00000001400F55C0(pUnit, pNew);

    switch (nType)
    {
    case 2:
        pNew->nCurrent = 1;
        break;
    case 6:
        pNew->nFrame = ITEMS_RollLimitedRandomNumber(pPlayer, pNew->nFrames);
        break;
    default:
        pNew->nCurrent = nArg5;
        pNew->nNextOverlay = nArg6;
        pNew->nNextState = nArg7;
        break;
    }

    pNew->nXOffset = pTxt->nXOffset;
    pNew->nYOffset = pTxt->nYOffset;
    switch (UNITS_GetOverlayHeight(pUnit))
    {
    case -1:
        pNew->nYOffset += 0x4B;
        break;
    case 0:
        pNew->nYOffset += pTxt->aHeight[0];
        break;
    case 1:
        pNew->nYOffset += pTxt->aHeight[1];
        break;
    case 2:
        pNew->nYOffset += pTxt->aHeight[2];
        break;
    case 3:
        pNew->nYOffset += pTxt->aHeight[3];
        break;
    }

    if (pTxt->nRadius)
    {
        pNew->pLight = sub_0000000140087830(pUnit, 1, pTxt->nInitRadius, (char)0xFF, pTxt->nRed, pTxt->nGreen, pTxt->nBlue);
        if (pTxt->nRadius != pTxt->nInitRadius && pTxt->nRadius > 0)
            DLIGHTMAP_SetLightSize(pNew->pLight, pTxt->nRadius);
    }

    GfxData_1400CAD10* pGfx = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfx);
    pNew->bFront = pTxt->nPreDraw;
    pNew->pNext = pGfx->pOverlays;
    pGfx->pOverlays = pNew;
    if (pNew->n00 == 8)
    {
        pNew->nState = nArg5;
        GFX_SyncStateOverlay(pNew, pGfx);
    }

    if (nArg4)
        pNew->nFrame = ITEMS_RollLimitedRandomNumber(pPlayer, nArg4 << 8);

    pNew->nSpeed = pTxt->nAnimRate << 4;
    pNew->nDelay = pTxt->nLoopWaitTime;

    OverlayEvent_1400CAD10 tEvent = { pUnit, pNew };
    sub_000000014006E4A0((char*)sub_0000000140244490() + 0x308, &tEvent);
    if (pNew->n00 == 8)
    {
        OverlayEvent_1400CAD10 tStateEvent = { pUnit, pNew };
        sub_000000014006E4A0((char*)sub_0000000140244490() + 0x348, &tStateEvent);
    }
}

// OBJECT_SetObjectMode: complete Object.cpp591 antecedent. Modern Target mode
// occupies a pointer-sized slot at +8; its low int is passed to mode APIs.
struct ObjectRecord { unsigned char data[0x168]; };
struct ObjectData { ObjectRecord* record; };
struct UnitTarget { int param1; int reserved4; long long mode; };
void OBJECT_SetDoorMode(D2UnitStrc*,int,int); // 0x00000001400CE410
int sub_000000014006C1A0(D2UnitStrc*,int); // 0x000000014006C1A0
void sub_00000001400CB3B0(D2UnitStrc*); // 0x00000001400CB3B0
void sub_0000000140237A30(D2UnitStrc*); // 0x0000000140237A30
// iblis: differs same owner pointer under this unit view, all five inputs retained.
void sub_00000001400CCCA0(D2UnitStrc*,unsigned short,char,char,char); // 0x00000001400CCCA0
void UNITSND_UpdateModeSound(D2UnitStrc*); // 0x000000014011D1A0
// iblis: differs same object pointer view.
void sub_0000000140238090(D2UnitStrc*); // 0x0000000140238090

// 0x00000001400CE680
void OBJECT_SetObjectMode(D2UnitStrc* unit, UnitTarget* target)
{
    ObjectRecord* txt = unit->objectData->record;
    if(txt->data[0xFA])
        OBJECT_SetDoorMode(unit,target->param1,(int)target->mode);
    else
    {
        sub_000000014006C1A0(unit,(int)target->mode);
        sub_00000001400CB3B0(unit);
        if(txt->data[0x160])
        {
            const int id = unit ? unit->dwClassId : -1;
            if((id==0x162 || id==0x163 || id==0x18D || id==0x195 || id==0x197 || id==0x196 || id==0x164) && unit->dwAnimMode==0)
                AddOverlay(unit,0x47,3,0,0,0,0);
        }
        if(txt->data[0x85+unit->dwAnimMode]) unit->flags |= 2;
        else unit->flags &= ~2u;
        if(!txt->data[0xE0+unit->dwAnimMode]) sub_0000000140237A30(unit);
        if(txt->data[0xF1+unit->dwAnimMode]==1) unit->flags |= 0x100000;
        sub_00000001400CCCA0(unit,txt->data[0xD0+target->mode],(char)txt->data[0x124],(char)txt->data[0x125],(char)txt->data[0x126]);
    }
    UNITSND_UpdateModeSound(unit);
    sub_0000000140238090(unit);
    struct UnitEvent { D2UnitStrc* unit; } event = { unit };
    sub_000000014006E4A0((char*)sub_0000000140244490()+0x148,&event);
    if(!txt->data[0xD8+unit->dwAnimMode]) unit->flags |= 0x20;
    else unit->flags &= ~0x20u;
}
