// 0x00000001401E5B90
// D2R-only (widget UI). Returns the panel's widget at an index when that widget sits inside the current focus
// root: walks the widget's parent chain (+0x10) from its virtual +0x58 node, up to the root 0x140859070 returns.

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
    virtual void vf48();
    virtual void vf50();
    virtual D2WidgetNodeStrc* GetNode();
};

struct D2WidgetListStrc;

D2WidgetStrc* sub_00000001408561B0(D2WidgetListStrc* pList, int nIndex); // 0x00000001408561B0
D2WidgetNodeStrc* sub_0000000140859070(); // 0x0000000140859070

// 0x00000001401E5B90
D2WidgetStrc* sub_00000001401E5B90(D2WidgetListStrc* pList, int nIndex)
{
    D2WidgetStrc* pWidget = sub_00000001408561B0(pList, nIndex);
    if (!pWidget)
        return nullptr;

    D2WidgetNodeStrc* pRoot = sub_0000000140859070();
    for (D2WidgetNodeStrc* pNode = pWidget->GetNode(); pNode; pNode = pNode->pParent)
    {
        if (pNode == pRoot)
            return pWidget;
    }
    return nullptr;
}
