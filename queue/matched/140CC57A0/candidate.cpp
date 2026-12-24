struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void SetFocusable(bool bValue) = 0;
};
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetType* sub_00000001406559B0();   // 0x00000001406559B0
int sub_0000000140CC5830();   // 0x0000000140CC5830
bool sub_000000014007D670();   // 0x000000014007D670
struct Panel_140CC0920;
void sub_0000000140CC5590(Panel_140CC0920* pThis, bool bUpsell);   // 0x0000000140CC5590

static __forceinline bool IsLocked() { bool r = true; if (sub_0000000140CC5830() == 7) r = sub_000000014007D670(); return r; }
// Finds a descendant by name and returns it only if it is of the given type.
template <WidgetType* (*pfnType)()>
static inline Widget* FindTyped_140CC57A0(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pExpected = pfnType();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// Looks the panel's child up and passes on whether it exists in state 7 with the second check clear.
// 0x0000000140CC57A0
void sub_0000000140CC57A0(Widget* pThis)
{
    bool b; if (FindTyped_140CC57A0<sub_00000001406559B0>(pThis, "GameVersionDropdown")) b = !IsLocked(); else b = false; sub_0000000140CC5590((Panel_140CC0920*)pThis, b);
}
