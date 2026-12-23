struct EnumType_000000014014D5A0
{
    void* pVtbl;                                       // +0x00
    void* p08;                                         // +0x08
    EnumType_000000014014D5A0* pBase;                  // +0x10
};
EnumType_000000014014D5A0* sub_000000014067B4F0();   // 0x000000014067B4F0
// iblis: differs this caller compares the type it returns with each of the widget's types
EnumType_000000014014D5A0* sub_0000000140675C90();   // 0x0000000140675C90

struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550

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
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_000000014014D5A0* GetType();
};

inline bool IsKind_140D4F040(EnumType_000000014014D5A0* pType, EnumType_000000014014D5A0* pWanted)
{
    for (; pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// The widget when it is of the wanted type, otherwise null.
template <EnumType_000000014014D5A0* (*GetWanted)()>
inline Widget* Cast_140D4F040(Widget* pWidget)
{
    return pWidget && IsKind_140D4F040(pWidget->GetType(), GetWanted()) ? pWidget : nullptr;
}

inline Widget* Find_140D4F040(Widget* pRoot, const char* szName)
{
    return reinterpret_cast<Widget*>(sub_0000000140667550(reinterpret_cast<Object_0000000140667550*>(pRoot), szName));
}

struct Tabs_140D4F040
{
    Widget* pRoot;                                     // +0x00
    Widget* pFirst = nullptr;                          // +0x08
    Widget* pSecond = nullptr;                         // +0x10
    void* p18;                                         // +0x18
    Widget* pFirstText = nullptr;                      // +0x20
    Widget* pSecondText = nullptr;                     // +0x28
    void* p30 = nullptr;                               // +0x30
    void* p38 = nullptr;                               // +0x38
    bool b40 = true;                                   // +0x40
    bool b41 = true;                                   // +0x41

    Tabs_140D4F040(Widget* pNewRoot, const char* szFirst, const char* szSecond, void* pNew18);
};

// Finds the two named buttons under the root and the text of each.
// 0x0000000140D4F040
Tabs_140D4F040::Tabs_140D4F040(Widget* pNewRoot, const char* szFirst, const char* szSecond, void* pNew18)
    : pRoot(pNewRoot), p18(pNew18)
{
    pFirst = Cast_140D4F040<sub_000000014067B4F0>(Find_140D4F040(pRoot, szFirst));
    pSecond = Cast_140D4F040<sub_000000014067B4F0>(Find_140D4F040(pRoot, szSecond));
    pFirstText = Cast_140D4F040<sub_0000000140675C90>(Find_140D4F040(pFirst, "ButtonDescription"));
    pSecondText = Cast_140D4F040<sub_0000000140675C90>(Find_140D4F040(pSecond, "ButtonDescription"));
}
