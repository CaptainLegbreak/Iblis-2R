// Adds a row to the key binding list for each action of a range, and gives the step back with its counts.
struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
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
// Where a widget stands; one that fills its parent stands at the parent's corner with the parent's size.
// The recorded body of 0x00000001405F8000, in this unit so that the compiler sees which registers and stack it uses.
namespace
{
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc_1405F8000
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc_1405F8000() = default;
    D2UIRectStrc_1405F8000(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc_1405F8000 tRect;                                // +0x70

    __declspec(noinline) D2UIRectStrc_1405F8000 GetRect() const;
};

// 0x00000001405F8000
D2UIRectStrc_1405F8000 D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc_1405F8000 tParentRect = pParent->GetRect();
        return D2UIRectStrc_1405F8000(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}
struct List_140C866B0;
struct Panel_140C866B0 : Widget
{
    char pad80[0x188 - 0x80];
    List_140C866B0* pList;                          // 0x188
};
Widget* sub_00000001406100A0(List_140C866B0* pList);   // 0x00000001406100A0
// iblis: differs it gives the new row back, which this caller uses
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140C888B0();   // 0x0000000140C888B0
void sub_0000000140C89800(Widget* pBinding, Panel_140C866B0* pPanel, int nRow, int nAction);   // 0x0000000140C89800

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140C866B0(Widget* pPanel, const char* szName)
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

inline D2UIRectStrc GetRect_140C866B0(const Widget* pWidget)
{
    D2UIRectStrc tRect;
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc_1405F8000 tParent = reinterpret_cast<const D2UIWidgetStrc*>(pWidget)->pParent->GetRect();
        tRect.nX = 0;
        tRect.nY = 0;
        tRect.nWidth = tParent.tSize.nX;
        tRect.nHeight = tParent.tSize.nY;
    }
    else
        tRect = pWidget->tRect;
    return tRect;
}
inline bool IsThird_140C866B0()
{
    return g_0000000141D22448 && g_0000000141D22448->n5C == 3;
}
inline bool IsThirdOnly_140C866B0(int nAction)
{
    return nAction == 0x43 || nAction == 0x44;
}
struct AddRow_140C866B0
{
    int& nGaps;                             // 0x00
    Panel_140C866B0* pPanel;                // 0x08
    int& nRows;                             // 0x10

    void operator()(const int& nAction) const
    {
        if (nAction == 0x45)
        {
            ++nGaps;
            return;
        }
        if (!IsThird_140C866B0() && IsThirdOnly_140C866B0(nAction))
            return;
        Panel_140C866B0* const pOwner = pPanel;
        Widget* pRow = sub_00000001406100A0(pOwner->pList);
        D2UIRectStrc tRect = GetRect_140C866B0(pRow);
        int& nRow = nRows;
        pRow->tRect.nY = (nGaps + nRow) * tRect.nHeight;
        Widget* pBinding = FindTyped_140C866B0<EnumType_0000000140122310, sub_0000000140C888B0>(pRow, "Binding");
        sub_0000000140C89800(pBinding, pOwner, nRow, nAction);
        ++nRow;
    }
};

// 0x0000000140C866B0
AddRow_140C866B0 sub_0000000140C866B0(const int* pFirst, const int* pLast, AddRow_140C866B0& tStep)
{
    for (; pFirst != pLast; ++pFirst)
        tStep(*pFirst);
    return tStep;
}
