struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_0000000140BC1560
{
    char* pData;   // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x10];   // 0x18
    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
    ~String_0000000140BC1560()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// A widget's runtime type: types chain to their base at 0x10.
struct WidgetType_140CCD510
{
    char unk0x00[0x10];
    WidgetType_140CCD510* pBase;     // 0x10
};

struct Widget_140CCD510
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
    virtual WidgetType_140CCD510* GetType();    // 0x58
};

struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType_140CCD510* sub_00000001406BDB90();   // 0x00000001406BDB90
// iblis: differs returns the tab type's descriptor, which this caller compares against

// The widget when its type is the tab type or derives from it.
inline Widget_140CCD510* AsTab_140CCD510(void* pObject)
{
    Widget_140CCD510* pWidget = (Widget_140CCD510*)pObject;
    if (pWidget)
    {
        WidgetType_140CCD510* pWanted = sub_00000001406BDB90();
        for (WidgetType_140CCD510* pType = pWidget->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

// The panel's "Tab<n>" child when it is a tab (or derives from the tab type), else null.
// 0x0000000140CCD510
Widget_140CCD510* sub_0000000140CCD510(D2Object140D33A80Strc* pPanel, int nIndex)
{
    return AsTab_140CCD510(((void*)sub_0000000140667550((Object_0000000140667550*)pPanel, String_0000000140BC1560("Tab%d", nIndex).pData)));
}
