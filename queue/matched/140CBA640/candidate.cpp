// Finds the child named "ScrollView" and returns it only when its runtime type is, or derives from, the expected class.
struct TypeInfo_140CBA640
{
    char unk0x00[0x10];
    const TypeInfo_140CBA640* pParent;   // 0x10
};
struct Element_140CBA640
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual const TypeInfo_140CBA640* GetType();
};
struct Widget;
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x00000001405F7CC0
const TypeInfo_140CBA640* sub_00000001406426E0();   // 0x00000001406426E0
// iblis: differs returns the class's type descriptor, which this caller uses

// 0x0000000140CBA640
Element_140CBA640* sub_0000000140CBA640(Widget* pRoot)
{
    Element_140CBA640* pChild = (Element_140CBA640*)(Widget*)UI_FindDescendantByName(pRoot, "ScrollView");
    if (pChild)
    {
        const TypeInfo_140CBA640* pExpected = sub_00000001406426E0();
        for (const TypeInfo_140CBA640* pType = pChild->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return 0;
}
