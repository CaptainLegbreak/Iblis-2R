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
    unsigned char reserved[0x49];
    bool visible;   // 0x51
};
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor of the prompt's type; the void declarations ignore the return value

// 0x0000000140D33C60
bool sub_0000000140D33C60(D2Object140D33A80Strc* pObject)
{
    Widget* pPrompt = (Widget*)((void*)sub_0000000140667550((Object_0000000140667550*)pObject, "InputPrompt"));
    if (pPrompt)
    {
        WidgetType* pPromptType = sub_0000000140675C90();
        for (WidgetType* pType = pPrompt->type(); pType; pType = pType->parent)
        {
            if (pType == pPromptType)
            {
                if (pPrompt->visible)
                    return true;
                break;
            }
        }
    }
    return false;
}
