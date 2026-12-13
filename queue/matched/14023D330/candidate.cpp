struct Entry_14023D330
{
    char pad[0x48];
    Entry_14023D330* pNext;   // 0x48
    unsigned int dwFlags;   // 0x50
};
struct Item { char pad[0x10]; Entry_14023D330* pFirstEntry; char pad18[0x1B8 - 0x18]; Item* pNext; char pad2[0x1F8 - 0x1C0]; int nId; };
struct Owner { char pad[0x868]; Item* pFirst; };
struct Holder_14023D330 { char pad[0x70]; Owner* pOwner; };
Item* sub_0000000140258560(void* a, Owner* o, int nId);   // 0x0000000140258560

// The body of 0x140258DD0 (find the item with this id, or create it), inlined here.
inline Item* FindItem_14023D330(void* a, Owner* o, int nId)
{
    for (Item* p = o->pFirst; p; p = p->pNext)
        if (p->nId == nId)
            return p;
    return sub_0000000140258560(a, o, nId);
}

// Counts the entries of the item with this id (created if missing) that do not have flag 0x800000.
// 0x000000014023D330
int sub_000000014023D330(void* a, Holder_14023D330* pHolder, int nId)
{
    int nCount = 0;
    Item* pItem = FindItem_14023D330(a, pHolder->pOwner, nId);
    for (Entry_14023D330* pEntry = pItem->pFirstEntry; pEntry; pEntry = pEntry->pNext)
    {
        if (!(pEntry->dwFlags & 0x800000))
        {
            ++nCount;
        }
    }
    return nCount;
}
