#include <cstdint>

struct Object_1401B5340
{
    char unk0x000[0x1BD];
    unsigned char nType;                    // 0x1BD
};

struct Record_14024BD10
{
    char unk0x000[0x240];
    int nBase;                              // 0x240
    int nPerLevel;                          // 0x244
    int nCalc;                              // 0x248
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nValue, int nId, int nArg);   // 0x000000014028D240

// Value for a level: through the record's calc when it has one, else base + (level - 1) * per-level; 0 below level 1.
struct D2UnitStrc;

// 0x000000014024BD10
int SKILLS_GetToHitFactor(D2UnitStrc* pUnitArg, int nId, int nLevel)
{
    Object_1401B5340* pUnit = (Object_1401B5340*)pUnitArg;
    unsigned char nVersion;
    if (!pUnit)
        nVersion = 0;
    else
        nVersion = pUnit->nType;
    Record_14024BD10* pRecord = (Record_14024BD10*)((void*)sub_0000000140067390(nVersion, nId));
    if (!pRecord || nLevel <= 0)
        return 0;
    if (pRecord->nCalc != -1)
        return sub_000000014028D240(nVersion, pUnit, pRecord->nCalc, nId, nLevel);
    return pRecord->nBase + (nLevel - 1) * pRecord->nPerLevel;
}
