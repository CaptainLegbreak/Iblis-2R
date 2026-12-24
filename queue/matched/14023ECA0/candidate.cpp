// Counts the active storage entries whose kind is not 1, once sub_000000014023E8F0 says the storage is ready.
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

int sub_000000014023E8F0(Storage* storage);   // 0x000000014023E8F0

// 0x000000014023ECA0
long long sub_000000014023ECA0(Storage* storage)
{
    long long count = 0;
    if (sub_000000014023E8F0(storage))
    {
        for (StorageEntry* entry = storage->first; entry; entry = entry->next)
        {
            int counts = (entry->active && entry->kind != 1) ? 1 : 0;
            count = counts ? count + 1 : count;
        }
    }
    return count;
}
