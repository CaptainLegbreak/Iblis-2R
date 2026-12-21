#include "D2Assert.h"

struct Unit
{
    int type;
    int classId;
};

struct Game
{
    unsigned char _unk0x00[0x106];
    unsigned char tableIndex;
};

struct Record_14025BCE0
{
    unsigned char _unk0x00[0x98];
    short wField98;
    unsigned char _unk0x9A[0x16];
    int nFieldB0;
};

struct D2DataTablesStrc
{
    unsigned char _unk0x00[0x2D0];
    int nFlagCount;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_00000001402C1D60(unsigned char nVersion, Unit* pUnit1, Unit* pUnit2, int nCalc);   // 0x00000001402C1D60
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

static inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x00000001403C63E0
bool sub_00000001403C63E0(Game* pGame, Unit* pUnit1, Unit* pUnit2)
{
    int nClassId = -1;
    if (pUnit2)
        nClassId = pUnit2->classId;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->tableIndex, nClassId);
    if (!pRecord)
        return false;

    short nId = pRecord->wField98;
    if (nId <= 0)
        return false;

    unsigned char nVersion = pGame->tableIndex;
    if (nId >= DATATBLS_GetDataTables(nVersion)->nFlagCount)
        return false;

    if (sub_00000001402C1D60(nVersion, pUnit1, pUnit2, pRecord->nFieldB0) <= 0)
        return false;

    return true;
}
