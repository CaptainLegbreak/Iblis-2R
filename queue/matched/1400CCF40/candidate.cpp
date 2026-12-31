// Iblis-Codex's OBJECT_InitObject (1.14d 0x004BC720, Source/D2Client/UNIT/Object.cpp), D2R form.
#include <string.h>
#include <intrin.h>
#include "D2Assert.h"

struct D2TxtRecord_0000000140254330
{
    char unk0x000[0x85];
    unsigned char nSelectable[8];           // 0x085
    char unk0x08D[0xD0 - 0x8D];
    unsigned char nLit[8];                  // 0x0D0
    unsigned char nBlocksLight[8];          // 0x0D8
    unsigned char aHasCollision[8];         // 0x0E0
    unsigned char nIsAttackable0;           // 0x0E8
    char unk0x0E9[0xF1 - 0xE9];
    unsigned char nOrderFlag[8];            // 0x0F1
    char unk0x0F9[0x124 - 0xF9];
    unsigned char nRed;                     // 0x124
    unsigned char nGreen;                   // 0x125
    unsigned char nBlue;                    // 0x126
};
typedef D2TxtRecord_0000000140254330 D2ObjectsTxt;

struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;               // 0x00
    unsigned char nInteractType;             // 0x08
    char unk0x09[0x13];
    int bPermanent;                         // 0x1C
    int unk0x20;                            // 0x20
    char unk0x24[0x78 - 0x24];
};

struct D2ActiveRoomStrc;

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
    char unk0x18[0x08];
    unsigned char nUnitSize;                // 0x20
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x04];
    unsigned int mode;                // 0x0C
    D2ObjectDataStrc* pObjectData;          // 0x10
    char unk0x18[0x20];
    D2StaticPathStrc* pStaticPath;          // 0x38
    char unk0x40[0x68];
    void* pLight;                           // 0xA8
    char unk0xB0[0x74];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x50];
    int cachedType;                         // 0x178
    int cachedKind;                      // 0x17C
    int width;                          // 0x180
    int height;                          // 0x184
    char unk0x188[0x35];
    unsigned char nVersion;                 // 0x1BD
};

struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};

struct D2ActInfoStrc
{
    int nTownLevelId;                       // 0x00
    char unk0x04[0x8C - 4];
};
struct D2DataTables
{
    char unk0x000[0x100];
    D2ActInfoStrc* pActInfo;                // 0x100
};
struct D2DataTablesSlotStrc
{
    D2DataTables* tables;
    void* other;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
typedef void* (*AllocFn_1400CCF40)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);

struct Owner_1400CCCA0;
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char, unsigned); // 0x0000000140254330
int sub_0000000140237600(D2UnitStrc* pUnit);   // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc* pUnit);   // 0x00000001402376B0
void sub_0000000140237B70(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140237B70
void UNITROOM_AddUnitToRoom(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x0000000140262350
// iblis: differs the same object under the type this unit uses
struct sub_00000001400D03A0_Object;
void UNITS_SetAnimStartFrame(sub_00000001400D03A0_Object* pUnit);   // 0x0000000140238090
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
int sub_00000001400CCD60(D2UnitStrc* pUnit, int nFlags);   // 0x00000001400CCD60
// iblis: differs the result is used here (test eax, eax after the call): the other unit's caller ignores it
void sub_00000001400CCCA0(Owner_1400CCCA0* pOwner, unsigned short nSize, char nFirst, char nSecond, char nThird);   // 0x00000001400CCCA0

inline void* MEMORY_Alloc_1400CCF40(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_1400CCF40 pfnAlloc = (*reinterpret_cast<AllocFn_1400CCF40**>(pAllocator))[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nVersion;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

__forceinline D2ObjectDataStrc* OBJECT_GetObjectData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 2);
    return pUnit->pObjectData;
}

inline int DUNGEON_GetTownLevelIdFromActNo(unsigned char nVersion, unsigned char nAct)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].tables->pActInfo[nAct].nTownLevelId;
}

inline void UNITS_InitializeStaticPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    pUnit->cachedType = pUnit->dwUnitType;
    pUnit->cachedKind = pUnit->dwClassId;
    pUnit->width = sub_0000000140237600(pUnit);
    pUnit->height = sub_00000001402376B0(pUnit);
    D2StaticPathStrc* pStaticPath = pUnit->pStaticPath;
    pStaticPath->nTargetX = (nX - nY) << 4;
    pStaticPath->nTargetY = (nX + nY) << 3;
    pStaticPath->nUnitSize = 0;
    pStaticPath->nXPos = nX;
    pStaticPath->nYPos = nY;
    pStaticPath->pRoom = pRoom;
}

