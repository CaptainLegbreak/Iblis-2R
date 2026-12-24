struct Item { char pad[0x1B8]; Item* pNext; char pad2[0x1F8 - 0x1C0]; int nId; };
struct Owner { char pad[0x868]; Item* pFirst; };
Item* sub_0000000140211B60(void* a, Owner* o, int nId);   // 0x0000000140211B60

// 0x0000000140211F20
Item* sub_0000000140211F20(void* a, Owner* o, int nId)
{
    for (Item* p = o->pFirst; p; p = p->pNext)
        if (p->nId == nId)
            return p;
    return sub_0000000140211B60(a, o, nId);
}
