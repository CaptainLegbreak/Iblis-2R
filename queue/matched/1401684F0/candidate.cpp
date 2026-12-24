#include "D2Assert.h"

struct Unit;
Unit* sub_000000014006B290(int);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

// The player unit as this file reads it: only its data version.
struct PlayerUnit_1401684F0
{
    char aUnknown000[0x1BD];
    unsigned char nDataVersion;         // 0x1BD
};
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// A 0xC8-byte record: a default value and four per-slot values.
struct Record_1401684F0
{
    char aUnknown000[0x10];
    unsigned short nDefault;            // 0x10
    char aUnknown012[0xAE];
    unsigned short aSlots[4];           // 0xC0
};

// The data tables as this file reads them: only this record table.
struct Tables_1401684F0
{
    char aUnknown000[0x12D8];
    Record_1401684F0* pRecords;         // 0x12F8
    unsigned long long nRecords;        // 0x1300
};

// The data version in use: the player's when there is a player, else the default.
inline unsigned char GetDataVersion_1401684F0()
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        PlayerUnit_1401684F0* pPlayer = (PlayerUnit_1401684F0*)sub_000000014006B290(g_PlayerIndex);
        return pPlayer ? pPlayer->nDataVersion : 0;
    }
    return g_0000000141C78ABF;
}

inline Record_1401684F0* GetRecord_1401684F0(unsigned char nVersion, int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    Tables_1401684F0* pTables = (Tables_1401684F0*)g_aDataTables[nVersion].pDataTables;
    if (nIndex >= 0 && (unsigned long long)nIndex < pTables->nRecords)
        return &pTables->pRecords[nIndex];
    return nullptr;
}

// The record's value for a slot (1 to 4); the default when the slot is out of range, unset or 0x1506.
// 0x00000001401684F0
unsigned short sub_00000001401684F0(void* pUnused, int nIndex, int nSlot)
{
    Record_1401684F0* pRecord = GetRecord_1401684F0(GetDataVersion_1401684F0(), nIndex);
    if (!pRecord)
        return 0;
    if (nSlot >= 1 && nSlot <= 4)
    {
        unsigned short nValue = pRecord->aSlots[nSlot - 1];
        if (nValue && nValue != 0x1506)
            return nValue;
    }
    return pRecord->nDefault;
}
