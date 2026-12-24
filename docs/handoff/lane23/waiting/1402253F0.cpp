// iblis: std:c++17
// Puts a flourish on every page of the chronicle whose entry is new, and takes away the old ones.
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Point_1402253F0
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
    virtual Point_1402253F0* GetSize(Point_1402253F0* pSize);   // +0x80
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual struct Entry_1402253F0* GetEntry(const Point_1402253F0* pAt);   // +0xC0

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_000000014067BD20();   // 0x000000014067BD20
struct Entry_1402253F0
{
    char pad000[0x1BC];
    bool bNew;                              // 0x1BC
};
struct Flourish_1402253F0 : Widget
{
    char pad68[0x145 - 0x68];
    bool bPlaying;                          // 0x145
};
struct Panel_1402253F0 : Widget
{
    char pad68[0x698 - 0x68];
    const char* szFlourish;                 // 0x698
};
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
struct Context_140667470;
struct Node_140667470;
Node_140667470* sub_0000000140667470(Context_140667470* pContext, Node_140667470* pSource, Node_140667470* pParent);   // 0x0000000140667470

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_1402253F0(Widget* pPanel, const char* szName)
{
    Widget* pChild = reinterpret_cast<Widget*>(sub_0000000140667550(reinterpret_cast<Object_0000000140667550*>(pPanel), szName));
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
inline Widget* GetTyped_1402253F0(Widget* pPanel, int nIndex)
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
void sub_00000001402250F0(Panel_1402253F0* pPanel, Flourish_1402253F0* pFlourish, void* pUnused, Entry_1402253F0* pEntry);   // 0x00000001402250F0
struct Object_0000000140667730;
bool sub_0000000140667730(Object_0000000140667730* pObject, int nIndex);   // 0x0000000140667730

// 0x00000001402253F0
void sub_00000001402253F0(Panel_1402253F0* pPanel, bool bAll)
{
    Flourish_1402253F0* pSource = static_cast<Flourish_1402253F0*>(FindTyped_1402253F0<WidgetType, sub_000000014067BD20>(pPanel, "chronicleFlourish"));
    if (!pSource)
        return;
    Point_1402253F0 tSize;
    pPanel->GetSize(&tSize);
    for (int nY = 0; nY < tSize.nY; ++nY)
    {
        for (int nX = 0; nX < tSize.nX; ++nX)
        {
            const Point_1402253F0 tAt = { nX, nY };
            Entry_1402253F0* pEntry = pPanel->GetEntry(&tAt);
            if (pEntry && pEntry->bNew)
            {
                pEntry->bNew = false;
                sub_000000014005EDE0(&pPanel->szFlourish, "chronicleFlourish%d", tSize.nY * nY + nX);
                Flourish_1402253F0* pNew = reinterpret_cast<Flourish_1402253F0*>(sub_0000000140667470(reinterpret_cast<Context_140667470*>(pPanel), reinterpret_cast<Node_140667470*>(pSource), reinterpret_cast<Node_140667470*>(const_cast<char*>(pPanel->szFlourish))));
                sub_00000001402250F0(pPanel, pNew, nullptr, pEntry);
            }
        }
    }
    for (int i = (int)pPanel->nChildren - 1; i >= 0; --i)
    {
        Flourish_1402253F0* pFlourish = static_cast<Flourish_1402253F0*>(GetTyped_1402253F0<WidgetType, sub_000000014067BD20>(pPanel, i));
        if (pFlourish && pFlourish != pSource && (!pFlourish->bPlaying || bAll))
            sub_0000000140667730(reinterpret_cast<Object_0000000140667730*>(pPanel), i);
    }
}
