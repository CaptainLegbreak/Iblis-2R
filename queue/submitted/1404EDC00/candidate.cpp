struct Item_140D37580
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
struct Owner_140D37580;
Item_140D37580* sub_00000001404C9460(Owner_140D37580* pOwner);   // 0x00000001404C9460
bool sub_0000000140C035C0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140C035C0
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50

struct Owner_1404EDC00
{
    char _unk0x000[0x38C];
    int nId;                                           // +0x38C
    char _unk0x390[0x428 - 0x390];
    Control* pControl;                                 // +0x428

    void Refresh(unsigned char nMode);
};

inline void SetHidden_1404EDC00(Control* pControl, bool bHidden)
{
    pControl->inactive = bHidden;
    if (bHidden)
        sub_000000014066E050(pControl);
    else
        sub_000000014066E0F0(pControl);
}

// Shows the control in this mode when the selected character is of the right kind, and hides it otherwise.
// 0x00000001404EDC00
void Owner_1404EDC00::Refresh(unsigned char nMode)
{
    if (!pControl)
        return;
    Item_140D37580* const pItem = sub_00000001404C9460(reinterpret_cast<Owner_140D37580*>(this));
    if (pItem && sub_0000000140C035C0(pItem->nType, nId, pItem->nLevel))
    {
        SetHidden_1404EDC00(pControl, false);
        sub_000000014067BB50(reinterpret_cast<Object*>(pControl), nMode);
    }
    else
    {
        SetHidden_1404EDC00(pControl, true);
        sub_000000014067BB50(reinterpret_cast<Object*>(pControl), 0);
    }
}
