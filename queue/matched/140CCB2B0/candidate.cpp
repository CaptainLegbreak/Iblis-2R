struct EnumType_0000000140122310
{
    void* pVtbl;                                       // +0x00
    void* p08;                                         // +0x08
    EnumType_0000000140122310* pBase;                  // +0x10
};
EnumType_0000000140122310* sub_000000014060BB50();   // 0x000000014060BB50
// iblis: differs this caller compares the type it returns with each of the widget's types
EnumType_0000000140122310* sub_00000001406063D0();   // 0x00000001406063D0

struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10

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
    virtual EnumType_0000000140122310* GetType();
};

inline bool IsKind_140CCB2B0(EnumType_0000000140122310* pType, EnumType_0000000140122310* pWanted)
{
    for (; pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// The widget when it is of the wanted type, otherwise null.
template <EnumType_0000000140122310* (*GetWanted)()>
inline Widget* Cast_140CCB2B0(Widget* pWidget)
{
    return pWidget && IsKind_140CCB2B0(pWidget->GetType(), GetWanted()) ? pWidget : nullptr;
}

inline Widget* Find_140CCB2B0(Widget* pRoot, const char* szName)
{
    return reinterpret_cast<Widget*>(sub_00000001405F7C10(reinterpret_cast<Object_00000001405F7C10*>(pRoot), szName));
}

struct Tabs_140CCB2B0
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

    Tabs_140CCB2B0(Widget* pNewRoot, const char* szFirst, const char* szSecond, void* pNew18);
};

// Finds the two named buttons under the root and the text of each.
// 0x0000000140CCB2B0
Tabs_140CCB2B0::Tabs_140CCB2B0(Widget* pNewRoot, const char* szFirst, const char* szSecond, void* pNew18)
    : pRoot(pNewRoot), p18(pNew18)
{
    pFirst = Cast_140CCB2B0<sub_000000014060BB50>(Find_140CCB2B0(pRoot, szFirst));
    pSecond = Cast_140CCB2B0<sub_000000014060BB50>(Find_140CCB2B0(pRoot, szSecond));
    pFirstText = Cast_140CCB2B0<sub_00000001406063D0>(Find_140CCB2B0(pFirst, "ButtonDescription"));
    pSecondText = Cast_140CCB2B0<sub_00000001406063D0>(Find_140CCB2B0(pSecond, "ButtonDescription"));
}
