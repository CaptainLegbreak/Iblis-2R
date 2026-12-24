#include "D2Assert.h"
// Non-original observed unit/table/state-list prefixes.
struct Unit_14020EC20
{
    char pad[0x1bd];
    unsigned char version;
};
struct D2UnitStrc;
struct Entry_14020EC20
{
    char pad[0x1c];
    int state;
};
struct sub_000000014020D770_Data;
struct D2DataTablesStrc
{
    char pad[0x450];
    short* states;
    unsigned long long nStatesRecordCount;
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];                    // 0x0000000141D259C0
unsigned sub_0000000140255660(D2UnitStrc*, int);                      // 0x0000000140255660
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20*, int);          // 0x000000014020EC20
void sub_000000014020D2B0(unsigned char, void*);                      // 0x000000014020D2B0
struct List;
void STATLIST_FreeStatList(unsigned char p0, List* p1);   // 0x000000014020D610
static __forceinline unsigned char Body_sub_0000000140377370(Unit_14020EC20* unit) {
    unsigned char changed = 0;
    D2_ASSERT(unit && unit->version >= 1 && unit->version <= 3);
    auto table = g_aDataTables[unit->version].pDataTables;
    auto end = table->states + table->nStatesRecordCount;
    for (auto state = table->states; state != end; ++state)
    {
        int id = *state;
        if (sub_0000000140255660((D2UnitStrc*)unit, id))
        {
            auto list = sub_000000014020EC20(unit, id);
            if (list)
            {
                sub_000000014020D2B0(unit->version, list);
                if (list->state >= 0)
                    STATLIST_FreeStatList(unit->version, (List*)((sub_000000014020D770_Data*)list));
                changed = 1;
            }
        }
    }
    return changed;
}
// 0x0000000140377370
unsigned char sub_0000000140377370(Unit_14020EC20* unit)
{ return Body_sub_0000000140377370(unit); }
