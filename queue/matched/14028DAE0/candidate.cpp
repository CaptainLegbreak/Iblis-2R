#include "D2Assert.h"
// 0x000000014028DAE0  evaluate a skill-description formula for a unit, with the unit's stat 0xC0000 as the level
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    char gap00[0x88];
    StatList* stats;                        // 0x88
    char gap90[0x1BD - 0x90];
    unsigned char tableIndex;         // 0x1BD
};
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
struct Tables { char gap[0x12C0]; const unsigned char* code; unsigned long long count; };
struct D2DataTablesSlotStrc { Tables* tables; void* unused; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
inline Tables* GetTables(unsigned char version) { D2_ASSERT(version >= 1 && version <= 3); return g_aDataTables[version].tables; }
extern const unsigned char g_000000014156FBF0[];   // 0x000000014156FBF0
extern const unsigned char g_00000001416414B8[];   // 0x00000001416414B8
struct sub_14028D200_Data;
struct SkillFormulaContext;
using FormulaCallback = int (*)(void*, unsigned char, sub_14028D200_Data*);
int sub_0000000140762700(unsigned char, const unsigned char*, int, FormulaCallback, const void*, int, SkillFormulaContext*);   // 0x0000000140762700
struct D2UnknownStrc;
D2UnknownStrc* sub_0000000140078600(void* pContext, bool bFlag, D2UnknownStrc* pUnit);   // 0x0000000140078600

struct DescFormulaContext
{
    const void* vptr;
    D2UnitStrc* unit08;
    D2UnitStrc* unit10;
    D2UnitStrc* unit18;
    D2UnitStrc* unit20;
    D2UnitStrc* other28;
    D2UnitStrc* unit30;
    D2UnitStrc* other38;
    int level40;
    bool enabled;
};

static inline int GetLevel_14028DAE0(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        StatList* pStatList = pUnit->stats;
        if (pStatList)
        {
            StatRecord* pRecord = (StatRecord*)sub_00000001400DD5D0(pUnit->tableIndex, 0xC);
            if (pRecord)
                return sub_000000014020BB70(pStatList, 0xC0000, pRecord);
        }
    }
    return 0;
}

// 0x000000014028DAE0
int sub_000000014028DAE0(unsigned char version, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int calc)
{
    Tables* tables = GetTables(version);
    if (calc >= tables->count)
        return 0;
    DescFormulaContext context;
    context.vptr = g_00000001416414B8;
    context.enabled = false;
    context.unit08 = pUnit;
    context.unit18 = pUnit;
    context.other28 = pOther;
    context.unit30 = pUnit;
    context.unit10 = pUnit;
    context.unit20 = pUnit;
    context.other38 = pOther;
    context.level40 = GetLevel_14028DAE0(pUnit);
    return sub_0000000140762700(version, tables->code + calc, int(tables->count - calc), reinterpret_cast<FormulaCallback>(sub_0000000140078600), g_000000014156FBF0, 9, reinterpret_cast<SkillFormulaContext*>(&context));
}
