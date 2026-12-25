struct Unit {
    int type;
    int classId;
    int id;
};
struct StorageEntry {
    int id;
    unsigned char reserved[4];
    unsigned char active;
    unsigned char padding[7];
    StorageEntry* next;
};
struct Inventory_14013E940 {
    unsigned int signature;
    unsigned char reserved[68];
    int ownerId;
    unsigned char padding[28];
    StorageEntry* first;
};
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
void* GetPlayerData(Unit*); // 0x140236970

// 0x14013E940
bool sub_000000014013E940(int id)
{
    Unit* unit = CLIENT_FindUnit(id, 0);
    if (!unit)
        return true;
    Inventory_14013E940* inventory = static_cast<Inventory_14013E940*>(GetPlayerData(unit));
    int ownerId = -1;
    if (inventory && inventory->signature == 0x01020304)
        ownerId = inventory->ownerId;
    Unit* owner = CLIENT_FindUnit(ownerId, 0);
    Inventory_14013E940* storage = static_cast<Inventory_14013E940*>(GetPlayerData(owner));
    int unitId = unit->id;
    for (StorageEntry* entry = storage->first; entry; entry = entry->next) {
        if (entry->id == unitId) {
            if (!entry->active)
                return false;
            else
                return true;
        }
    }
    return true;
}
