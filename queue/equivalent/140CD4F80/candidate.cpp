// iblis: std:c++17
// The link knew which registers these two leave alone.
#include <cstring>
#include <emmintrin.h>
namespace Known_14066E050
{
struct Color_14066E050
{
    float r, g, b, a;
};
struct Point_14066E050
{
    int x;
    int y;
    Point_14066E050() : x(0), y(0) {}
    Point_14066E050(int nX, int nY) : x(nX), y(nY) {}
    Point_14066E050(const Point_14066E050& t) : x(t.x), y(t.y) {}
    Point_14066E050& operator=(const Point_14066E050& t) { x = t.x; y = t.y; return *this; }
    Point_14066E050 operator+(const Point_14066E050& t) const { Point_14066E050 r(*this); r.x += t.x; r.y += t.y; return r; }
    Point_14066E050& operator+=(const Point_14066E050& t) { x += t.x; y += t.y; return *this; }
};
struct Control
{
    char unk0x000[0x610];
    int nCurrentFrame;                      // 0x610
    float fAlpha;                           // 0x614
    char unk0x618[4];
    Color_14066E050 tColor;                 // 0x61C
    char unk0x62C[0xBC];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
    int nHoveredFrame;                      // 0x6F0
    int nDisabledFrame;                     // 0x6F4
    Color_14066E050 tNormalTint;            // 0x6F8
    Color_14066E050 tDisabledTint;          // 0x708
    char unk0x718[0x70];
    Point_14066E050 tTextPosition;          // 0x788
    char unk0x790[0x1B8];
    Point_14066E050 tPressedOffset;         // 0x948
    Point_14066E050 tTextOffset;            // 0x950
    char unk0x958[0x68];
    Point_14066E050 tTextShift;             // 0x9C0
};

inline void SetTextPosition(Control* pControl, Point_14066E050 tPosition)
{
    pControl->tTextPosition = pControl->tTextShift + tPosition;
}

// Shows a control as disabled: its frame and tint, or the normal ones where it has none of its own, and its text in place.
// 0x000000014066E050
static __declspec(noinline) void sub_000000014066E050(Control* pControl)
{
    int nFrame;
    if (pControl->nDisabledFrame >= 0)
    {
        nFrame = pControl->nDisabledFrame;
        pControl->nCurrentFrame = nFrame;
    }
    else
    {
        nFrame = pControl->nFrame;
        pControl->nCurrentFrame = nFrame;
    }
    pControl->tColor = pControl->nDisabledFrame >= 0 ? pControl->tDisabledTint : pControl->tNormalTint;
    if (pControl->nDisabledFrame >= 0)
        pControl->fAlpha = pControl->tDisabledTint.a;
    else
        pControl->fAlpha = pControl->tNormalTint.a;
    if (nFrame == pControl->nPressedFrame)
        SetTextPosition(pControl, pControl->tTextOffset + pControl->tPressedOffset);
    else
        SetTextPosition(pControl, pControl->tTextOffset);
}
}
namespace Known_14066E0F0
{
struct Color_14066E050
{
    float r, g, b, a;
};
struct Point_14066E050
{
    int x;
    int y;
    Point_14066E050() : x(0), y(0) {}
    Point_14066E050(int nX, int nY) : x(nX), y(nY) {}
    Point_14066E050(const Point_14066E050& t) : x(t.x), y(t.y) {}
    Point_14066E050& operator=(const Point_14066E050& t) { x = t.x; y = t.y; return *this; }
    Point_14066E050 operator+(const Point_14066E050& t) const { Point_14066E050 r(*this); r.x += t.x; r.y += t.y; return r; }
    Point_14066E050& operator+=(const Point_14066E050& t) { x += t.x; y += t.y; return *this; }
};
struct Control
{
    char unk0x000[0x579];
    bool bPressed;                          // 0x579
    char unk0x57A[0x96];
    int nCurrentFrame;                      // 0x610
    float fAlpha;                           // 0x614
    char unk0x618[4];
    Color_14066E050 tColor;                 // 0x61C
    char unk0x62C[0xBC];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
    int nHoveredFrame;                      // 0x6F0
    int nDisabledFrame;                     // 0x6F4
    Color_14066E050 tNormalTint;            // 0x6F8
    Color_14066E050 tDisabledTint;          // 0x708
    char unk0x718[0x70];
    Point_14066E050 tTextPosition;          // 0x788
    char unk0x790[0x1B8];
    Point_14066E050 tPressedOffset;         // 0x948
    Point_14066E050 tTextOffset;            // 0x950
    char unk0x958[0x68];
    Point_14066E050 tTextShift;             // 0x9C0
};

struct PanelGroup
{
    char unk0x000[0x178];
    Control* pActive;                       // 0x178
};
struct UI
{
    char unk0x00[0xD0];
    PanelGroup* group;                     // 0x0D0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// A copy of the sum, handed on by reference (non-original: it settles the registers as the original has them).
__forceinline Point_14066E050 CopyOf(const Point_14066E050& tPoint)
{
    Point_14066E050 tCopy = tPoint;
    const Point_14066E050& tResult = tCopy;
    return tResult;
}

inline void SetFrame(Control* pControl, int nFrame)
{
    pControl->nCurrentFrame = nFrame;
    const Point_14066E050 tShift = pControl->tTextShift;
    if (nFrame == pControl->nPressedFrame)
        pControl->tTextPosition = tShift + CopyOf(pControl->tTextOffset + pControl->tPressedOffset);
    else
        pControl->tTextPosition = tShift + pControl->tTextOffset;
}

// Shows a control as enabled again: when it has its disabled frame, the pressed or the normal one, and its text in place.
// 0x000000014066E0F0
static __declspec(noinline) void sub_000000014066E0F0(Control* pObject)
{
    Control* pThis = pObject;
    Control*& pControl = pThis;
    if (pControl->nCurrentFrame == pControl->nDisabledFrame)
    {
        int nFrame;
        if (const int bHeld = pControl->bPressed && g_0000000141EF6910->group->pActive == pControl)
            nFrame = pControl->nPressedFrame;
        else
            nFrame = pControl->nFrame;
        SetFrame(pControl, nFrame);
    }
    const Color_14066E050& tTint = pControl->tDisabledTint;
    pControl->tColor = tTint;
    pControl->fAlpha = tTint.a;
}
}

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bVisible); // +0x48
    virtual void SetEnabled(bool bEnabled); // +0x50
    virtual WidgetType* GetType();          // +0x58
    char unk0x08[0x48];
    bool bVisible;                          // 0x050
    char unk0x51[7];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x512];
    bool bDisabled;                         // 0x57A
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140D01CC0();   // 0x0000000140D01CC0
extern void* g_0000000141797718[];   // 0x0000000141797718
extern void* g_00000001417976E8[];   // 0x00000001417976E8
struct Callback
{
    void** pVtbl;                           // 0x00
    void* pOwner;                           // 0x08
    void* aWords[3];

