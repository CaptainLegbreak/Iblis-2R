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
struct Inventory {
    unsigned int signature;
    unsigned char reserved[68];
    int ownerId;
    unsigned char padding[28];
    StorageEntry* first;
};
Unit* sub_000000014006DD30(int, int); // 0x14006DD30
void* GetPlayerData(Unit*); // 0x14027D6D0

// 0x14016CA80
bool sub_000000014016CA80(int id)
{
    Unit* unit = sub_000000014006DD30(id, 0);
    if (!unit)
        return true;
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(unit));
    int ownerId = -1;
    if (inventory && inventory->signature == 0x01020304)
        ownerId = inventory->ownerId;
    Unit* owner = sub_000000014006DD30(ownerId, 0);
    Inventory* storage = static_cast<Inventory*>(GetPlayerData(owner));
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
