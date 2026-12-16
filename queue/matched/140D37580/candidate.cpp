struct Control;
struct Object;
void sub_000000014066E0F0(Control*); // 0x14066E0F0
void sub_000000014066E050(Control*); // 0x14066E050
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50
struct Item_140D37580 { char aUnk000[0x122]; unsigned short nType; unsigned char nLevel; };
struct Widget_140D37580 { char aUnk000[0x57A]; bool bLocked; };
struct Owner_140D37580 { char aUnk000[0x180]; int nId; char aUnk184[0x1E8-0x184]; Widget_140D37580* pWidget; };
Item_140D37580* sub_00000001404C9460(Owner_140D37580* pOwner);   // 0x00000001404C9460
bool sub_0000000140C035C0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140C035C0
// 0x0000000140D37580
void sub_0000000140D37580(Owner_140D37580* pOwner, unsigned char nMode)
{
    Item_140D37580* pItem = sub_00000001404C9460(pOwner);
    if (!pOwner->pWidget || !pItem)
        return;
    bool bAllowed = sub_0000000140C035C0(pItem->nType, pOwner->nId, pItem->nLevel);
    Widget_140D37580* pWidget = pOwner->pWidget;
    if (bAllowed)
    {
        pWidget->bLocked = false;
        sub_000000014066E0F0((Control*)pWidget);
        sub_000000014067BB50((Object*)pOwner->pWidget, nMode);
    }
    else
    {
        pWidget->bLocked = true;
        sub_000000014066E050((Control*)pWidget);
        sub_000000014067BB50((Object*)pOwner->pWidget, 0);
    }
}
