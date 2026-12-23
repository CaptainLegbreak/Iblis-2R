#include <cstdint>

struct Object_1402019A0
{
    char unk0x000[0x1BD];
    unsigned char nType;                    // 0x1BD
};

struct Record_140292CD0
{
    char unk0x000[0x240];
    int nBase;                              // 0x240
    int nPerLevel;                          // 0x244
    int nCalc;                              // 0x248
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nValue, int nId, int nArg);   // 0x00000001402C1610

// Value for a level: through the record's calc when it has one, else base + (level - 1) * per-level; 0 below level 1.
struct D2UnitStrc;

// 0x0000000140292CD0
int SKILLS_GetToHitFactor(D2UnitStrc* pUnitArg, int nId, int nLevel)
{
    Object_1402019A0* pUnit = (Object_1402019A0*)pUnitArg;
    unsigned char nVersion;
    if (!pUnit)
        nVersion = 0;
    else
        nVersion = pUnit->nType;
    Record_140292CD0* pRecord = (Record_140292CD0*)((void*)sub_000000014006CD90(nVersion, nId));
    if (!pRecord || nLevel <= 0)
        return 0;
    if (pRecord->nCalc != -1)
        return sub_00000001402C1610(nVersion, pUnit, pRecord->nCalc, nId, nLevel);
    return pRecord->nBase + (nLevel - 1) * pRecord->nPerLevel;
}
