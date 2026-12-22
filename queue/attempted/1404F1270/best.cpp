struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Node_1404F1270
{
    Node_1404F1270* next;   // 0x00
    unsigned int key;       // 0x08
};

struct Table_1404F1270
{
    unsigned long long count;       // 0x00 bucket count (a power of two)
    Node_1404F1270** buckets;       // 0x08
    unsigned long long size;        // 0x10
};

// The owner of a large state block; only its id set at +0x403C0 is used here.
struct Owner_1404F1270
{
    char gap0[0x403C0];
    Table_1404F1270 tIds;   // 0x403C0
};

// The lookup and unlink once the buckets exist.
inline bool EraseFound_1404F1270(Table_1404F1270* p, Node_1404F1270** buckets, unsigned int nKey)
{
    unsigned long long hash = nKey;
    hash *= 0xff51afd7ed558ccdull;
    hash ^= hash >> 33;
    hash *= 0xc4ceb9fe1a85ec53ull;
    hash ^= hash >> 33;
    Node_1404F1270** slot = &buckets[hash & (p->count - 1)];
    Node_1404F1270* node = *slot;
    while (node)
    {
        if (nKey == node->key)
            break;
        slot = &node->next;
        node = *slot;
    }
    Node_1404F1270* found = *slot;
    if (found)
    {
        Node_1404F1270* next = found->next;
        sub_0000000140BB4BD0()->Free(found);
        *slot = next;
        --p->size;
        return true;
    }
    return false;
}

// Removes nKey from the owner's id set and frees its node. Returns true when the key was there.
// 0x00000001404F1270
bool sub_00000001404F1270(Owner_1404F1270* pOwner, unsigned int nKey)
{
    Table_1404F1270* p = &pOwner->tIds;
    Node_1404F1270** buckets = p->buckets;
    if (!buckets)
        return false;
    return EraseFound_1404F1270(p, buckets, nKey);
}
