struct Point_140CB8A40
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    Point_140CB8A40() = default;
    Point_140CB8A40(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct Rect_140CB8A40
{
    Point_140CB8A40 tPosition;                         // +0x00
    Point_140CB8A40 tSize;                             // +0x08

    Rect_140CB8A40() = default;
    Rect_140CB8A40(const Point_140CB8A40& tAt, const Point_140CB8A40& tNewSize) : tPosition(tAt), tSize(tNewSize) {}
};

struct WidgetType
{
    char _unk0x00[0x10];
    WidgetType* parent;                                // +0x10
};

struct Widget
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual WidgetType* GetType();                     // 0x58
    char _unk0x08[0x4A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    Rect_140CB8A40 tRect;                              // +0x70
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
Widget* sub_0000000140CB8D10(Widget* root); // 0x140CB8D10
WidgetType* sub_0000000140688240(); // 0x140688240

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

struct ScrollView_140CB8A40 : Widget
{
    char _unk0x80[0xC0 - 0x80];
    Widget* pController;                               // +0xC0
};

struct Panel_140CB8A40 : Widget
{
    char _unk0x80[0x1A0 - 0x80];
    Point tHome;                                       // +0x1A0
    Widget* pSpeechParent;                             // +0x1A8
    ScrollView_140CB8A40* pScroll;                     // +0x1B0

    void FindParts();
};

inline Rect_140CB8A40 GetPlace_140CB8A40(const Widget* pWidget)
{
    if (pWidget->bFitToParent)
        return Rect_140CB8A40(Point_140CB8A40(0, 0), Point_140CB8A40(0, 0));
    return pWidget->tRect;
}

inline Point ToPoint_140CB8A40(const Point_140CB8A40& t)
{
    Point tPoint;
    tPoint.x = t.nX;
    tPoint.y = t.nY;
    return tPoint;
}

inline bool IsKind_140CB8A40(const WidgetType* pType, const WidgetType* pWanted)
{
    for (; pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// The widget as a scroll controller, or null when it is of another type.
inline Widget* Cast_140CB8A40(Widget* pWidget)
{
    return pWidget && IsKind_140CB8A40(pWidget->GetType(), sub_0000000140688240()) ? pWidget : nullptr;
}

// Finds the scrolling speech's parts among the panel's widgets, and remembers where its parent stands.
// 0x0000000140CB8A40
void Panel_140CB8A40::FindParts()
{
    pSpeechParent = UI_FindDescendantByName(this, "ScrollingSpeechParent");
    if (pSpeechParent)
        tHome = ToPoint_140CB8A40(GetPlace_140CB8A40(pSpeechParent).tPosition);
    ScrollView_140CB8A40* const pView = static_cast<ScrollView_140CB8A40*>(sub_0000000140CB8D10(this));
    pScroll = pView;
    if (pView)
        pView->pController = Cast_140CB8A40(UI_FindDescendantByName(this, "ScrollController"));
}
