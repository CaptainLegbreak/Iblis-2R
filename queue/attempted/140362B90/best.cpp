#include "D2Assert.h"
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0

struct Tables_140362B90
{
    char _unk0x000[0x2D0];
    int nCount;                             // 0x2D0
};

struct StatList
{
    char _unk0x000[0x1C];
    int nState;                             // 0x01C
    char _unk0x020[0xB3C - 0x20];
    unsigned int dwFlags;                   // 0xB3C
};
struct StatRecord;

struct D2UnitStrc
{
    int nType;                              // 0x000
    char _unk0x004[0x88 - 0x4];
    StatList* stats;                        // 0x088
    char _unk0x090[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};

struct D2StatChangeEventStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nValue;                             // 0x0C
};

StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*); // 0x000000014020BB70
void sub_000000014020E2F0(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E2F0
char* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x000000014006E4A0
// iblis: differs the payload it passes on is the caller's own event value; here a stat-change event, a bool in other callers
int sub_000000014041A510(D2UnitStrc* pUnit);   // 0x000000014041A510

inline Tables_140362B90* GetTables_140362B90(D2UnitStrc* pUnit)
{
    unsigned char nSlot = pUnit->tableIndex;
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    return (Tables_140362B90*)g_0000000141D259C0[nSlot].pDataTables;
}

inline int GetStat_140362B90(D2UnitStrc* pUnit, int nStat)
{
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, 0x80000, pRecord);
}

// Spends nAmount of a player's stat 8 (mana): false when the player has less; a gain (negative amount) is announced.
// Players in the state the newer tables flag go through 0x14041A510 instead.
// 0x0000000140362B90
int sub_0000000140362B90(D2UnitStrc* pUnit, int nAmount)
{
    if (!pUnit || pUnit->nType != 0)
        return 1;

    if (GetTables_140362B90(pUnit)->nCount > 0x72)
    {
        StatList* pData = pUnit->stats;
        if (pData && pData->nState < 0 && (pData->dwFlags & 0x40000))
            return sub_000000014041A510(pUnit);
    }

    if (GetStat_140362B90(pUnit, 8) < nAmount)
        return 0;

    int nDelta = -nAmount;
    if (nDelta)
    {
        sub_000000014020E2F0(pUnit->tableIndex, pUnit->stats, 8, nDelta, 0);
        if (nDelta > 0)
        {
            D2StatChangeEventStrc tEvent = { pUnit, 8, nDelta };
            sub_000000014006E4A0(sub_0000000140244490() + 0x5C8, &tEvent);
        }
    }
    return 1;
}
