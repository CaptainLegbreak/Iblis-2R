#include "D2Assert.h"
// 0x00000001402C20E0  evaluate a skill-description formula for a unit, with the unit's stat 0xC0000 as the level
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    char gap00[0x88];
    StatList* stats;                        // 0x88
    char gap90[0x1BD - 0x90];
    unsigned char tableIndex;         // 0x1BD
};
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
struct Tables { char gap[0x1C0]; const unsigned char* code; unsigned long long count; };
struct D2DataTablesSlotStrc { Tables* tables; void* unused; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline Tables* GetTables(unsigned char version) { D2_ASSERT(version >= 1 && version <= 3); return g_aDataTables[version].tables; }
extern const unsigned char g_000000014163D690[];   // 0x000000014163D690
extern const unsigned char g_000000014172C730[];   // 0x000000014172C730
struct sub_1402C15D0_Data;
struct SkillFormulaContext;
using FormulaCallback = int (*)(void*, unsigned char, sub_1402C15D0_Data*);
int sub_00000001407D3640(unsigned char, const unsigned char*, int, FormulaCallback, const void*, int, SkillFormulaContext*);   // 0x00000001407D3640
struct D2UnknownStrc;
D2UnknownStrc* sub_00000001402C20C0(void* pContext, bool bFlag, D2UnknownStrc* pUnit);   // 0x00000001402C20C0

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

static inline int GetLevel_1402C20E0(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        StatList* pStatList = pUnit->stats;
        if (pStatList)
        {
            StatRecord* pRecord = (StatRecord*)sub_00000001400F94C0(pUnit->tableIndex, 0xC);
            if (pRecord)
                return sub_0000000140250F10(pStatList, 0xC0000, pRecord);
        }
    }
    return 0;
}

// 0x00000001402C20E0
int sub_00000001402C20E0(unsigned char version, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int calc)
{
    Tables* tables = GetTables(version);
    if (calc >= tables->count)
        return 0;
    DescFormulaContext context;
    context.vptr = g_000000014172C730;
    context.enabled = false;
    context.unit08 = pUnit;
    context.unit18 = pUnit;
    context.other28 = pOther;
    context.unit30 = pUnit;
    context.unit10 = pUnit;
    context.unit20 = pUnit;
    context.other38 = pOther;
    context.level40 = GetLevel_1402C20E0(pUnit);
    return sub_00000001407D3640(version, tables->code + calc, int(tables->count - calc), reinterpret_cast<FormulaCallback>(sub_00000001402C20C0), g_000000014163D690, 9, reinterpret_cast<SkillFormulaContext*>(&context));
}
