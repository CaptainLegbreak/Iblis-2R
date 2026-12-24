// iblis: std:c++17
// Puts a flourish on every page of the chronicle whose entry is new, and takes away the old ones.
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Point_1401E1750
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual Point_1401E1750* GetSize(Point_1401E1750* pSize);   // +0x80
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual struct Entry_1401E1750* GetEntry(const Point_1401E1750* pAt);   // +0xC0

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_000000014060C380();   // 0x000000014060C380
struct Entry_1401E1750
{
    char pad000[0x1BC];
    bool bNew;                              // 0x1BC
};
struct Flourish_1401E1750 : Widget
{
    char pad68[0x145 - 0x68];
    bool bPlaying;                          // 0x145
};
struct Panel_1401E1750 : Widget
{
    char pad68[0x698 - 0x68];
    const char* szFlourish;                 // 0x698
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
struct Context_1405F7B30;
struct Node_1405F7B30;
Node_1405F7B30* sub_00000001405F7B30(Context_1405F7B30* pContext, Node_1405F7B30* pSource, Node_1405F7B30* pParent);   // 0x00000001405F7B30

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_1401E1750(Widget* pPanel, const char* szName)
{
    Widget* pChild = reinterpret_cast<Widget*>(sub_00000001405F7C10(reinterpret_cast<Object_00000001405F7C10*>(pPanel), szName));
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

template <typename Type, Type* (*pfnType)()>
inline Widget* GetTyped_1401E1750(Widget* pPanel, int nIndex)
{
    if ((unsigned int)nIndex >= pPanel->nChildren)
        return nullptr;
    Widget* pChild = pPanel->ppChildren[nIndex];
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
// iblis: differs the panel and the flourish are widgets here
void sub_00000001401E1450(Panel_1401E1750* pPanel, Flourish_1401E1750* pFlourish, void* pUnused, Entry_1401E1750* pEntry);   // 0x00000001401E1450
struct Object_00000001405F7DF0;
bool sub_00000001405F7DF0(Object_00000001405F7DF0* pObject, int nIndex);   // 0x00000001405F7DF0

// 0x00000001401E1750
void sub_00000001401E1750(Panel_1401E1750* pPanel, bool bAll)
{
    Flourish_1401E1750* pSource = static_cast<Flourish_1401E1750*>(FindTyped_1401E1750<WidgetType, sub_000000014060C380>(pPanel, "chronicleFlourish"));
    if (!pSource)
        return;
    Point_1401E1750 tSize;
    pPanel->GetSize(&tSize);
    for (int nY = 0; nY < tSize.nY; ++nY)
    {
        for (int nX = 0; nX < tSize.nX; ++nX)
        {
            const Point_1401E1750 tAt = { nX, nY };
            Entry_1401E1750* pEntry = pPanel->GetEntry(&tAt);
            if (pEntry && pEntry->bNew)
            {
                pEntry->bNew = false;
                sub_0000000140084AD0(&pPanel->szFlourish, "chronicleFlourish%d", tSize.nY * nY + nX);
                Flourish_1401E1750* pNew = reinterpret_cast<Flourish_1401E1750*>(sub_00000001405F7B30(reinterpret_cast<Context_1405F7B30*>(pPanel), reinterpret_cast<Node_1405F7B30*>(pSource), reinterpret_cast<Node_1405F7B30*>(const_cast<char*>(pPanel->szFlourish))));
                sub_00000001401E1450(pPanel, pNew, nullptr, pEntry);
            }
        }
    }
    for (int i = (int)pPanel->nChildren - 1; i >= 0; --i)
    {
        Flourish_1401E1750* pFlourish = static_cast<Flourish_1401E1750*>(GetTyped_1401E1750<WidgetType, sub_000000014060C380>(pPanel, i));
        if (pFlourish && pFlourish != pSource && (!pFlourish->bPlaying || bAll))
            sub_00000001405F7DF0(reinterpret_cast<Object_00000001405F7DF0*>(pPanel), i);
    }
}
