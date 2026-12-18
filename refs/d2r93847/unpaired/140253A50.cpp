// ProcessGameSystemsBVT.cpp: asserts the "WaypointsPanelExpansion" panel is shown (kept at 0x142A98D08), takes its "Act1 Button0" child (cast to its
// widget type, static type getter 0x14086F0B0) and presses it (virtual slot 24). Widget cast as in the verified 0x1401E78B0.
#include "D2Assert.h"

struct D2WidgetNodeStrc
{
    unsigned char pad0000[0x10];
    D2WidgetNodeStrc* pParent;
};

struct D2WidgetStrc
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void SetVisible(bool bVisible);
    virtual void SetEnabled(bool bEnabled);
    virtual D2WidgetNodeStrc* GetNode();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfA0();
    virtual void vfA8();
    virtual void vfB0();
    virtual void vfB8();
    virtual void Press();

    char _unk0x08[0x49];
    bool bVisible;                                   // +0x51
};

struct Act1Button0Widget : D2WidgetStrc
{
};

D2WidgetStrc* sub_0000000140846170(const char* szName);   // 0x0000000140846170
// iblis: differs the widget lookup by name returns the widget pointer; its verified body says int(void*)
D2WidgetStrc* sub_0000000140855C90(D2WidgetStrc* pWidget, const char* szName);   // 0x0000000140855C90
// iblis: differs the child lookup takes and returns D2UI widgets (the result is cast with the widget type walk)
D2WidgetNodeStrc* sub_000000014086F0B0();   // 0x000000014086F0B0
extern D2WidgetStrc* g_0000000142A98D08;   // 0x0000000142A98D08

template <typename T>
static inline T* WidgetCast(D2WidgetStrc* pWidget, D2WidgetNodeStrc* (*pfGetType)())
{
    if (pWidget)
    {
        D2WidgetNodeStrc* pType = pfGetType();
        for (D2WidgetNodeStrc* pNode = pWidget->GetNode(); pNode; pNode = pNode->pParent)
        {
            if (pNode == pType)
                return static_cast<T*>(pWidget);
        }
    }
    return nullptr;
}

// 0x0000000140253A50
void sub_0000000140253A50(void* pTest)
{
    g_0000000142A98D08 = sub_0000000140846170("WaypointsPanelExpansion");
#line 655 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(g_0000000142A98D08 && g_0000000142A98D08->bVisible);
    WidgetCast<Act1Button0Widget>(sub_0000000140855C90(g_0000000142A98D08, "Act1 Button0"), sub_000000014086F0B0)->Press();
}
