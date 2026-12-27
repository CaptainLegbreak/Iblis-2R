struct EnumType_0000000140122310
{
    char unk0x00[0x10];
    EnumType_0000000140122310* pBase;     // 0x10
};
struct Widget_140C39ED0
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
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();

    char pad08[0x28];
    Widget_140C39ED0* pBase;                        // 0x30
    char pad38[0x20];
    Widget_140C39ED0** begin;                         // 0x58
    unsigned long long count;               // 0x60
};
struct D2UIRectStrc
{
    int nX, nY, nWidth, nHeight;

    D2UIRectStrc() {}
};
struct D2UIWidgetStrc
{
    D2UIRectStrc GetChildrenRect() const;   // 0x00000001405F8050
};
struct List_14063FA60;
void sub_000000014063FA60(List_14063FA60* pList);   // 0x000000014063FA60
struct Callback_140C39ED0
{
    const void* pType;                      // 0x00
    Widget_140C39ED0* pOwner;                         // 0x08
    long long a, b, c, d;                   // 0x10

    Callback_140C39ED0(const void* p, Widget_140C39ED0* pWidget) : pType(p), pOwner(pWidget) {}
};
struct Owner_1405E82B0;
struct Erased_1405E82B0;
void sub_00000001405E82B0(Owner_1405E82B0* pOwner, Erased_1405E82B0* pNew);   // 0x00000001405E82B0
struct Owner_1405E83D0;
struct Slot_1405E83D0;
void sub_00000001405E83D0(Owner_1405E83D0*, Slot_1405E83D0*);   // 0x00000001405E83D0
extern void* g_00000001416A7680[];   // 0x00000001416A7680
extern void* g_00000001416A7568[];   // 0x00000001416A7568
struct Widget;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
EnumType_0000000140122310* sub_0000000140C7F950();   // 0x0000000140C7F950
struct Context_1405F7B30;
struct Node_1405F7B30;
void sub_00000001405F7710(Context_1405F7B30* pContext, Node_1405F7B30* pClone);   // 0x00000001405F7710
struct OwnedVector_1405F89D0;
struct Object_1405F8A90;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere);   // 0x00000001405F89D0
struct Gap_1401F8280
{
    void** pFirst;                          // 0x00
    void** pAssign;                         // 0x08
    void** pLast;                           // 0x10
};
struct Vector_1401F8280
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Gap_1401F8280 InsertGap(void** pPosition);   // 0x00000001401F8280
};
struct Rects_140609310;
void sub_0000000140609310(Rects_140609310* pRects, const D2UIRectStrc* pRect);   // 0x0000000140609310
struct List_140C39ED0 : Widget_140C39ED0
{
    char pad68[0xD8 - 0x68];
    Widget_140C39ED0* pContainer;                     // 0x0D8
    char padE0[0x1CC - 0xE0];
    int nMode;                              // 0x1CC
    Vector_1401F8280 tTops;                 // 0x1D0
    char tRects[0x38];                      // 0x1E8
    Widget_140C39ED0* pTopItems;                      // 0x220
    D2UIRectStrc tTopRect;                  // 0x228
};
inline void AddChild_140C39ED0(Widget_140C39ED0* pBase, Widget_140C39ED0* pChild)
{
    sub_00000001405F7710(reinterpret_cast<Context_1405F7B30*>(pBase), reinterpret_cast<Node_1405F7B30*>(pChild));
}
// Hangs a child of one widget on another.
inline void MoveChild_140C39ED0(Widget_140C39ED0* pFrom, Widget_140C39ED0* pChild, Widget_140C39ED0* pTo)
{
    if (pFrom == pTo || !pChild)
        return;
    for (Widget_140C39ED0** pp = pFrom->begin, **ppEnd = pp + pFrom->count; pp != ppEnd; ++pp)
    {
        if (*pp == pChild)
        {
            *pp = nullptr;
            sub_00000001405F89D0(reinterpret_cast<OwnedVector_1405F89D0*>(&pFrom->begin), reinterpret_cast<Object_1405F8A90**>(pp));
            pChild->pBase = pTo;
            if (pTo)
                AddChild_140C39ED0(pTo, pChild);
            return;
        }
    }
}
inline Widget_140C39ED0* Cast_140C39ED0(Widget_140C39ED0* pWidget)
{
    if (!pWidget)
        return nullptr;
    EnumType_0000000140122310* pWanted = sub_0000000140C7F950();
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}
inline void PushFront_140C39ED0(Vector_1401F8280* pVector, void* p)
{
    const Gap_1401F8280 tGap = pVector->InsertGap(pVector->pData);
    if (tGap.pFirst == tGap.pAssign)
        *tGap.pAssign = p;
    else
        *tGap.pFirst = p;
}

// The list is built: its events, and the items that stay on top.
// 0x0000000140C39ED0
void sub_0000000140C39ED0(List_140C39ED0* pList)
{
    sub_000000014063FA60(reinterpret_cast<List_14063FA60*>(pList));
    {
        Callback_140C39ED0 tCallback(g_00000001416A7680, pList);
        sub_00000001405E82B0(reinterpret_cast<Owner_1405E82B0*>(pList), reinterpret_cast<Erased_1405E82B0*>(&tCallback));
    }
    {
        Callback_140C39ED0 tCallback(g_00000001416A7568, pList);
        sub_00000001405E83D0(reinterpret_cast<Owner_1405E83D0*>(pList), reinterpret_cast<Slot_1405E83D0*>(&tCallback));
    }
    pList->pTopItems = Cast_140C39ED0(reinterpret_cast<Widget_140C39ED0*>(UI_FindDescendantByName(reinterpret_cast<Widget*>(pList), "TopScrollViewItems")));
    MoveChild_140C39ED0(pList, pList->pTopItems, pList->pContainer);
    PushFront_140C39ED0(&pList->tTops, pList->pTopItems);
    pList->tTopRect = reinterpret_cast<const D2UIWidgetStrc*>(pList->pTopItems)->GetChildrenRect();
    sub_0000000140609310(reinterpret_cast<Rects_140609310*>(pList->tRects), &pList->tTopRect);
    pList->nMode = 1;
}
