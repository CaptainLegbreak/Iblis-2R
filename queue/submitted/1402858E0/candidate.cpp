struct StatList;
struct StatRecord;
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10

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
Unit* sub_000000014006DD30(int, int); // 0x14006DD30
void* GetPlayerData(Unit*); // 0x14027D6D0

// 0x1402858E0
int sub_00000001402858E0(Storage* storage)
{
    for (StorageEntry* entry = storage->first; entry; entry = entry->next) {
        if (!entry->active || entry->kind == 1 || !entry->id)
            continue;
        Unit* unit = sub_000000014006DD30(entry->id, 0);
        if (!unit)
            continue;
        Inventory* inventory = static_cast<Inventory*>(GetPlayerData(unit));
        if (inventory && inventory->signature == 0x01020304 && inventory->first)
            return 1;
        StatList* stats = unit->stats;
        if (stats) {
            StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 15);
            if (record && sub_0000000140250F10(stats, 15 << 16, record) > 0)
                return 1;
        }
    }
    return 0;
}
