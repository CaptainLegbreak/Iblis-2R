struct Item_140CD1320 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Refresh(); char unk0x08[0x48]; bool bActive; };
struct Owner_140CD1320 { char unk0x00[0x58]; Item_140CD1320** ppItems; unsigned long long nCount; };
extern bool g_0000000141E076A6;   // 0x0000000141E076A6
// 0x0000000140CD1320
void sub_0000000140CD1320(Owner_140CD1320* pOwner)
{
    Item_140CD1320** ppItem = pOwner->ppItems;
    Item_140CD1320** ppEnd = ppItem + pOwner->nCount;
    g_0000000141E076A6 = false;
    for (; ppItem != ppEnd; ++ppItem)
    {
        if ((*ppItem)->bActive)
            (*ppItem)->Refresh();
    }
}
