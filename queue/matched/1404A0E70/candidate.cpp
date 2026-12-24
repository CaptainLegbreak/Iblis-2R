struct Item_140CB4170
{
    char _unk0x000[0x122];
    unsigned short nType;                              // +0x122
    unsigned char nLevel;                              // +0x124
};

struct Control
{
    char _unk0x000[0x57A];
    bool inactive;                                     // +0x57A
};

struct Object;
struct Owner_140CB4170;
Item_140CB4170* sub_000000014047D030(Owner_140CB4170* pOwner);   // 0x000000014047D030
bool sub_0000000140B889E0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140B889E0
void sub_00000001405FE7B0(Control* pControl);   // 0x00000001405FE7B0
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0

struct Owner_1404A0E70
{
    char _unk0x000[0x38C];
    int nId;                                           // +0x38C
    char _unk0x390[0x428 - 0x390];
    Control* pControl;                                 // +0x428

    void Refresh(unsigned char nMode);
};

inline void SetHidden_1404A0E70(Control* pControl, bool bHidden)
{
    pControl->inactive = bHidden;
    if (bHidden)
        sub_00000001405FE710(pControl);
    else
        sub_00000001405FE7B0(pControl);
}

// Shows the control in this mode when the selected character is of the right kind, and hides it otherwise.
// 0x00000001404A0E70
void Owner_1404A0E70::Refresh(unsigned char nMode)
{
    if (!pControl)
        return;
    Item_140CB4170* const pItem = sub_000000014047D030(reinterpret_cast<Owner_140CB4170*>(this));
    if (pItem && sub_0000000140B889E0(pItem->nType, nId, pItem->nLevel))
    {
        SetHidden_1404A0E70(pControl, false);
        sub_000000014060C1B0(reinterpret_cast<Object*>(pControl), nMode);
    }
    else
    {
        SetHidden_1404A0E70(pControl, true);
        sub_000000014060C1B0(reinterpret_cast<Object*>(pControl), 0);
    }
}
