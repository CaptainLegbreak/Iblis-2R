#include "D2Assert.h"


// Ends a missile's client side: plays its class's end hook, plays the class's end sound unless that skill already runs
// on it (looped when it rides a live target), resets its pending state, then frees it by id.
struct sub_0000000140098180_State;

struct ClassRecord_140131390
{
    char _unk0x00[0x32];
    short nHook;                                    // 0x32
    char _unk0x34[0x36 - 0x34];
    short nSound;                                   // 0x36
};

struct MissileData_140131390
{
    char _unk0x00[0x50];
    char aTarget[0x08];                             // 0x50
    bool bHasTarget;                                // 0x58
};

struct Unit_14010D840
{
    int nType;                                      // 0x000
    int nClassId;                                   // 0x004
    unsigned int dwUnitId;                          // 0x008
    char _unk0x00C[0x10 - 0x0C];
    MissileData_140131390* pMissileData;            // 0x010
    char _unk0x018[0xA8 - 0x18];
    sub_0000000140098180_State* pPending;           // 0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int dwFlags;                           // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nSlot;                            // 0x1BD
};

typedef unsigned char uint8_t;

struct Record_1400DD730
{
    char aData[0x1CC];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1158];
    Record_1400DD730* pRecords_1158;                    // 0x1158
    unsigned long long nRecords_1160;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x00000001400DD730
static __declspec(noinline) Record_1400DD730* sub_00000001400DD730(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_1160)
            return &pDataTables->pRecords_1158[nId];
    }
    return nullptr;
}

struct Item_1401414C0;
struct Owner_1401414C0;
Item_1401414C0* sub_00000001401414C0(Unit_14010D840* pOwner, int nIndex);   // 0x00000001401414C0
void sub_000000014010D840(void* pKey, Unit_14010D840* pUnit, int bForce);   // 0x000000014010D840
void sub_000000014010F530(int nSoundId, void* pUnit, void* p3, int nFlags, bool b5);   // 0x000000014010F530
// iblis: differs the fourth argument is a 32-bit flag here (sbb r9d / and r9d,3), not a pointer
void sub_0000000140098180(sub_0000000140098180_State* pState);   // 0x0000000140098180
void sub_000000014006EEE0(int, int);   // 0x000000014006EEE0
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs the type is passed as the whole dword here (mov edx, dword), not a zero-extended byte

inline void* GetTarget_140131390(Unit_14010D840* pUnit)
{
    if (pUnit->nType == 3)
    {
        MissileData_140131390* pData = pUnit->pMissileData;
        if (pData && pData->bHasTarget)
            return pData->aTarget;
    }
    return nullptr;
}

inline ClassRecord_140131390* GetRecord(unsigned char nSlot, int nId) { return (ClassRecord_140131390*)sub_00000001400DD730(nSlot, nId); }
// 0x0000000140131390
void sub_0000000140131390(Unit_14010D840* pUnit)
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
    ClassRecord_140131390* pRecord = (ClassRecord_140131390*)sub_00000001400DD730(nSlot, nClassId);
    if (pRecord->nHook >= 0)
    {
        void* pHook = sub_00000001401414C0((Unit_14010D840*)((Owner_1401414C0*)pUnit), pRecord->nHook);
        if (pHook)
            sub_000000014010D840(pHook, pUnit, 0);
    }

    D2_ASSERT(pUnit);
    pRecord = GetRecord(pUnit->nSlot, pUnit->nClassId);
    if (pRecord && pRecord->nSound >= 0 && !sub_00000001401414C0((Unit_14010D840*)((Owner_1401414C0*)pUnit), pRecord->nSound))
        sub_000000014010F530(pRecord->nSound, pUnit, nullptr, GetTarget_140131390(pUnit) ? 3 : 0, false);

    sub_0000000140098180_State* pPending = pUnit->pPending;
    pUnit->pPending = 0;
    if (pPending)
        sub_0000000140098180(pPending);

    if (pUnit->dwFlags & 0x200000)
        sub_000000014006EEE0(pUnit->dwUnitId, pUnit->nType);
    else
        sub_000000014006EE70(pUnit->dwUnitId, pUnit->nType);
}
