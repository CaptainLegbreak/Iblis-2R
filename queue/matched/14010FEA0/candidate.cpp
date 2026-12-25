#include "D2Assert.h"


// Ends a missile's client side: plays its class's end hook, plays the class's end sound unless that skill already runs
// on it (looped when it rides a live target), resets its pending state, then frees it by id.
struct sub_0000000140087B30_State;

struct ClassRecord_14010FEA0
{
    char _unk0x00[0x32];
    short nHook;                                    // 0x32
    char _unk0x34[0x36 - 0x34];
    short nSound;                                   // 0x36
};

struct MissileData_14010FEA0
{
    char _unk0x00[0x50];
    char aTarget[0x08];                             // 0x50
    bool bHasTarget;                                // 0x58
};

struct Unit_1400EE480
{
    int nType;                                      // 0x000
    int nClassId;                                   // 0x004
    unsigned int dwUnitId;                          // 0x008
    char _unk0x00C[0x10 - 0x0C];
    MissileData_14010FEA0* pMissileData;            // 0x010
    char _unk0x018[0xA8 - 0x18];
    sub_0000000140087B30_State* pA8;           // 0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int nFlags124;                           // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nSlot;                            // 0x1BD
};

typedef unsigned char uint8_t;

struct Record_1400C5F30
{
    char aData[0x1CC];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1120];
    Record_1400C5F30* pRecords_1120;                    // 0x1120
    unsigned long long nRecords_1128;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x00000001400C5F30
static __declspec(noinline) Record_1400C5F30* sub_00000001400C5F30(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_1128)
            return &pDataTables->pRecords_1120[nId];
    }
    return nullptr;
}

struct Item_14011C0A0;
struct Owner_14011C0A0;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
void sub_00000001400F0180(int nSoundId, void* pUnit, void* p3, int nFlags, bool b5);   // 0x00000001400F0180
// iblis: differs the fourth argument is a 32-bit flag here (sbb r9d / and r9d,3), not a pointer
void sub_0000000140087B30(sub_0000000140087B30_State* pState);   // 0x0000000140087B30
void CUNIT_RemoveServerSideUnit(int, int);   // 0x0000000140067750
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void CLIENT_RemoveUnit(int nUnitId, int nUnitType)
{
    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// iblis: differs the type is passed as the whole dword here (mov edx, dword), not a zero-extended byte

inline void* GetTarget_14010FEA0(Unit_1400EE480* pUnit)
{
    if (pUnit->nType == 3)
    {
        MissileData_14010FEA0* pData = pUnit->pMissileData;
        if (pData && pData->bHasTarget)
            return pData->aTarget;
    }
    return nullptr;
}

inline ClassRecord_14010FEA0* GetRecord(unsigned char nSlot, int nId) { return (ClassRecord_14010FEA0*)sub_00000001400C5F30(nSlot, nId); }
// 0x000000014010FEA0
void sub_000000014010FEA0(Unit_1400EE480* pUnit)
{
    unsigned char nSlot;
    int nClassId;
    if (!pUnit)
    {
        nSlot = 0;
        nClassId = -1;
    }
    else
    {
        nSlot = pUnit->nSlot;
        nClassId = pUnit->nClassId;
    }
    ClassRecord_14010FEA0* pRecord = (ClassRecord_14010FEA0*)sub_00000001400C5F30(nSlot, nClassId);
    if (pRecord->nHook >= 0)
    {
        void* pHook = sub_000000014011C0A0((Unit_1400EE480*)((Owner_14011C0A0*)pUnit), pRecord->nHook);
        if (pHook)
            sub_00000001400EE480(pHook, pUnit, 0);
    }

    D2_ASSERT(pUnit);
    pRecord = GetRecord(pUnit->nSlot, pUnit->nClassId);
    if (pRecord && pRecord->nSound >= 0 && !sub_000000014011C0A0((Unit_1400EE480*)((Owner_14011C0A0*)pUnit), pRecord->nSound))
        sub_00000001400F0180(pRecord->nSound, pUnit, nullptr, GetTarget_14010FEA0(pUnit) ? 3 : 0, false);

    sub_0000000140087B30_State* pA8 = pUnit->pA8;
    pUnit->pA8 = 0;
    if (pA8)
        sub_0000000140087B30(pA8);

    const int nType = pUnit->nType;
    if (pUnit->nFlags124 & 0x200000) CUNIT_RemoveServerSideUnit(pUnit->dwUnitId, nType); else { for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: an empty loop, no code; keeps the read of the id in each branch
    CLIENT_RemoveUnit(pUnit->dwUnitId, nType); }
}
