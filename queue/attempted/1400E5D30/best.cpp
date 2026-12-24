#include "D2Assert.h"
#include <intrin.h>

// GFX_AddUnitOverlay (1.14d 0x00470390 in Source/D2Client/ENGINE/Gfx.cpp, body from Iblis-Codex), D2R form: the overlay
// comes from a locked pool, gets a running id, and is announced to two registries after it is linked in.

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct List_1400E42B0
{
    char p00[0x1C];
    int nSize;                              // 0x1C
};
struct Tile_140114860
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
    List_1400E42B0* pLight;                 // 0x40
    char p48[0x60];
    int nUniqueId;                          // 0xA8
    Tile_140114860* pNext;                  // 0xB0
};
struct GfxData_1400E2380
{
    char p000[0x440];
    Tile_140114860* pOverlays;              // 0x440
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
    GfxData_1400E2380* pGfxData;            // 0x078
    char p080[0xA4];
    unsigned int flags;
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_14006CE00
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
struct sub_0000000140BC7BB0_Object;
struct _RTL_SRWLOCK { void* Ptr; };
struct Registry_14028B4C0;
struct OverlayEvent_1400E2380
{
    D2UnitStrc* pUnit;                      // 0x00
    Tile_140114860* pOverlay;               // 0x08
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern _RTL_SRWLOCK g_0000000141E11F48;   // 0x0000000141E11F48
extern sub_0000000140BC7BB0_Object g_0000000141E11EB0;   // 0x0000000141E11EB0
extern long g_00000001419D50A8;   // 0x00000001419D50A8
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

Record_14006CE00* sub_000000014006CE00(unsigned char nVersion, int nId);   // 0x000000014006CE00
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
// iblis: differs the same object under the type name this unit uses
MonsterStats* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
int sub_00000001400DE810(D2UnitStrc* pOwner, int nId);   // 0x00000001400DE810
// iblis: differs the same object under the type name this unit uses
void sub_00000001400E28D0(D2UnitStrc* pUnit, int nUnused, int nId);   // 0x00000001400E28D0
// iblis: differs the same object under the type name this unit uses
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPoolArg);   // 0x0000000140BC8000
int sub_0000000140114860(D2UnitStrc* pUnit, const Tile_140114860* pTile);   // 0x0000000140114860
List_1400E42B0* sub_0000000140097E80(D2UnitStrc* pOwner, int nKind, unsigned int nCount, char nArg3, char nFirst, char nSecond, char nThird);   // 0x0000000140097E80
// iblis: differs the same object under the type name this unit uses
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0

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
    MonsterStats* pMonStats2TxtRecord = sub_000000014006CB50(pUnit->tableIndex, pUnit->dwClassId);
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
            MonsterStats* pMonStats2TxtRecord = sub_000000014006CB50(pUnit->tableIndex, pUnit->dwClassId);
            if (pMonStats2TxtRecord)
                return pMonStats2TxtRecord->nHeight - 1;
            break;
        }
        }
    }
    return 0;
}

__forceinline void DLIGHTMAP_SetLightSize(List_1400E42B0* pLight, int nRadius)
{
    D2_ASSERT(pLight);
    pLight->nSize = (nRadius < 18 ? nRadius : 18) << 3;
}

__forceinline GfxData_1400E2380* CUNIT_GetGfxData(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return pUnit->pGfxData;
}

