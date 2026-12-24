// A monster's value for a frame of one of its modes: the frame's id from its MonStats2 record is looked up in a
// version table; in act 2 the two monsters whose base id is 0 or 170 take it from per-mode override tables instead.
#include "D2Assert.h"
typedef unsigned char uint8_t;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x1B5];
    unsigned char nVersion;                 // 0x1BD
};
struct Level_140320790 { char pad00[0x1f8]; int id; };
struct RoomEx_140320790 { char pad00[0x90]; Level_140320790* level; };
struct D2ActiveRoomStrc { char pad00[0x18]; RoomEx_140320790* roomEx; };

struct Record_1400670E0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
    char unk0x34[0x1FC - 0x34];
};
struct Linked_140067150
{
    char unk0x00[0x15];
    unsigned char nFrames[16];              // 0x15
    unsigned char unk0x25;
    unsigned char nFrameIds[16][12];        // 0x26
    char unk0xE6[0x128 - 0xE6];
};
struct D2DataTablesStrc
{
    char unk0x000[0x218];
    int* pFrameValues;                      // 0x218
    unsigned long long nFrameValues;        // 0x220
    char unk0x228[0xF98 - 0x228];
    unsigned long long nRecords_F98;        // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern const int* g_000000014156FE70[16];   // 0x000000014156FE70
extern const int* g_000000014156FEF0[16];   // 0x000000014156FEF0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

Linked_140067150* sub_0000000140067150(uint8_t nVersion, int nIndex);   // 0x0000000140067150
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char ActNo(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520

__forceinline int GetFrameValue_1402965B0(uint8_t nVersion, unsigned char nId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nId < pDataTables->nFrameValues)
        return pDataTables->pFrameValues[nId];
    return 0;
}

// 0x00000001402965B0
int sub_00000001402965B0(D2UnitStrc* pUnit, unsigned int nMode, unsigned int nFrame)
{
    if (!pUnit || pUnit->dwUnitType != 1 || nMode >= 16)
        return 0;
    Linked_140067150* pMonStats2 = sub_0000000140067150(pUnit->nVersion, pUnit->dwClassId);
    if (!pMonStats2 || pMonStats2->nFrames[nMode] <= nFrame)
        return 0;
    int nValue = GetFrameValue_1402965B0(pUnit->nVersion, pMonStats2->nFrameIds[nMode][nFrame]);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom && ActNo(pUnit->nVersion, pRoom->roomEx->level->id) == 1 && pUnit->dwUnitType == 1)
    {
        int nBaseId = pUnit->dwClassId;
        Record_1400670E0* pMonStats = sub_00000001400670E0(pUnit->nVersion, nBaseId);
        if (pMonStats)
            nBaseId = pMonStats->nBaseId;
        if (nBaseId >= 0 && nBaseId < (int)DATATBLS_GetDataTables(pUnit->nVersion)->nRecords_F98)
        {
            const int* pOverride = nullptr;
            if ((short)nBaseId == 0)
                pOverride = g_000000014156FE70[nMode];
            else if ((short)nBaseId == 170)
                pOverride = g_000000014156FEF0[nMode];
            if (pOverride)
                nValue = pOverride[nFrame];
        }
    }
    return nValue;
}
