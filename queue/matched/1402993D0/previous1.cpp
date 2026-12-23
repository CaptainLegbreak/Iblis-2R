#include "D2Assert.h"
struct Unit_1402993D0
{
    int type, id;
    char pad8[0x1b5];
    unsigned char tableIndex;
};
struct Record_14006CAE0
{
    char pad[0x86];
    unsigned char size;
    char tail[0x1fc - 0x87];
};
struct Tables
{
    char pad[0xf90];
    Record_14006CAE0* records;
    unsigned long long count;
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed monster-record table atF90/F98.
struct Size
{
    int x, y;
};
extern Size g_sizes[4]; // 0x0000000141728C00
inline unsigned SizeIndex(unsigned char tableIndex, int id)
{
    D2_ASSERT(tableIndex >= 1 && tableIndex <= 3);
    if (id >= 0)
    {
        auto table = g_aDataTables[tableIndex].pDataTables;
        if ((unsigned long long)id < table->count)
        {
            unsigned size = table->records[id].size;
            D2_ASSERT(size < 4);
            return size;
        }
    }
    return 0;
}
// 0x00000001402993D0
void sub_00000001402993D0(Unit_1402993D0* u, int* x, int* y)
{
    D2_ASSERT(u && u->type == 1);
    const auto id = u->id;
    // non-original: a lambda around the code; the original probably inlined a helper here
    [&]() -> void
    {
    const auto tableIndex = u->tableIndex;
    auto size = SizeIndex(tableIndex, id);
    *x = g_sizes[size].x;
    *y = g_sizes[size].y;
    }();
}
