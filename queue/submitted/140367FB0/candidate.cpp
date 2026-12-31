#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x1B9];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_1401B7560
{
    char unk0x00[0x24];
    unsigned char nFlags[4];                // 0x24
    unsigned int dwFlags28;                 // 0x28
};
struct D2DataTablesStrc
{
    char unk0x00[0x11B8];
    int nSkillCount;              // 0x11B8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390

inline int GetSkillCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nSkillCount;
}

__forceinline Record_1401B7560* GetSkillsTxt(int nVersion, int nSkill)
{
    if (nSkill < 0 || nSkill >= GetSkillCount(nVersion))
        return nullptr;
    return sub_0000000140067390(nVersion, nSkill);
}

// Whether a skill can sit on the mouse button asked about; anyone but a player may use any.
// 0x0000000140367FB0
int sub_0000000140367FB0(D2UnitStrc* pUnit, int bLeftSkill, int nSkill)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return 1;
    int nVersion = pUnit->nItemsTxtVersion;
    Record_1401B7560* pSkill = GetSkillsTxt(nVersion, nSkill);
    if (!pSkill)
        return 0;
    int bResult = 0;
    switch (bLeftSkill)
    {
    case 0:
        if (pSkill->dwFlags28 & 0x80)
            bResult = 1;
        break;
    default:
        if (pSkill->nFlags[3] & 0x40)
            bResult = 1;
        break;
    }
    return bResult;
}