    Callback(void** pNewVtbl, void* pNewOwner) : pVtbl(pNewVtbl), pOwner(pNewOwner) {}
};
void sub_00000001406AF260(void* pThis);   // 0x00000001406AF260
void sub_0000000140657BF0(Widget* pWidget, Callback* pNew);   // 0x0000000140657BF0
void sub_0000000140657D10(Widget* pWidget, Callback* pNew);   // 0x0000000140657D10
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};
struct D2UIWidgetStrc
{
    char unk0x00[0x70];
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetChildrenRect() const;   // 0x0000000140667990
};
struct Object_1406683D0;
struct OwnedVector_140668310;
Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* pVector, Object_1406683D0** ppWhere);   // 0x0000000140668310
struct Context_140667470;
struct Node_140667470;
void sub_0000000140667050(Context_140667470* pContext, Node_140667470* pClone);   // 0x0000000140667050
struct Entry_14023D3A0
{
    Widget* pWidget;
};
struct Gap_14023D3A0
{
    Entry_14023D3A0* pFirst;                // 0x00
    Entry_14023D3A0* pLast;                 // 0x08
    Entry_14023D3A0* pEnd;                  // 0x10
};
struct Vector_14023D3A0
{
    Entry_14023D3A0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Gap_14023D3A0 InsertGap(Entry_14023D3A0* pPosition);   // 0x000000014023D3A0
};
struct Children
{
    Widget** pData;                         // 0x00
    unsigned long long nSize;               // 0x08

