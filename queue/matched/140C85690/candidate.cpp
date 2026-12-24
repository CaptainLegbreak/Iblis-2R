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
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_0000000140C888B0(); // 0x140C888B0
// iblis: differs This caller compares the returned type pointer with each widget ancestor.

struct Table_140C85690 {
    unsigned char reserved[0x58];
    D2Object140CB0CD0Strc** ppEntries;          // 0x58
    unsigned long long nCount;                  // 0x60
};
struct Context_140C85690 {
    unsigned char reserved[0xD8];
    Table_140C85690* pTable;                    // 0xD8
    unsigned char reserved2[0x148 - 0xE0];
    int nIndex;                                 // 0x148
};
struct Owner_140C85690 {
    unsigned char reserved[0x188];
    Context_140C85690* pContext;                // 0x188
};

// The typed child lookup (the same shape as 0x140166660), inlined.
inline Widget* FindBinding(D2Object140CB0CD0Strc* root)
{
    Widget* child = static_cast<Widget*>(((void*)sub_00000001405F7C10((Object_00000001405F7C10*)root, "Binding")));
    if (child) {
        WidgetType* expected = sub_0000000140C888B0();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected)
                return child;
        }
    }
    return nullptr;
}

// Finds the current entry's "Binding" child, when it is a widget of the expected type.
// 0x0000000140C85690
Widget* sub_0000000140C85690(Owner_140C85690* pOwner)
{
    Context_140C85690* pContext = pOwner->pContext;
    int nIndex = pContext->nIndex;
    if (nIndex < 0)
        return nullptr;
    Table_140C85690* pTable = pContext->pTable;
    if ((unsigned int)nIndex >= pTable->nCount)
        return nullptr;
    D2Object140CB0CD0Strc* pEntry = pTable->ppEntries[nIndex];
    if (!pEntry)
        return nullptr;
    return FindBinding(pEntry);
}
