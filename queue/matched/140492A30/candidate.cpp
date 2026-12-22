struct Unit {
    int type;
    int classId;
};
struct SearchContext {
    unsigned char reserved[32];
    int limit;
};
int UNITS_GetDistanceToOtherUnit(Unit*, void*); // 0x1402CADB0

// 0x140492A30
Unit* sub_0000000140492A30(void*, void* data, Unit* unit, SearchContext* context)
{
    if (!unit || unit->type != 2 || unit->classId != 563)
        return nullptr;
    if (UNITS_GetDistanceToOtherUnit(unit, data) > context->limit)
        return nullptr;
    return unit;
}
