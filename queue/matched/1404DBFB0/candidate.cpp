#include "D2Assert.h"
struct Unit { unsigned type; unsigned classId; char pad08[0x60]; unsigned short w68; };
void sub_000000014024CFD0(Unit*, int*, int*, int*); // 0x000000014024CFD0
// iblis: differs same unit/type/class/mode out-parameter prototype; this unit names its own unit struct
int sub_00000001404DBE70(Unit* unit, unsigned type, unsigned shownType, int mode); // 0x00000001404DBE70
int sub_00000001404DC070(Unit* unit, unsigned type, unsigned classId, int value, unsigned short w68, void* data, int extra); // 0x00000001404DC070

// Resolves the unit's displayed type, class and mode, then hands them on with the extra arguments.
// 0x00000001404DBFB0
int sub_00000001404DBFB0(Unit* unit, void* data, int extra, int mode)
{
    unsigned originalType;
    unsigned id;
    if (!unit)
    {
        originalType = 6;
        id = 0xFFFFFFFF;
    }
    else
    {
        originalType = unit->type;
        id = unit->classId;
    }
    unsigned type = originalType;
    unsigned classId = id;
    sub_000000014024CFD0(unit, (int*)&type, (int*)&classId, &mode);
    int value = sub_00000001404DBE70(unit, originalType, type, mode);
    D2_ASSERT(unit);
    return sub_00000001404DC070(unit, type, classId, value, unit->w68, data, extra);
}
