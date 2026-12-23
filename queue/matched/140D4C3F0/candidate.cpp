// Finds the child named "Credits" and returns it only when its runtime type is, or derives from, the expected class.
struct TypeInfo_140D4C3F0
{
    char unk0x00[0x10];
    const TypeInfo_140D4C3F0* pParent;   // 0x10
};
struct Element_140D4C3F0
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
    virtual const TypeInfo_140D4C3F0* GetType();
};
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
const TypeInfo_140D4C3F0* sub_0000000140D4F590();   // 0x0000000140D4F590
// iblis: differs returns the class's type descriptor, which this caller uses

// 0x0000000140D4C3F0
Element_140D4C3F0* sub_0000000140D4C3F0(D2Object140D33A80Strc* pRoot)
{
    Element_140D4C3F0* pChild = (Element_140D4C3F0*)(Element_140D4C3F0*)((void*)sub_0000000140667550((Object_0000000140667550*)pRoot, "Credits"));
    if (pChild)
    {
        const TypeInfo_140D4C3F0* pExpected = sub_0000000140D4F590();
        for (const TypeInfo_140D4C3F0* pType = pChild->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return 0;
}
