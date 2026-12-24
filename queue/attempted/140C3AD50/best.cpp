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
};
WidgetType* sub_0000000140C7FC70();   // 0x0000000140C7FC70
// iblis: differs This caller compares the returned type pointer with each widget ancestor.
void sub_0000000140C80140(Widget* pWidget, void* pEntry);   // 0x0000000140C80140

struct Table_140C3AD50 {
    unsigned char reserved[0x40];
    void** ppEntries;                           // 0x40
    unsigned long long nCount;                  // 0x48
};
struct Context_140C3AD50 {
    unsigned char reserved[0x200];
    Table_140C3AD50* pTable;                    // 0x200
};
struct Handler_140C3AD50 {
    void* pVtbl;
    Context_140C3AD50* pContext;                // 0x08
};

// The widget type test (walks type()->parent), inlined.
inline bool IsWidgetOfType(Widget* pWidget, WidgetType* pExpected)
{
    for (WidgetType* type = pWidget->type(); type; type = type->parent) {
        if (type == pExpected)
            return true;
    }
    return false;
}

// Applies the table entry the key selects to the widget, when the widget is of the expected type.
// 0x0000000140C3AD50
void sub_0000000140C3AD50(Handler_140C3AD50* pThis, Widget* pWidget, const int& nKey)
{
    if (!pWidget)
        return;
    int nId = nKey;
    Context_140C3AD50* pContext = pThis->pContext;
    if (!IsWidgetOfType(pWidget, sub_0000000140C7FC70()))
        return;
    Table_140C3AD50* pTable = pContext->pTable;
    if (!pTable)
        return;
    unsigned short nIndex = (unsigned short)nId;
    if (nIndex >= pTable->nCount)
        return;
    void* pEntry = pTable->ppEntries[nIndex];
    if (pEntry)
        sub_0000000140C80140(pWidget, pEntry);
}
