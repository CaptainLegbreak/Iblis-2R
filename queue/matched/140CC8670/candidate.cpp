// Finds the child named "Credits" and returns it only when its runtime type is, or derives from, the expected class.
struct TypeInfo_140CC8670
{
    char unk0x00[0x10];
    const TypeInfo_140CC8670* pParent;   // 0x10
};
struct Element_140CC8670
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
    virtual const TypeInfo_140CC8670* GetType();
};
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
const TypeInfo_140CC8670* sub_0000000140CCB800();   // 0x0000000140CCB800
// iblis: differs returns the class's type descriptor, which this caller uses

// 0x0000000140CC8670
Element_140CC8670* sub_0000000140CC8670(D2Object140CB0CD0Strc* pRoot)
{
    Element_140CC8670* pChild = (Element_140CC8670*)(Element_140CC8670*)((void*)sub_00000001405F7C10((Object_00000001405F7C10*)pRoot, "Credits"));
    if (pChild)
    {
        const TypeInfo_140CC8670* pExpected = sub_0000000140CCB800();
        for (const TypeInfo_140CC8670* pType = pChild->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return 0;
}
