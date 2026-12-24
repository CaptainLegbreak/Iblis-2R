// The mini panel looks up its three alert buttons and remembers where the first two stand.
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct D2UIRectStrc
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    bool bFitToParent;                               // 0x52
    char pad53[5];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x70 - 0x68];
    D2UIRectStrc tRect;                     // 0x70

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the root and the found child are widgets here
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140C5D050();   // 0x0000000140C5D050
struct Point_140C8B580
{
    int x;
    int y;
};
struct Panel_140C8B580 : Widget
{
    char pad80[0x258 - 0x80];
    Widget* pStatUp;                        // 0x258
    Widget* pSkillUp;                       // 0x260
    Widget* pQuestAlert;                    // 0x268
    Point_140C8B580 tStatUp;                        // 0x270
    Point_140C8B580 tSkillUp;                       // 0x278
};
void sub_0000000140C8B750(Widget* panel);   // 0x0000000140C8B750

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140C8B580(Widget* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

inline D2UIRectStrc GetRect_140C8B580(const Widget* pWidget)
{
    D2UIRectStrc tRect;
    if (pWidget->bFitToParent)
    {
        tRect.nX = 0;
        tRect.nY = 0;
    }
    else
        tRect = pWidget->tRect;
    return tRect;
}
inline Point_140C8B580 GetPosition_140C8B580(const Widget* pWidget)
{
    D2UIRectStrc tRect = GetRect_140C8B580(pWidget);
    Point_140C8B580 tPoint;
    tPoint.x = tRect.nX;
    tPoint.y = tRect.nY;
    return tPoint;
}

// 0x0000000140C8B580
void sub_0000000140C8B580(Panel_140C8B580* pPanel)
{
    pPanel->pStatUp = FindTyped_140C8B580<EnumType_0000000140122310, sub_0000000140C5D050>(pPanel, "StatUp");
    Widget* pSkillUp = FindTyped_140C8B580<EnumType_0000000140122310, sub_0000000140C5D050>(pPanel, "SkillUp");
    pPanel->pSkillUp = pSkillUp;
    pPanel->pQuestAlert = UI_FindDescendantByName(pPanel, "QuestAlert");
    if (pPanel->pStatUp)
        pPanel->tStatUp = GetPosition_140C8B580(pPanel->pStatUp);
    if (pSkillUp)
        pPanel->tSkillUp = GetPosition_140C8B580(pSkillUp);
    sub_0000000140C8B750(pPanel);
}
