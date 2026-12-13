// Counts the active storage entries whose kind is not 1, once sub_00000001402858E0 says the storage is ready.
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

int sub_00000001402858E0(Storage* storage);   // 0x00000001402858E0

// 0x0000000140285C60
long long sub_0000000140285C60(Storage* storage)
{
    long long count = 0;
    if (sub_00000001402858E0(storage))
    {
        for (StorageEntry* entry = storage->first; entry; entry = entry->next)
        {
            int counts = (entry->active && entry->kind != 1) ? 1 : 0;
            count = counts ? count + 1 : count;
        }
    }
    return count;
}
