#include "D2Assert.h"
#include "D2R/SkillLevel.h"
struct D2UnitStrc;
struct Object_1401B5340;
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    int id;                                 // 0x008
    char pad00C[0x1B1];
    unsigned char nVersion;                 // 0x1BD
};
struct D2SkillStrc
{
    char pad00[0x40];
    int nLevel;                             // 0x40
    char pad44[8];
    int nOwnerGUID;                         // 0x4C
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
struct Slot_1400C1C10
{
    char pad00[0x8C];
    int nSkillId;                           // 0x8C, at +0xD4C of the first one
    int nSkillGuid;                         // 0x90
    char pad94[0x24];
};
struct Range_1400C1C10
{
    char pad00[8];
    float fRange;                           // 0x08
    char pad0C[4];
    bool bByLevel;                          // 0x10
    char pad11[3];
    int nMaxLevel;                          // 0x14
    char pad18[0x60];
};
struct Registry_1400BD800
{
    char pad0000[0xCC0];
    Slot_1400C1C10 aSlots[8];               // 0x0CC0
    char pad1280[0x390];
    Range_1400C1C10* pRanges;               // 0x1610
};
struct Record_1401B7560;
struct SkillRecord_1400C1C10
{
    char pad00[0x84];
    int nAuraRangeCalc;                     // 0x84
};
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
void* sub_0000000140248AB0(Unit* pUnit, int nSkillId, int nGuid);   // 0x0000000140248AB0
int sub_000000014024B130(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240

inline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline unsigned int GetPlayerSlot(const Unit* pPlayer)
{
    if (pPlayer && pPlayer->dwUnitType == 0)
    {
        for (unsigned int i = 0; i < 8; ++i)
        {
            if (g_0000000141C79000[i] == pPlayer->id)
                return i;
        }
    }
    return 0xFFFFFFFF;
}
inline int GetSkillLevel(Unit* pUnit, D2SkillStrc* pSkill)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nLevel;
    if (pSkill->nOwnerGUID == -1)
        nLevel += sub_000000014024B130(reinterpret_cast<D2UnitStrc*>(pUnit), pSkill, 0);
    return SKILLS_CapSkillLevel(nLevel, GetDataTables(pUnit->nVersion));
}

// The range at which the skill that a player's controller holds finds its targets.
// 0x00000001400C1C10
float sub_00000001400C1C10(Registry_1400BD800* pRegistry, Unit* pUnit, unsigned char bUncapped)
{
    const Slot_1400C1C10& tSlot = pRegistry->aSlots[GetPlayerSlot(pUnit)];
    float fRange = pRegistry->pRanges[tSlot.nSkillId].fRange;
    if (pRegistry->pRanges[tSlot.nSkillId].bByLevel)
    {
        SkillRecord_1400C1C10* pSkillsTxt = reinterpret_cast<SkillRecord_1400C1C10*>(sub_0000000140067390(!pUnit ? static_cast<unsigned char>(0) : pUnit->nVersion, tSlot.nSkillId));
        if (pSkillsTxt)
        {
            int nLevel = GetSkillLevel(pUnit, static_cast<D2SkillStrc*>(sub_0000000140248AB0(pUnit, tSlot.nSkillId, tSlot.nSkillGuid)));
            if (!bUncapped && pRegistry->pRanges[tSlot.nSkillId].nMaxLevel >= 0 && nLevel > pRegistry->pRanges[tSlot.nSkillId].nMaxLevel)
                nLevel = pRegistry->pRanges[tSlot.nSkillId].nMaxLevel;
            switch (tSlot.nSkillId)
            {
            case 132:
                fRange = static_cast<float>(sub_000000014028D240(!pUnit ? static_cast<unsigned char>(0) : pUnit->nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nAuraRangeCalc, tSlot.nSkillId, nLevel));
                break;
            }
        }
    }
    return fRange;
}
