#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20C9];
    D2SeedStrc* pObjectSeed;                // 0x21D0
};
struct D2ObjectsTxt
{
    char p000[0x85];
    unsigned char nHasCollision[8];         // 0x085
    char p08D[0x5B];
    unsigned char bIsDoor;                  // 0x0E8
    char p0E9[0x14];
    unsigned char bLockable;                // 0x0FD
    char p0FE[0x5E];
    unsigned char nInitFn;                  // 0x15C
};
struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;               // 0x00
    unsigned char nInteractType;            // 0x08
    char p09[0xF];
    int n18;                             // 0x18
};
struct ObjectEvent_140323250
{
    int nId;                                // 0x00
    int nUnused04;                          // 0x04
    void* pData;                            // 0x08
};
struct ObjectControl_140323250
{
    ObjectEvent_140323250* pEvent;          // 0x00
    int nId;                                // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2ObjectDataStrc* pObjectData;          // 0x010
    char p018[0xB0];
    unsigned char nC8;                      // 0x0C8
    char p0C9[7];
    ObjectControl_140323250* pD0;           // 0x0D0
    char p0D8[0x20];
    void* pTimer;                              // 0x0F8
    char p100[0x24];
    unsigned int dwFlags;                   // 0x124
};
struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pObject;                    // 0x08
    D2ActiveRoomStrc* pRoom;                // 0x10
    D2SeedStrc* pSeed;                      // 0x18
    D2ObjectsTxt* pObjectsTxt;              // 0x20
    int nX;                                 // 0x28
    int nY;                                 // 0x2C
};
typedef void (*OBJINITFN)(D2ObjInitFnStrc* pOp);

struct D2DataTablesStrc
{
    char p0000[0x1528];
    D2ObjectsTxt* pObjectsTxt;              // 0x1528
    unsigned long long nObjectsTxtRecordCount; // 0x1530
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern OBJINITFN gpInitTable[0x51];   // 0x0000000141572090

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorRaw;
struct AllocatorVtbl { void* pfnSlot0; void* (*pfnAlloc)(AllocatorRaw*, unsigned long long, unsigned long long); };
struct AllocatorRaw { AllocatorVtbl* pVtbl; };
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
// iblis: differs the same object under the type this unit uses
void sub_00000001402EB880(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001402EB880
// iblis: differs the same object under the type this unit uses

template <class T> inline T* New()
{
    sub_000000014075F1C0();
    T* p = (T*)((D2AllocatorStrc*)((char*)&allocator))->Alloc(sizeof(T), 16);
    memset(p, 0, sizeof(T));
    return p;
}
template <class T> inline T* NewWithCall()
{
    sub_000000014075F1C0();
    AllocatorRaw* pHeap = (AllocatorRaw*)((char*)&allocator);
    void* (*pfnAlloc)(AllocatorRaw*, unsigned long long, unsigned long long) = pHeap->pVtbl->pfnAlloc;
    T* p = (T*)pfnAlloc(pHeap, sizeof(T), 16);
    memset(p, 0, sizeof(T));
    return p;
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    (nVersion >= 1 && nVersion <= 3) || (FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0);
    return g_aDataTables[nVersion].pDataTables;
}
inline int DATATBLS_GetNumObjects(unsigned char nVersion)
{
    return (int)DATATBLS_GetDataTables(nVersion)->nObjectsTxtRecordCount;
}
inline D2ObjectsTxt* UNITS_GetObjectsTxt(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->dwUnitType == 2)
        return pUnit->pObjectData->pObjectTxt;
    FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0);
    exit(-1);
}
inline void UNITS_SetFlag(D2UnitStrc* pUnit, unsigned int nFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlags |= nFlag;
    else
        pUnit->dwFlags &= ~nFlag;
}
inline int UNITS_CheckFlag(D2UnitStrc* pUnit, unsigned int nFlag) { return pUnit ? pUnit->dwFlags & nFlag : 0; }
inline int UNITS_GetMode(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->mode; }
inline int UNITS_GetClassId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwClassId; }
inline void UNITS_SetUnitId(D2UnitStrc* pUnit, int nUnitId)
{
    if (!pUnit)
        return;
    pUnit->dwUnitId = nUnitId;
}
inline void UNITS_SetC8(D2UnitStrc* pUnit, unsigned char n) { pUnit->nC8 = n; }
inline void UNITS_SetF8(D2UnitStrc* pUnit, void* p)
{
    if (!pUnit)
        return;
    pUnit->pTimer = p;
}
inline void UNITS_SetInteractType(D2UnitStrc* pUnit, unsigned char nType)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 2);
    pUnit->pObjectData->nInteractType = nType;
}
inline void UNITS_SetObjectOwner(D2UnitStrc* pUnit, int n18)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 2);
    pUnit->pObjectData->n18 = n18;
}
inline D2SeedStrc* OBJECTS_GetSeed(D2GameStrc* pGame) { return pGame->pObjectSeed; }
inline unsigned long long RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return lSeed;
}
inline int RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax) { int nResult = 0; if (nMax > 0) { unsigned int n = (unsigned int)RollRandomNumber(pSeed); nResult = ((nMax - 1) & nMax) ? n % nMax : n & (nMax - 1); } return nResult; }
inline ObjectControl_140323250* OBJECTS_NewControl()
{
    ObjectControl_140323250* pControl = New<ObjectControl_140323250>();
    pControl->nId = -1;
    ObjectEvent_140323250* pEvent = NewWithCall<ObjectEvent_140323250>();
    pEvent->nId = -1;
    pEvent->pData = nullptr;
    pControl->pEvent = pEvent;
    return pControl;
}

