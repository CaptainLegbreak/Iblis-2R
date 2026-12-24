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
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each ancestor of the prompt's type; the void declarations ignore the return value

// 0x0000000140CB0EC0
bool sub_0000000140CB0EC0(D2Object140CB0CD0Strc* pObject)
{
    Widget* pPrompt = (Widget*)((void*)sub_00000001405F7C10((Object_00000001405F7C10*)pObject, "InputPrompt"));
    if (pPrompt)
    {
        WidgetType* pPromptType = sub_00000001406063D0();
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
