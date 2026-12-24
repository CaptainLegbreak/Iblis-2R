struct Control;
struct Object;
void sub_00000001405FE7B0(Control*); // 0x1405FE7B0
void sub_00000001405FE710(Control*); // 0x1405FE710
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0
struct Item_140CB4170 { char aUnk000[0x122]; unsigned short nType; unsigned char nLevel; };
struct Widget_140CB4170 { char aUnk000[0x57A]; bool bLocked; };
struct Owner_140CB4170 { char aUnk000[0x180]; int nId; char aUnk184[0x1E8-0x184]; Widget_140CB4170* pWidget; };
Item_140CB4170* sub_000000014047D030(Owner_140CB4170* pOwner);   // 0x000000014047D030
bool sub_0000000140B889E0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140B889E0
// 0x0000000140CB4170
void sub_0000000140CB4170(Owner_140CB4170* pOwner, unsigned char nMode)
{
    Item_140CB4170* pItem = sub_000000014047D030(pOwner);
    if (!pOwner->pWidget || !pItem)
        return;
    bool bAllowed = sub_0000000140B889E0(pItem->nType, pOwner->nId, pItem->nLevel);
    Widget_140CB4170* pWidget = pOwner->pWidget;
    if (bAllowed)
    {
        pWidget->bLocked = false;
        sub_00000001405FE7B0((Control*)pWidget);
        sub_000000014060C1B0((Object*)pOwner->pWidget, nMode);
    }
    else
    {
        pWidget->bLocked = true;
        sub_00000001405FE710((Control*)pWidget);
        sub_000000014060C1B0((Object*)pOwner->pWidget, 0);
    }
}