    Widget** begin() const { return pData; }
    Widget** end() const { return pData + nSize; }
};
struct ParentWidget
{
    char unk0x00[0x30];
    Widget* pParent;                        // 0x30
    char unk0x38[0x20];
    Children tChildren;                     // 0x58
};
struct FilterPanel
{
    char unk0x000[0xD8];
    Widget* pContent;                       // 0x0D8
    char unk0x0E0[0xF0];
    Vector_14023D3A0 tTabs;                 // 0x1D0
    char unk0x1E8[0x20];
    int nTab;                               // 0x208
    char unk0x20C[0x14];
    Widget* pEquipment;                     // 0x220
    Widget* pMisc;                          // 0x228
    D2UIRectStrc tEquipmentRect;            // 0x230
    D2UIRectStrc tMiscRect;                 // 0x240
};

inline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}
inline void Hide(Widget* pWidget)
{
    pWidget->SetVisible(false);
    pWidget->SetEnabled(false);
}
inline void MoveChild(Widget* pFrom, Widget* pMoved, Widget* pTo)
{
    Widget* pCopy = pMoved;
    Widget*& pChild = pCopy;
    if (pFrom == pTo || !pChild)
        return;
    Children& tChildren = reinterpret_cast<ParentWidget*>(pFrom)->tChildren;
    for (Widget** pp = tChildren.begin(), ** ppEnd = tChildren.end(); pp != ppEnd; ++pp)
    {
        if (*pp == pChild)
        {
            *pp = nullptr;
            sub_0000000140668310(reinterpret_cast<OwnedVector_140668310*>(&tChildren), reinterpret_cast<Object_1406683D0**>(pp));
            reinterpret_cast<ParentWidget*>(pChild)->pParent = pTo;
            if (pTo)
                sub_0000000140667050(reinterpret_cast<Context_140667470*>(pTo), reinterpret_cast<Node_140667470*>(pChild));
            return;
        }
    }
}
inline void Insert(Vector_14023D3A0& tVector, Entry_14023D3A0* pWhere, const Entry_14023D3A0& tEntry)
{
    const Entry_14023D3A0 tCopy = tEntry;
    const Gap_14023D3A0 tGap = tVector.InsertGap(pWhere);
    if (tGap.pFirst == tGap.pLast)
        *tGap.pLast = tCopy;
    else
        *tGap.pFirst = tCopy;
}
inline void PushFront(Vector_14023D3A0* pVector, Widget* pWidget)
{
    const Gap_14023D3A0 tGap = pVector->InsertGap(pVector->pData);
    if (tGap.pFirst == tGap.pLast)
        tGap.pLast->pWidget = pWidget;
    else
        tGap.pFirst->pWidget = pWidget;
}

// Sets up the loot filter's two lists, equipment and the rest, and shows the first.
// 0x0000000140CD4F80
void sub_0000000140CD4F80(FilterPanel* pThis)
{
    Widget* pRoot = reinterpret_cast<Widget*>(pThis);
    sub_00000001406AF260(pThis);
    {
        Callback tCallback(g_0000000141797718, pThis);
        sub_0000000140657BF0(pRoot, &tCallback);
    }
    {
        Callback tCallback(g_00000001417976E8, pThis);
        sub_0000000140657D10(pRoot, &tCallback);
    }
    pThis->pEquipment = UI_CastWidget(UI_FindDescendantByName(pRoot, "TopScrollViewItemsEquipment"), sub_0000000140D01CC0);
    pThis->pMisc = UI_CastWidget(UI_FindDescendantByName(pRoot, "TopScrollViewItemsMisc"), sub_0000000140D01CC0);
    if (!pThis->pEquipment || !pThis->pMisc)
        return;
    MoveChild(pRoot, pThis->pEquipment, pThis->pContent);
    MoveChild(pRoot, pThis->pMisc, pThis->pContent);
    pThis->tEquipmentRect = reinterpret_cast<D2UIWidgetStrc*>(pThis->pEquipment)->GetChildrenRect();
    pThis->tMiscRect = reinterpret_cast<D2UIWidgetStrc*>(pThis->pMisc)->GetChildrenRect();
    Vector_14023D3A0* pTabs = &pThis->tTabs;
    PushFront(pTabs, pThis->pEquipment);
    pThis->nTab = 0;
    Widget* pShown = pThis->pEquipment;
    if (Widget* pHidden = pThis->pMisc)
        Hide(pHidden);
    if (pShown)
        pTabs->pData[0].pWidget = pShown;
}
