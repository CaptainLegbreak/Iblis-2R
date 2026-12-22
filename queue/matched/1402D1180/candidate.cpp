// Supported full source: Codex D2Common/ITEMS/ItemMods.cpp1742 ITEMMODS_AddPropertyToItemStatList.
// Current eleven-slot ABI corroborated by exact Prop17/2D22D0 callers; slot2 is retained but semantic identity unknown.
// The Codex reconstruction's explicitly non-original empty debug loop is omitted; no deadcode is introduced.
#include "D2Assert.h"
struct Unit;
struct Property;
struct StatList;
struct StatRecord;
// Non-original read-only prefix view of the real stat-cost record, nValShift at14.
struct Record_1400F94C0
{
    char prefix[0x14];
    unsigned char nValShift;
};
Record_1400F94C0* GetStatRecord(unsigned char, int);                           // 0x00000001400F94C0
StatList* ITEMMODS_GetOrCreateStatList(Unit*, Unit*, int, int);                // 0x00000001402CD720
int STATLIST_SetStatValue(unsigned char, StatList*, int, int, unsigned short); // 0x0000000140254220
void STATLIST_AddStat(unsigned char, StatList*, int, int, unsigned short);     // 0x0000000140254130
int BaseStat(StatList*, int, StatRecord*);                                  // 0x0000000140250EA0
inline int STATLIST_GetStatValue(unsigned char version, StatList* list, int stat, unsigned short layer)
{
    auto record = GetStatRecord(version, stat);
    if (!record)
        return 0;
    return BaseStat(list, (stat << 16) + layer, reinterpret_cast<StatRecord*>(record));
}
// 0x00000001402D1180
int ITEMMODS_AddPropertyToItemStatList(unsigned char version, void* reserved, Unit* unit, Unit* item, const Property* property, int set, unsigned short stat, unsigned short layer, int value, int state, int flags)
{
    unsigned char k_version = version;
    if (!property)
        return 0;
    if (!value)
        return 0;
    D2_ASSERT(k_version != 0);
    auto record = GetStatRecord(k_version, static_cast<short>(stat));
    if (!record)
        return 0;
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> int
    {
    auto list = ITEMMODS_GetOrCreateStatList(unit, item, state, flags);
    if (!list)
        return 0;
    if (set)
    {
        unsigned char& shift = *(unsigned char*)&version;
        shift = record->nValShift;
        STATLIST_SetStatValue(k_version, list, static_cast<short>(stat), value << shift, layer);
        if (stat == 58 && !STATLIST_GetStatValue(k_version, list, 326, 0))
            STATLIST_SetStatValue(k_version, list, 326, 1, 0);
    }
    else
    {
        STATLIST_AddStat(k_version, list, static_cast<short>(stat), value << record->nValShift, layer);
        if (stat == 58)
            STATLIST_AddStat(k_version, list, 326, 1, 0);
    }
    return value;
    }();
}
