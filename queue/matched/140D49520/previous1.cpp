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
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_00000001406C5290();   // 0x00000001406C5290
extern const char g_000000014179E8C0[];   // 0x000000014179E8C0
int sub_0000000140D495B0();   // 0x0000000140D495B0
bool sub_000000014008C7B0();   // 0x000000014008C7B0
void sub_0000000140D49310(Widget* pPanel, bool bValue);   // 0x0000000140D49310

static __forceinline bool IsLocked() { bool r = true; if (sub_0000000140D495B0() == 7) r = sub_000000014008C7B0(); return r; }
// Finds a descendant by name and returns it only if it is of the given type.
template <WidgetType* (*pfnType)()>
static inline Widget* FindTyped_140D49520(Widget* pRoot, const char* szName)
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
// 0x0000000140D49520
void sub_0000000140D49520(Widget* pThis)
{
    bool b; if (FindTyped_140D49520<sub_00000001406C5290>(pThis, g_000000014179E8C0)) b = !IsLocked(); else b = false; sub_0000000140D49310(pThis, b);
}
