#include "D2Assert.h"
struct ObjectRecord_1400DE590
{
    char pad000[0x127];
    unsigned char nFlags;                   // 0x127
};
struct ShrineRecord_1400DE590
{
    char pad00[0x1C];
};
struct ObjectData_1400DE590
{
    ObjectRecord_1400DE590* pRecord;        // 0x00
    unsigned char nInteractType;            // 0x08
    char pad09[0x07];
    ShrineRecord_1400DE590* pShrine;        // 0x10
};
struct Unit;
struct D2UnitStrc
{
    int type;                               // 0x000
    char pad004[0x0C];
    ObjectData_1400DE590* pObjectData;      // 0x010
    char pad018[0x1BD - 0x018];
    unsigned char version;                  // 0x1BD
};
struct D2DataTablesStrc
{
    char pad0000[0x19B0];
    ShrineRecord_1400DE590* pShrinesTxt;                 // 0x19B0
    unsigned long long nShrinesTxtRecordCount;           // 0x19B8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
void* sub_0000000140236D60(unsigned char nFirst, int nSecond);   // 0x0000000140236D60
// iblis: differs this unit declares it on its own view of the same types
D2UnitStrc* sub_0000000140067E60(void* pUnit, int nId, int nClassId, int nX, int nY, int nType, int nMode, unsigned char nFlag);   // 0x0000000140067E60
// iblis: differs this unit declares it on its own view of the same types
unsigned char sub_0000000140236B10(Unit* pArg1);   // 0x0000000140236B10
void sub_00000001400CF390(void* pContext);   // 0x00000001400CF390

static __forceinline unsigned char UNITS_GetVersion(const D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->version; }
static __forceinline void UNITS_SetInteractType(D2UnitStrc* pUnit, unsigned char nInteractType)
{
    D2_ASSERT(pUnit->type == 2);
    pUnit->pObjectData->nInteractType = nInteractType;
}
static __forceinline int UNITS_IsShrine(const D2UnitStrc* pUnit)
{
    if (pUnit->type == 2 && (pUnit->pObjectData->pRecord->nFlags & 1))
        return 1;
    return 0;
}
static __forceinline ShrineRecord_1400DE590* DATATBLS_GetShrinesTxtRecord(unsigned char nVersion, unsigned int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* const pTables = g_aDataTables[nVersion].pDataTables;
    D2_ASSERT(nIndex < pTables->nShrinesTxtRecordCount);
    return &pTables->pShrinesTxt[nIndex];
}
static __forceinline void UNITS_SetShrineTxtRecordInObjectData(D2UnitStrc* pUnit, ShrineRecord_1400DE590* pRecord)
{
    D2_ASSERT(pUnit->type == 2);
    pUnit->pObjectData->pShrine = pRecord;
}
static __forceinline void SHRINE_Init(D2UnitStrc* pUnit)
{
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    UNITS_SetShrineTxtRecordInObjectData(pUnit, DATATBLS_GetShrinesTxtRecord(nVersion, sub_0000000140236B10((Unit*)pUnit)));
    sub_00000001400CF390(pUnit);
}
static __forceinline D2UnitStrc* CUNIT_Create(unsigned char nVersion, int nId, int nClassId, int nX, int nY, int nType, int nMode, unsigned char nFlag, unsigned char nInteractType)
{
    void* const pNew = sub_0000000140236D60(nVersion, nType);
    if (!pNew)
        return nullptr;
    D2UnitStrc* const pUnit = sub_0000000140067E60(pNew, nId, nClassId, nX, nY, nType, nMode, nFlag);
    if (pUnit)
    {
        UNITS_SetInteractType(pUnit, nInteractType);
        if (UNITS_IsShrine(pUnit))
            SHRINE_Init(pUnit);
    }
    return pUnit;
}
#pragma pack(push, 1)
struct Packet_1400DE590
{
    unsigned char nId;                      // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    unsigned short nClassId;                // 0x06
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    unsigned char nMode;                    // 0x0C
    unsigned char nInteractType;            // 0x0D
};
#pragma pack(pop)

// The packet that puts an object on the map; a shrine also gets its record.
// 0x00000001400DE590
void sub_00000001400DE590(const Packet_1400DE590* pPacket)
{
    const int nUnitId = pPacket->nUnitId;
    const unsigned short nClassId = pPacket->nClassId;
    const unsigned short nX = pPacket->nX;
    const unsigned short nY = pPacket->nY;
    CUNIT_Create(g_0000000141C78ABF, nUnitId, nClassId, nX, nY, pPacket->nUnitType, 0, pPacket->nMode, pPacket->nInteractType);
}
