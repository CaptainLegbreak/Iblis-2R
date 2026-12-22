extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* sz);

struct WidgetType_140D54A00
{
    unsigned char reserved[16];
    WidgetType_140D54A00* parent;           // 0x10
};
struct Widget_140D54A00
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
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType_140D54A00* type() = 0;
};
struct D2Object140D33A80Strc;
Widget_140D54A00* UI_FindDescendantByName(Widget_140D54A00* pRoot, const char* szName);   // 0x0000000140667600
void* sub_0000000140667550(D2Object140D33A80Strc*, const char*);   // 0x0000000140667550
// iblis: differs the verified tree names both 0x140667550 and 0x140667600 UI_FindDescendantByName; this unit calls both, so this one keeps its address name
WidgetType_140D54A00* sub_0000000140681A50();   // 0x0000000140681A50
// iblis: differs the input box's widget type, compared with each ancestor type of the found widget
WidgetType_140D54A00* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs the text box's widget type, compared with each ancestor type of the found widget

template <WidgetType_140D54A00* (*pfnType)()>
static inline Widget_140D54A00* IsTyped_140D54A00(Widget_140D54A00* pChild)
{
    if (pChild)
    {
        WidgetType_140D54A00* pExpected = pfnType();
        for (WidgetType_140D54A00* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

struct Text_140D54A00
{
    char* pData;                            // 0x00
    char aRest[0x20];
};

struct TextBox_140D54A00 : Widget_140D54A00
{
    char aUnknown008[0x88 - 0x08];
    Text_140D54A00 tText;                   // 0x88
    char aUnknown0B0[0x1F6 - 0xB0];
    bool b1F6;                              // 0x1F6
    bool b1F7;                              // 0x1F7
    char aUnknown1F8[0x200 - 0x1F8];
    Text_140D54A00 tShown;                  // 0x200

    const Text_140D54A00* GetText() const { return (b1F6 && b1F7) ? &tShown : &tText; }
};

struct NameInput_140D54A00 : Widget_140D54A00
{
    char aUnknown008[0x558 - 0x08];
    const char* szName;                     // 0x558
};

struct WidgetList_140D54A00
{
    char aUnknown00[0x58];
    Widget_140D54A00** ppWidgets;           // 0x58
    unsigned long long nCount;              // 0x60
};
struct Pages_140D54A00
{
    char aUnknown000[0xD8];
    WidgetList_140D54A00* pList;            // 0xD8
    char aUnknown0E0[0x148 - 0xE0];
    int nCurrent;                           // 0x148
};

struct Name_140D54A00
{
    char szText[0x3D];
};

struct Panel_140D54A00 : Widget_140D54A00
{
    char aUnknown008[0x168 - 0x08];
    Pages_140D54A00* pPages;                // 0x168
};

static inline void CopyName(Name_140D54A00* pName, const char* szText)
{
    unsigned long long nLength = strlen(szText);
    unsigned long long nCopy = 0x3C;
    if (nLength < nCopy)
        nCopy = nLength;
    memcpy(pName->szText, szText, nCopy);
    pName->szText[nCopy] = 0;
}

// Copies the game name the panel shows into pName: from the current page's "GameName" text box, or with no page from
// its "NameInput"; with neither the name is cleared. Returns whether the name is not empty.
// 0x0000000140D54A00
bool sub_0000000140D54A00(Panel_140D54A00* pThis, Name_140D54A00* pName)
{
    if (pName)
    {
    Pages_140D54A00* pPages = pThis->pPages;
    long long nCurrent = pPages->nCurrent;
    Widget_140D54A00* pPage;
    if ((int)nCurrent >= 0 && (unsigned long long)(unsigned int)nCurrent < pPages->pList->nCount && (pPage = pPages->pList->ppWidgets[nCurrent]) != nullptr)
    {
        TextBox_140D54A00* pBox = static_cast<TextBox_140D54A00*>(IsTyped_140D54A00<sub_0000000140675C90>(
            static_cast<Widget_140D54A00*>(sub_0000000140667550(reinterpret_cast<D2Object140D33A80Strc*>(pPage), "GameName"))));
        if (pBox && pBox->GetText())
            CopyName(pName, pBox->GetText()->pData);
    }
    else
    {
        NameInput_140D54A00* pInput = static_cast<NameInput_140D54A00*>(IsTyped_140D54A00<sub_0000000140681A50>(UI_FindDescendantByName(pThis, "NameInput")));
        if (pInput)
            CopyName(pName, pInput->szName);
        else
            memset(pName, 0, sizeof(*pName));
    }
    return pName->szText[0] != 0;
    }
    return false;
}