__forceinline void GFX_SyncStateOverlay(Tile_140114860* pOverlay, GfxData_1400E2380* pGfx)
{
    for (Tile_140114860* pOther = pGfx->pOverlays; pOther; pOther = pOther->pNext)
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
    Record_14006CE00* pTxt = sub_000000014006CE00(GetVersion(pUnit), nOverlay);
    if (!pTxt)
        return;

    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (pUnit)
    {
        if (pUnit->secondaryFlags & 0x40000)
            return;

        if (pUnit->dwUnitType == 1 && CheckMonStats2Flag(pUnit, 4))
            return;
    }

    if (nType == 8 && sub_00000001400DE810(pUnit, nOverlay))
        return;

    switch (nOverlay)
    {
    case 0x8C:
    case 0x8D:
    case 0x8E:
    case 0x9E:
        break;
    default:
        sub_00000001400E28D0(pUnit, 0, nOverlay);
        break;
    }

    AcquireSRWLockExclusive(&g_0000000141E11F48);
    Tile_140114860* pNew = (Tile_140114860*)sub_0000000140BC8000(&g_0000000141E11EB0);
    ReleaseSRWLockExclusive(&g_0000000141E11F48);
    D2_ASSERT(pNew);
    *pNew = {};
    pNew->nUniqueId = _InterlockedIncrement(&g_00000001419D50A8);
    pNew->n00 = nType;
    pNew->nId = nOverlay;
    if (pUnit && pNew->nFrames <= 0)
        pNew->nFrames = sub_0000000140114860(pUnit, pNew);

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
        pNew->pLight = sub_0000000140097E80(pUnit, 1, pTxt->nInitRadius, (char)0xFF, pTxt->nRed, pTxt->nGreen, pTxt->nBlue);
        if (pTxt->nRadius != pTxt->nInitRadius && pTxt->nRadius > 0)
            DLIGHTMAP_SetLightSize(pNew->pLight, pTxt->nRadius);
    }

    GfxData_1400E2380* pGfx = CUNIT_GetGfxData(pUnit);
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

    OverlayEvent_1400E2380 tEvent = { pUnit, pNew };
    sub_00000001400780C0((char*)sub_000000014028B4C0() + 0x308, &tEvent);
    if (pNew->n00 == 8)
    {
        OverlayEvent_1400E2380 tStateEvent = { pUnit, pNew };
        sub_00000001400780C0((char*)sub_000000014028B4C0() + 0x348, &tStateEvent);
    }
}

// OBJECT_SetObjectMode: complete Object.cpp591 antecedent. Modern Target mode
// occupies a pointer-sized slot at +8; its low int is passed to mode APIs.
struct ObjectRecord { unsigned char data[0x168]; };
struct ObjectData { ObjectRecord* record; };
struct UnitTarget { int param1; int reserved4; long long mode; };
void OBJECT_SetDoorMode(D2UnitStrc*,int,int); // 0x00000001400E5AC0
int sub_0000000140075CF0(D2UnitStrc*,int); // 0x0000000140075CF0
void sub_00000001400E2A20(D2UnitStrc*); // 0x00000001400E2A20
void sub_000000014027E980(D2UnitStrc*); // 0x000000014027E980
// iblis: differs same owner pointer under this unit view, all five inputs retained.
void sub_00000001400E42B0(D2UnitStrc*,unsigned short,char,char,char); // 0x00000001400E42B0
void UNITSND_UpdateModeSound(D2UnitStrc*); // 0x00000001401425C0
// iblis: differs same object pointer view.
void sub_000000014027F030(D2UnitStrc*); // 0x000000014027F030

// 0x00000001400E5D30
void OBJECT_SetObjectMode(D2UnitStrc* unit, UnitTarget* target)
{
    ObjectRecord* txt = unit->objectData->record;
    if(txt->data[0xFA])
        OBJECT_SetDoorMode(unit,target->param1,(int)target->mode);
    else
    {
        sub_0000000140075CF0(unit,(int)target->mode);
        sub_00000001400E2A20(unit);
        if(txt->data[0x160])
        {
            const int id = unit ? unit->dwClassId : -1;
            if((id==0x162 || id==0x163 || id==0x18D || id==0x195 || id==0x197 || id==0x196 || id==0x164) && unit->dwAnimMode==0)
                AddOverlay(unit,0x47,3,0,0,0,0);
        }
        if(txt->data[0x85+unit->dwAnimMode]) unit->flags |= 2;
        else unit->flags &= ~2u;
        if(!txt->data[0xE0+unit->dwAnimMode]) sub_000000014027E980(unit);
        if(txt->data[0xF1+unit->dwAnimMode]==1) unit->flags |= 0x100000;
        sub_00000001400E42B0(unit,txt->data[0xD0+target->mode],(char)txt->data[0x124],(char)txt->data[0x125],(char)txt->data[0x126]);
    }
    UNITSND_UpdateModeSound(unit);
    sub_000000014027F030(unit);
    struct UnitEvent { D2UnitStrc* unit; } event = { unit };
    sub_00000001400780C0((char*)sub_000000014028B4C0()+0x148,&event);
    if(!txt->data[0xD8+unit->dwAnimMode]) unit->flags |= 0x20;
    else unit->flags &= ~0x20u;
}
