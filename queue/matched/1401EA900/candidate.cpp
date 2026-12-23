struct Type
{
    unsigned char reserved[16];
    Type* parent;                           // 0x10
};
struct Widget_1401EA900
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void SetEnabled(bool bEnabled) = 0;
    virtual void SetVisible(bool bVisible) = 0;
    virtual Type* type() = 0;
};
struct Image_1401EA900 : Widget_1401EA900
{
    unsigned char pad08[0x80];
    void* pActiveBuffer;                    // 0x88
    unsigned char pad90[0x108 - 0x90];
    unsigned char tFileName[0x28];          // 0x108
    unsigned char aBuffer[0x28];            // 0x130
};

// A text: its characters and its length, then its own storage.
struct Text_1401EA900
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    bool empty() const { return nSize == 0; }
};

struct Widget;
struct WidgetType;
struct Object_0000000140667550;
struct Entry_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
WidgetType* sub_0000000140666BF0();   // 0x0000000140666BF0
unsigned char sub_00000001401EA0F0(Widget*); // 0x00000001401EA0F0
// iblis: differs the result is a tab number here (0 to 4 are compared)
struct String_140035890;
struct Param2_140069E00
{
    unsigned long long value;
};
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
struct sub_000000014066C040_Panel;
void sub_000000014066BB00(sub_000000014066C040_Panel* pThis);   // 0x000000014066BB00

struct StashPanel_1401EA900
{
    unsigned char pad000[0x178];
    Text_1401EA900 aBackgrounds[5];         // 0x178

    void sub_00000001401EA900();
};
void sub_00000001401EAB50(StashPanel_1401EA900* pPanel);   // 0x00000001401EAB50

__forceinline bool IsA_1401EA900(Widget_1401EA900* pWidget, Type* pWanted)
{
    for (Type* pType = pWidget->type(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}
inline Image_1401EA900* CastImage_1401EA900(Entry_0000000140667550* pFound)
{
    Image_1401EA900* pWidget = (Image_1401EA900*)pFound;
    if (pWidget && IsA_1401EA900(pWidget, (Type*)sub_000000014066BE80()))
        return pWidget;
    return nullptr;
}
inline Widget_1401EA900* CastContainer_1401EA900(Widget* pFound)
{
    Widget_1401EA900* pWidget = (Widget_1401EA900*)pFound;
    if (pWidget && IsA_1401EA900(pWidget, (Type*)sub_0000000140666BF0()))
        return pWidget;
    return nullptr;
}
__forceinline void SetImage_1401EA900(Image_1401EA900* pImage, const Text_1401EA900& tName)
{
    sub_0000000140069E00((String_140035890*)pImage->tFileName, tName.pData, *(const Param2_140069E00*)&tName.nSize);
    sub_0000000140663BF0(pImage->aBuffer, (void*)tName.pData, nullptr);
    pImage->pActiveBuffer = pImage->aBuffer;
    sub_000000014066BB00((sub_000000014066C040_Panel*)pImage);
}

// Gives the shared stash the background of its selected tab, and shows the tab container on the second tab only.
// 0x00000001401EA900
void StashPanel_1401EA900::sub_00000001401EA900()
{
    Image_1401EA900* pBackground = CastImage_1401EA900(sub_0000000140667550((Object_0000000140667550*)this, "background"));
    if (!pBackground)
        return;
    bool bAny = false;
    for (const Text_1401EA900& tName : aBackgrounds)
    {
        if (!tName.empty())
        {
            bAny = true;
            break;
        }
    }
    if (!bAny)
        return;
    Widget_1401EA900* pTabs = CastContainer_1401EA900(UI_FindDescendantByName((Widget*)this, "SharedStashTabContainer"));
    if (pTabs)
    {
        pTabs->SetVisible(false);
        pTabs->SetEnabled(false);
    }
    switch (sub_00000001401EA0F0((Widget*)this))
    {
    case 0:
        SetImage_1401EA900(pBackground, aBackgrounds[0]);
        break;
    case 1:
        SetImage_1401EA900(pBackground, aBackgrounds[1]);
        if (pTabs)
        {
            pTabs->SetVisible(true);
            pTabs->SetEnabled(true);
            sub_00000001401EAB50(this);
        }
        break;
    case 2:
        SetImage_1401EA900(pBackground, aBackgrounds[2]);
        break;
    case 3:
        SetImage_1401EA900(pBackground, aBackgrounds[3]);
        break;
    case 4:
        SetImage_1401EA900(pBackground, aBackgrounds[4]);
        break;
    }
}
