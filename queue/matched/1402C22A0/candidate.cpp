#include "D2Assert.h"
// 0x00000001402C22A0  evaluate a unit formula from the table at 0xDC8, with the unit's stat 0xC0000 as the level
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
struct Tables { char gap[0xDC8]; const unsigned char* code; unsigned long long count; };
struct D2DataTablesSlotStrc { Tables* tables; void* unused; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline Tables* GetTables(unsigned char version) { D2_ASSERT(version >= 1 && version <= 3); return g_aDataTables[version].tables; }
extern const unsigned char g_000000014163D690[];   // 0x000000014163D690
extern const unsigned char g_000000014172C738[];   // 0x000000014172C738
struct sub_1402C15D0_Data;
struct SkillFormulaContext;
using FormulaCallback = int (*)(void*, unsigned char, sub_1402C15D0_Data*);
int sub_00000001407D3640(unsigned char, const unsigned char*, int, FormulaCallback, const void*, int, SkillFormulaContext*);   // 0x00000001407D3640
int sub_0000000140087430();   // 0x0000000140087430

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

static inline int GetLevel_1402C22A0(D2UnitStrc* pUnit)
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

// 0x00000001402C22A0
int sub_00000001402C22A0(unsigned char version, D2UnitStrc* pUnit, unsigned int calc)
{
    Tables* tables = GetTables(version);
    if (calc >= tables->count)
        return 0;
    DescFormulaContext context;
    context.vptr = g_000000014172C738;
    context.enabled = false;
    context.unit08 = pUnit;
    context.unit18 = pUnit;
    context.other28 = pUnit;
    context.unit30 = pUnit;
    context.unit10 = pUnit;
    context.unit20 = pUnit;
    context.other38 = pUnit;
    context.level40 = GetLevel_1402C22A0(pUnit);
    // non-original: the canonical zero stub passed as the evaluator callback, as in 0x1402C1D60
    return sub_00000001407D3640(version, tables->code + calc, int(tables->count - calc), reinterpret_cast<FormulaCallback>(sub_0000000140087430), g_000000014163D690, 9, reinterpret_cast<SkillFormulaContext*>(&context));
}