struct ObjectEvent_1400CCF40
{
    D2UnitStrc* pUnit;
};

inline D2ObjectDataStrc* OBJECT_GetData2(D2UnitStrc* pUnit) { return pUnit->pObjectData; }
__forceinline void UNITS_ToggleUnitFlag(D2UnitStrc* pUnit, unsigned int nFlag, int bSet)
{
    D2_ASSERT(pUnit);
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlags |= nFlag;
    else
        pUnit->dwFlags &= ~nFlag;
}
inline void UNITS_SetSelectable(D2UnitStrc* pUnit, int bSet) { UNITS_ToggleUnitFlag(pUnit, 2, bSet); }
inline void UNITS_SetLight(D2UnitStrc* pUnit, int bSet) { UNITS_ToggleUnitFlag(pUnit, 0x20, bSet); }
__forceinline void UNITS_SetOrder(D2UnitStrc* pUnit, int bSet) { UNITS_ToggleUnitFlag(pUnit, 0x100000, bSet); }
__forceinline void UNITS_SetAttackable(D2UnitStrc* pUnit, int bSet) { UNITS_ToggleUnitFlag(pUnit, 4, bSet); }
__forceinline void UNITS_Set8(D2UnitStrc* pUnit, int bSet) { UNITS_ToggleUnitFlag(pUnit, 8, bSet); }
// 0x00000001400CCF40
void sub_00000001400CCF40(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nObjectId, unsigned char nMode)
{
    const unsigned char nVersion = UNITS_GetDataSet(pUnit);
    pUnit->pLight = nullptr;
    pUnit->mode = nMode;
    pUnit->pObjectData = (D2ObjectDataStrc*)MEMORY_Alloc_1400CCF40(sizeof(D2ObjectDataStrc));
    memset(pUnit->pObjectData, 0, sizeof(D2ObjectDataStrc));
    pUnit->pObjectData->bPermanent = 0;
    pUnit->pObjectData->unk0x20 = 0;

    D2ObjectsTxt* pTxt = sub_0000000140254330(nVersion, nObjectId);
    UNITS_SetSelectable(pUnit, pTxt->nSelectable[pUnit->mode]);

    pUnit->pObjectData->pObjectTxt = pTxt;
    UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
    if (pTxt->aHasCollision[pUnit->mode])
        sub_0000000140237B70(pUnit, pRoom, nX, nY);

    UNITS_SetAttackable(pUnit, pTxt->nIsAttackable0);

    UNITROOM_AddUnitToRoom(pUnit, pRoom);
    UNITS_Set8(pUnit, 0);
    UNITS_SetAnimStartFrame((sub_00000001400D03A0_Object*)pUnit);

    char* pRegistry = (char*)sub_0000000140244490();
    ObjectEvent_1400CCF40 tEvent;
    tEvent.pUnit = pUnit;
    sub_000000014006E4A0(pRegistry + 0x148, &tEvent);

    const int nAnimMode = pUnit->mode;
    UNITS_SetLight(pUnit, pTxt->nBlocksLight[pUnit->mode] ? 0 : 1);

    if (pTxt->nOrderFlag[pUnit->mode] == 1)
        UNITS_SetOrder(pUnit, 1);

    switch (pUnit->dwClassId)
    {
    case 0x3B:
    {
        const unsigned char nAct = DATATBLS_GetActFromLevel(nVersion, DUNGEON_GetLevelIdFromRoom(pRoom));
        const int eLevelId = DUNGEON_GetTownLevelIdFromActNo(nVersion, nAct);
        D2_ASSERT(eLevelId <= 0xFF);
        OBJECT_GetObjectData(pUnit)->nInteractType = eLevelId;
        break;
    }
    case 0x3C:
    {
        const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
        if (nLevelId == 0x26)
            OBJECT_GetObjectData(pUnit)->nInteractType = 4;
        else if (nLevelId == 4)
            OBJECT_GetObjectData(pUnit)->nInteractType = 0x26;
        break;
    }
    }

    if (!sub_00000001400CCD60(pUnit, 1))
        sub_00000001400CCCA0((Owner_1400CCCA0*)pUnit, pTxt->nLit[pUnit->mode], pTxt->nRed, pTxt->nGreen, pTxt->nBlue);
}
