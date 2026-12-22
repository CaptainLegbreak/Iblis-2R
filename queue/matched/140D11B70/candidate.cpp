struct UI
{
    char pad0[0xB9];
    bool bEnabled;                          // 0xB9
    char padBA[0xD0 - 0xBA];
    struct Owner_14065D120* group;          // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590

struct Widget;
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

// The calls made on a widget here through its vtable.
struct IWidget_140D11B70
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48();
    virtual void SetVisible(bool bVisible);   // 0x50
};

struct Child_140D11B70
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30();
    virtual void Refresh();                 // 0x38
    char pad08[0x48];
    bool bActive;                           // 0x50
};

struct Panel_140D11B70
{
    char pad0[0x58];
    Child_140D11B70** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x1A0 - 0x68];
    bool bModalOpen;                        // 0x1A0
};
void sub_0000000140D12000(Panel_140D11B70* pPanel, int nValue);   // 0x0000000140D12000
struct Owner_14065D120;
struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pScreen, IObject_14065D120* pObject);   // 0x000000014065D120

__forceinline bool IsUIEnabled_140D11B70()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

// Closes the panel: resets it when the UI is off, hides the confirmation modal it opened, hands the panel back to
// the screen and refreshes its active children.
// 0x0000000140D11B70
void sub_0000000140D11B70(Panel_140D11B70* pPanel)
{
    if (!IsUIEnabled_140D11B70())
        sub_0000000140D12000(pPanel, 0);
    if (pPanel->bModalOpen && g_0000000141EF6910)
    {
        IWidget_140D11B70* pModal = (IWidget_140D11B70*)sub_000000014068FC60(g_0000000141EF6910, "ConfirmationModal");
        if (pModal)
            pModal->SetVisible(false);
    }
    sub_000000014065D120(g_0000000141EF6910->group, (IObject_14065D120*)pPanel);
    Child_140D11B70** ppEnd = pPanel->ppChildren + pPanel->nChildren;
    for (Child_140D11B70** pp = pPanel->ppChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Refresh();
    }
}
