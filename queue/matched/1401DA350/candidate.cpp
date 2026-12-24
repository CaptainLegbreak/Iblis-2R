struct Unit;
struct Inventory {
    unsigned int signature;
};
struct Grid {
    unsigned char reserved[24];
    Unit** slots;
};
struct GridInfo;
extern GridInfo g_GridInfo; // 0x1418A6950
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x000000014023E110

void* GetPlayerData(Unit*); // 0x140236970


// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
struct ItemWidget {
    unsigned char reserved[1476];
    int unitId;
    int unitType;
    unsigned char padding[12];
    int slot;
};

// 0x1401DA350
Unit* sub_00000001401DA350(ItemWidget* widget)
{
    if (widget->unitId == -1 && widget->unitType == 6)
        return nullptr;
    Unit* unit = CLIENT_FindUnit(widget->unitId, widget->unitType);
    if (!unit)
        return nullptr;
    int slot = widget->slot;
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(unit));
    if (!inventory || inventory->signature != 0x01020304 || static_cast<unsigned int>(slot) > 12)
        return nullptr;
    Grid* grid = INVENTORY_GetGrid(inventory, 0, (const Info*)&g_GridInfo);
    return grid ? grid->slots[slot] : nullptr;
}
