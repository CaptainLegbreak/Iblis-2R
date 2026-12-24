#include "D2Assert.h"
struct Unit_1403C5820
{
    int type;
    unsigned id;
    char pad8[0x1b5];
    unsigned char tableIndex;
};
struct Record_140214DE0
{
    char pad[0x80];
    int normal, unique, exceptional, elite;
    char tail[0x1c0 - 0x90];
};
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned); // 0x0000000140214DE0
// Actual verified26E470 item-code getter body, inlined here.
__forceinline int Code(Unit_1403C5820* u)
{
    D2_ASSERT(u);
    D2_ASSERT(u->type == 4);
    auto record = sub_0000000140214DE0(u->tableIndex, u->id);
    if (!record)
        return 0;
    return record->normal;
}
// 0x00000001403C5820
int sub_00000001403C5820(Unit_1403C5820* unit, unsigned int mode)
{
    if (!unit)
        return -1;
    auto id = unit->id;
    auto record = sub_0000000140214DE0(unit->tableIndex, id);
    if (!record)
        return -1;
    auto code = Code(unit);
    switch (mode)
    {
    case 0:
        if (record->unique && code == record->unique)
            return id;
        if (code == record->normal)
            return id;
        break;
    case 1:
        if (code == record->exceptional)
            return id;
        break;
    case 2:
        if (code == record->elite)
            return id;
        break;
    }
    return -1;
}
