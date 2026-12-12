struct Item_140D55580 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Refresh(); char unk0x08[0x48]; bool bActive; };
struct Owner_140D55580 { char unk0x00[0x58]; Item_140D55580** ppItems; unsigned long long nCount; };
extern bool g_0000000141EF690E;   // 0x0000000141EF690E
// 0x0000000140D55580
void sub_0000000140D55580(Owner_140D55580* pOwner)
{
    Item_140D55580** ppItem = pOwner->ppItems;
    Item_140D55580** ppEnd = ppItem + pOwner->nCount;
    g_0000000141EF690E = false;
    for (; ppItem != ppEnd; ++ppItem)
    {
        if ((*ppItem)->bActive)
            (*ppItem)->Refresh();
    }
}
