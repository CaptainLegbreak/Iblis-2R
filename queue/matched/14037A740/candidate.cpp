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

struct Record_140214DE0
{
    unsigned char _unk0x00[0x98];
    short wField98;
    unsigned char _unk0x9A[0x16];
    int nFieldB0;
};

struct D2DataTablesStrc
{
    unsigned char _unk0x00[0x298];
    int nFlagCount;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int sub_000000014028D990(unsigned char nVersion, Unit* pUnit1, Unit* pUnit2, int nCalc);   // 0x000000014028D990
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

static inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x000000014037A740
bool sub_000000014037A740(Game* pGame, Unit* pUnit1, Unit* pUnit2)
{
    int nClassId = -1;
    if (pUnit2)
        nClassId = pUnit2->classId;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pGame->tableIndex, nClassId);
    if (!pRecord)
        return false;

    short nId = pRecord->wField98;
    if (nId <= 0)
        return false;

    unsigned char nVersion = pGame->tableIndex;
    if (nId >= DATATBLS_GetDataTables(nVersion)->nFlagCount)
        return false;

    if (sub_000000014028D990(nVersion, pUnit1, pUnit2, pRecord->nFieldB0) <= 0)
        return false;

    return true;
}
