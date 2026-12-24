struct Entry_1401F80B0
{
    char pad[0x48];
    Entry_1401F80B0* pNext;   // 0x48
    unsigned int dwFlags;   // 0x50
};
struct Item { char pad[0x10]; Entry_1401F80B0* pFirstEntry; char pad18[0x1B8 - 0x18]; Item* pNext; char pad2[0x1F8 - 0x1C0]; int nId; };
struct Owner { char pad[0x868]; Item* pFirst; };
struct Holder_1401F80B0 { char pad[0x70]; Owner* pOwner; };
Item* sub_0000000140211B60(void* a, Owner* o, int nId);   // 0x0000000140211B60

// The body of 0x140211F20 (find the item with this id, or create it), inlined here.
inline Item* FindItem_1401F80B0(void* a, Owner* o, int nId)
{
    for (Item* p = o->pFirst; p; p = p->pNext)
        if (p->nId == nId)
            return p;
    return sub_0000000140211B60(a, o, nId);
}

// Counts the entries of the item with this id (created if missing) that do not have flag 0x800000.
// 0x00000001401F80B0
int sub_00000001401F80B0(void* a, Holder_1401F80B0* pHolder, int nId)
{
    int nCount = 0;
    Item* pItem = FindItem_1401F80B0(a, pHolder->pOwner, nId);
    for (Entry_1401F80B0* pEntry = pItem->pFirstEntry; pEntry; pEntry = pEntry->pNext)
    {
        if (!(pEntry->dwFlags & 0x800000))
        {
            ++nCount;
        }
    }
    return nCount;
}
