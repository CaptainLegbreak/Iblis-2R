struct StatList;
struct StatRecord;
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x1400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*); // 0x14020BB70

struct StorageEntry {
    int id;
    unsigned char reserved[4];
    unsigned char active;
    unsigned char padding;
    unsigned char kind;
    StorageEntry* next;
};
struct Storage {
    unsigned char reserved[104];
    StorageEntry* first;
};
struct Inventory {
    unsigned int signature;
    unsigned char reserved[12];
    Unit* first;
};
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
void* GetPlayerData(Unit*); // 0x140236970

// 0x14023E8F0
int sub_000000014023E8F0(Storage* storage)
{
    for (StorageEntry* entry = storage->first; entry; entry = entry->next) {
        if (!entry->active || entry->kind == 1 || !entry->id)
            continue;
        Unit* unit = CLIENT_FindUnit(entry->id, 0);
        if (!unit)
            continue;
        Inventory* inventory = static_cast<Inventory*>(GetPlayerData(unit));
        if (inventory && inventory->signature == 0x01020304 && inventory->first)
            return 1;
        StatList* stats = unit->stats;
        if (stats) {
            StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, 15);
            if (record && sub_000000014020BB70(stats, 15 << 16, record) > 0)
                return 1;
        }
    }
    return 0;
}
