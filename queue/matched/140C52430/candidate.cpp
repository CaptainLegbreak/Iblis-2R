struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_0000000140B47220
{
    char* pData;   // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x10];   // 0x18
    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    ~String_0000000140B47220()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// A widget's runtime type: types chain to their base at 0x10.
struct WidgetType_140C52430
{
    char unk0x00[0x10];
    WidgetType_140C52430* pBase;     // 0x10
};

struct Widget_140C52430
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual WidgetType_140C52430* GetType();    // 0x58
};

struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType_140C52430* sub_000000014064E3E0();   // 0x000000014064E3E0
// iblis: differs returns the tab type's descriptor, which this caller compares against

// The widget when its type is the tab type or derives from it.
inline Widget_140C52430* AsTab_140C52430(void* pObject)
{
    Widget_140C52430* pWidget = (Widget_140C52430*)pObject;
    if (pWidget)
    {
        WidgetType_140C52430* pWanted = sub_000000014064E3E0();
        for (WidgetType_140C52430* pType = pWidget->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

// The panel's "Tab<n>" child when it is a tab (or derives from the tab type), else null.
// 0x0000000140C52430
Widget_140C52430* sub_0000000140C52430(D2Object140CB0CD0Strc* pPanel, int nIndex)
{
    return AsTab_140C52430(((void*)sub_00000001405F7C10((Object_00000001405F7C10*)pPanel, String_0000000140B47220("Tab%d", nIndex).pData)));
}
