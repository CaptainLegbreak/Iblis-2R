struct UI
{
    char pad0[0xB9];
    bool bEnabled;                          // 0xB9
    char padBA[0xD0 - 0xBA];
    struct Owner_1405FED20* group;          // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct Widget;
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

// The calls made on a widget here through its vtable.
struct IWidget_140C8F130
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48();
    virtual void SetVisible(bool bVisible);   // 0x50
};

struct Child_140C8F130
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30();
    virtual void Refresh();                 // 0x38
    char pad08[0x48];
    bool bActive;                           // 0x50
};

struct Owner_140C8F5B0
{
    char pad0[0x58];
    Child_140C8F130** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x1A0 - 0x68];
    bool bModalOpen;                        // 0x1A0
};
void sub_0000000140C8F5B0(Owner_140C8F5B0* pThis, void* pArg);   // 0x0000000140C8F5B0
struct Owner_1405FED20;
struct IObject_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pScreen, IObject_1405FED20* pObject);   // 0x00000001405FED20

__forceinline bool IsUIEnabled_140C8F130()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// Closes the panel: resets it when the UI is off, hides the confirmation modal it opened, hands the panel back to
// the screen and refreshes its active children.
// 0x0000000140C8F130
void sub_0000000140C8F130(Owner_140C8F5B0* pPanel)
{
    if (!IsUIEnabled_140C8F130())
        sub_0000000140C8F5B0(pPanel, 0);
    if (pPanel->bModalOpen && g_0000000141E076A8)
    {
        IWidget_140C8F130* pModal = (IWidget_140C8F130*)sub_0000000140620140(g_0000000141E076A8, "ConfirmationModal");
        if (pModal)
            pModal->SetVisible(false);
    }
    sub_00000001405FED20(g_0000000141E076A8->group, (IObject_1405FED20*)pPanel);
    Child_140C8F130** ppEnd = pPanel->ppChildren + pPanel->nChildren;
    for (Child_140C8F130** pp = pPanel->ppChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Refresh();
    }
}
