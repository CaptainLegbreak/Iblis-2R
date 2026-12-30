#include "D2Assert.h"
struct Record_1400670E0
{
    char pad00[0x32];
    short nBaseId;                          // 0x32
    char pad34[0x68];
    short aSpikes[4];                       // 0x9C
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
struct D2DataTablesStrc
{
    char unk0x00[0xF60];
    int nMonStatsTxtRecordCount;            // 0xF60
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern unsigned char g_0000000141C79044;   // 0x0000000141C79044
// iblis: differs the difficulty is an index here
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char pad00C[0x120];
    int dwOwnerGUID;                            // 0x12C
    char pad130[0x8D];
    unsigned char tableIndex;               // 0x1BD
};
D2UnitStrc* sub_0000000140111270(D2UnitStrc*, int, int, int, int, int, int, int, int);   // 0x0000000140111270

struct D2SeedStrc
{
    unsigned int nLowSeed;                     // 0x00
    unsigned int nHighSeed;                    // 0x04
    int n08;                                // 0x08
};
inline unsigned int Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + (unsigned long long)pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&lSeed + 4);
    pSeed->nLowSeed = *(unsigned int*)((char*)&lSeed + 0);
    return pSeed->nLowSeed;
}
inline unsigned int Random(D2SeedStrc* pSeed, int nMax) { return Roll(pSeed) & (nMax - 1); }
inline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline unsigned char GetVersion(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->tableIndex; }
inline int GetUnitType(D2UnitStrc* pUnit) { return pUnit->dwUnitType; }
inline int GetBaseId(D2UnitStrc* pUnit)
{
    if (!pUnit || GetUnitType(pUnit) != 1)
        return -1;
    int nId = pUnit->dwClassId;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->tableIndex, nId);
    if (pRecord)
        nId = pRecord->nBaseId;
    return nId;
}
inline short CheckId(unsigned char nVersion, int nId)
{
    if (nId < 0 || nId >= GetTables(nVersion)->nMonStatsTxtRecordCount)
        return -1;
    return (short)nId;
}
inline int GetCastId(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwOwnerGUID : -1; }

// Shoots the quills of a dying quill rat, each at a corner around the place, the same ones for the same rat.
// 0x00000001400B81A0
void sub_00000001400B81A0(D2UnitStrc* pUnit, int nMissile, int nX, int nY)
{
    D2UnitStrc*& rUnit = pUnit;
    const unsigned char nVersion = GetVersion(rUnit);
    if (CheckId(nVersion, GetBaseId(rUnit)) == 63)
    {
        Record_1400670E0* pRecord = sub_00000001400670E0(nVersion, (short)rUnit->dwClassId);
        if (!pRecord)
            return;
        const unsigned char nDifficulty = g_0000000141C79044;
        int nShiftX = 5;
        int nShiftY = 5;
        D2SeedStrc tSeed;
        tSeed.nLowSeed = 0x53454953;
        tSeed.nHighSeed = rUnit->dwUnitId;
        for (int i = pRecord->aSpikes[nDifficulty]; i > 0; --i)
        {
            if (Random(&tSeed, 2))
                nShiftX = -nShiftX;
            if (Random(&tSeed, 2))
                nShiftY = -nShiftY;
            sub_0000000140111270(rUnit, nMissile, nX + nShiftX, nY + nShiftY, 0, 1, GetCastId(rUnit), 0, 0);
        }
    }
}
