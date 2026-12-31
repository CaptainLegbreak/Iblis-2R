#include "D2Assert.h"
struct Unit
{
    int type;
    char pad[0x1b9];
    unsigned char version;
};
struct Tables_140255B30
{
    char pad[0x298];
    int count;
    char pad2d4[0x9c];
    const char* normal;
    const char* monster;
};
struct D2DataTablesSlotStrc
{
    Tables_140255B30* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs typed view of count at 0x298 and the bit arrays at 0x338 and 0x340.
extern int g_dwBitMasks[32]; // 0x0000000141578EC0
// 0x0000000140255B30
unsigned sub_0000000140255B30(Unit* unit, int index)
{
    if (index < 0)
        return 0;
    D2_ASSERT(unit && unit->version >= 1 && unit->version <= 3);
    auto tables = g_aDataTables[unit->version].pDataTables;
    if (index >= tables->count)
        return 0;
    auto bit = static_cast<unsigned long long>(index) & 31;
    const auto& offset = (static_cast<unsigned long long>(index) >> 5) * sizeof(unsigned);
    auto mask = g_dwBitMasks[bit];
    if (unit->type == 1)
        return *reinterpret_cast<const unsigned*>(tables->monster + offset) & mask;
    return *reinterpret_cast<const unsigned*>(tables->normal + offset) & mask;
}
