#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Game_140291B00
{
    char unk0x00[0x1BD];
    uint8_t nVersion;                       // 0x1BD
};

struct Entry_140291B00
{
    char unk0x00[0x38];
    int nValue;                             // 0x38
    char unk0x3C[0x8];
    int nLink;                              // 0x44
};

struct D2DataTablesStrc
{
    char unk0x00[0x1500];
    int* pLimit_1500;                     // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

int sub_0000000140292180(Game_140291B00* pGame, Entry_140291B00* pEntry, int nFlags);   // 0x0000000140292180

// Checks an entry's value, plus the linked bonus when it has no link, against the version's limit.
// 0x0000000140291B00
bool sub_0000000140291B00(Game_140291B00* pGame, Entry_140291B00* pEntry)
{
    if (!pEntry || !pGame)
        return false;

    int nValue = pEntry->nValue;
    if (pEntry->nLink == -1)
        nValue += sub_0000000140292180(pGame, pEntry, 0);

    uint8_t nVersion = pGame->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    int* pLimit = g_aDataTables[nVersion].pDataTables->pLimit_1500;
    int nClamped = nValue > 0 ? nValue : 0;
    if (nClamped >= *pLimit)
        nClamped = *(const volatile int*)pLimit;
    if (nClamped)
        return true;
    return false;
}
