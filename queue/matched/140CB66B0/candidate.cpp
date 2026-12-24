// non-original: local class linkage exposes the verified GetRect's register contract (it leaves r8 alone), as LTCG did.
namespace {
// Looks up the panel's "InputBox" (of the input type) and "ChannelName" (of the text type), stores both, sets the
// width at +0x180 to the input box's width plus the channel name's, and refreshes once the panel has been laid out.
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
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
    char _unk0x08[0x28];
    Widget* pParent;                        // 0x30
    char _unk0x38[0x1a];
    bool bFitToParent;                      // 0x52
    char _unk0x53[0x1d];
    D2UIRectStrc tRect;                     // 0x70
    __declspec(noinline)
    D2UIRectStrc GetRect() const;           // 0x00000001405F8000
};
// Actual verified member body; local type linkage exposes its preserved-register set.
__declspec(noinline)
// 0x00000001405F8000
D2UIRectStrc Widget::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
}
struct D2Object140CB0CD0Strc;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
void* sub_00000001405F7C10(D2Object140CB0CD0Strc*, const char*);   // 0x00000001405F7C10
// iblis: differs the verified tree names both 0x1405F7C10 and 0x1405F7CC0 UI_FindDescendantByName; this unit calls both, so this one keeps its address name
WidgetType* sub_00000001406111B0();   // 0x00000001406111B0
// iblis: differs the input box's widget type, compared with each ancestor type of the found widget
WidgetType* sub_00000001406063D0(); // 0x1406063D0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
void sub_0000000140CB76B0();   // 0x0000000140CB76B0
extern bool g_000000014189D08F;   // 0x000000014189D08F

template <WidgetType* (*pfnType)()>
static inline Widget* IsTyped_140CB66B0(Widget* pChild)
{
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

__forceinline D2UIRectStrc InlineRect_140CB66B0(const Widget* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}

struct Panel_140CB66B0 : Widget
{
    char _unk0x80[0x170 - 0x80];
    Widget* pInputBox;                      // 0x170
    Widget* pChannelName;                   // 0x178
    int nWidth;                             // 0x180
};

// 0x0000000140CB66B0
void sub_0000000140CB66B0(Panel_140CB66B0* pThis)
{
    pThis->pInputBox = IsTyped_140CB66B0<sub_00000001406111B0>(UI_FindDescendantByName(pThis, "InputBox"));
    Widget* pChannelName = IsTyped_140CB66B0<sub_00000001406063D0>(static_cast<Widget*>(sub_00000001405F7C10(reinterpret_cast<D2Object140CB0CD0Strc*>(pThis), "ChannelName")));
    pThis->pChannelName = pChannelName;
    int nWidth = InlineRect_140CB66B0(pThis->pInputBox).tSize.nX;
    pThis->nWidth = nWidth;
    if (pChannelName)
        pThis->nWidth = InlineRect_140CB66B0(pChannelName).tSize.nX + nWidth;
    if (g_000000014189D08F)
        sub_0000000140CB76B0();
    g_000000014189D08F = true;
}
