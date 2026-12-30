#include "D2Assert.h"
#include "D2R/SkillLevel.h"
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
struct D2SkillStrc
{
    void* pSkillsTxt;                       // 0x00
    char pad08[0x38];
    int nLevel;                             // 0x40
    char pad44[8];
    int nOwnerGUID;                         // 0x4C
};
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    unsigned int id;                        // 0x008
    char pad00C[0x1B1];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char aPad0000[0x14E0];
    const void* pLimit_1500;                // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record_1401B7560;
struct SkillRecord_1400C1DE0
{
    char pad00[0x84];
    int nAuraRangeCalc;                     // 0x84
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
void* sub_0000000140248AB0(Unit* pUnit, int nSkill, int nOwner);   // 0x0000000140248AB0
struct Object_1401B5340;
struct Game_14024AAB0;
struct Entry_14024AAB0;
int SKILLS_GetBonusSkillLevel(Game_14024AAB0* pUnit, Entry_14024AAB0* pSkill, int nFlags);   // 0x000000014024B130
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
struct Player_1400D51E0
{
    char pad00[0x24];
    int nSkill;                             // 0x24
    int nOwner;                             // 0x28
    char pad2C[0x1C];
    int nStart;                             // 0x48
    int nState;                             // 0x4C
    char pad50[0x68];
};
struct Skill_1400D51E0
{
    char pad00[0x24];
    int nDelay;                             // 0x24
    float fRange;                           // 0x28
    char pad2C[4];
    bool bRangeOfSkill;                     // 0x30
    char pad31[0x47];
};
struct Registry_1400BD800
{
    char pad0000[0xD28];
    Player_1400D51E0 tSlots[8];           // 0x0D28
    char pad12E8[0x328];
    Skill_1400D51E0* pTable;               // 0x1610
};
inline unsigned int GetPlayerIndex(Unit* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
    {
        const unsigned int nId = pUnit->id;
        for (unsigned int i = 0; i < 8; ++i)
        {
            if (g_0000000141C79000[i] == nId)
                return i;
        }
    }
    return 0xFFFFFFFF;
}
inline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int GetSkillLevel(Unit* pUnit, D2SkillStrc* pSkill)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nLevel;
    if (pSkill->nOwnerGUID == -1)
        nLevel += SKILLS_GetBonusSkillLevel(reinterpret_cast<Game_14024AAB0*>(pUnit), reinterpret_cast<Entry_14024AAB0*>(pSkill), 0);
    return SKILLS_CapSkillLevel(nLevel, GetDataTables(pUnit->nVersion));
}

// How far the skill that a player aims with reaches: from its record, or for the skill 132 from its range formula.
// 0x00000001400C1DE0
float sub_00000001400C1DE0(Registry_1400BD800* pRegistry, Unit* pUnit)
{
    const unsigned int nPlayer = GetPlayerIndex(pUnit);
    Player_1400D51E0& tPlayer = pRegistry->tSlots[nPlayer];
    float fRange = pRegistry->pTable[tPlayer.nSkill].fRange;
    if (pRegistry->pTable[tPlayer.nSkill].bRangeOfSkill)
    {
        const int nSkill = tPlayer.nSkill;
        SkillRecord_1400C1DE0* pRecord = reinterpret_cast<SkillRecord_1400C1DE0*>(sub_0000000140067390(!pUnit ? (unsigned char)0 : pUnit->nVersion, nSkill));
        if (pRecord)
        {
            D2SkillStrc* pSkill = reinterpret_cast<D2SkillStrc*>(sub_0000000140248AB0(pUnit, tPlayer.nSkill, tPlayer.nOwner));
            const int nLevel = GetSkillLevel(pUnit, pSkill);
            switch (tPlayer.nSkill)
            {
            case 132:
                fRange = static_cast<float>(sub_000000014028D240(!pUnit ? (unsigned char)0 : pUnit->nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pRecord->nAuraRangeCalc, tPlayer.nSkill, nLevel));
                break;
            }
        }
    }
    return fRange;
}