// Sets up a new object: its flags, its own start function, a one in fourteen chance for a lock that starts open, and its control block.
// 0x0000000140323250
void sub_0000000140323250(D2GameStrc* pGame, D2UnitStrc* pObject, int nUnitId, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2ObjectsTxt* pTxt = UNITS_GetObjectsTxt(pObject);
    UNITS_SetUnitId(pObject, nUnitId);
    UNITS_SetC8(pObject, 0);
    UNITS_SetFlag(pObject, 8, 0);
    UNITS_SetF8(pObject, nullptr);
    int nMode = UNITS_GetMode(pObject);
    if (nMode >= 8)
    {
        D2_ASSERT(nMode < 8);
        return;
    }
    if (pTxt->bIsDoor)
        UNITS_SetFlag(pObject, 4, 1);
    else
        UNITS_SetFlag(pObject, 4, 0);
    UNITS_SetInteractType(pObject, 0);
    unsigned short wClass = (unsigned short)UNITS_GetClassId(pObject);
    sub_00000001402EB880(pGame, pObject);
    D2_ASSERT(wClass < DATATBLS_GetNumObjects(pGame->nItemsTxtVersion));
    D2_ASSERT(pTxt->nInitFn < 0x51);
    D2SeedStrc* pSeed = OBJECTS_GetSeed(pGame);
    if (pTxt->nInitFn < 0x51 && gpInitTable[pTxt->nInitFn])
    {
        D2ObjInitFnStrc tOp;
        tOp.pGame = pGame;
        tOp.pObject = pObject;
        tOp.pRoom = pRoom;
        tOp.pSeed = pSeed;
        tOp.pObjectsTxt = pTxt;
        tOp.nX = nX;
        tOp.nY = nY;
        gpInitTable[pTxt->nInitFn](&tOp);
    }
    UNITS_SetObjectOwner(pObject, -1);
    nMode = UNITS_GetMode(pObject);
    UNITS_SetFlag(pObject, 2, pTxt->nHasCollision[nMode]);
    if (pTxt->bLockable && !UNITS_CheckFlag(pObject, 0x80))
    {
        int nRoll = RollLimitedRandomNumber(pSeed, 14);
        if (nRoll == 0)
        {
            nMode = 2;
            UNITS_ChangeAnimMode(pObject, nMode);
        }
    }
    pObject->pD0 = OBJECTS_NewControl();
}
