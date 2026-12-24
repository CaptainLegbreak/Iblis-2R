// Copied from the verified 0x1406569E0 unit so the prototype matches.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_1406569E0 {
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
    unsigned char reserved[73];
    bool active;
};
Widget_1406569E0* sub_00000001406569E0(Widget_1406569E0* root); // 0x1406569E0

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Text_140656720
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    char unk0x10[0x18];
};

struct TextList_140656720
{
    Text_140656720* pData;          // 0x00
    unsigned long long nCount;      // 0x08
};

struct Selection_140656720
{
    char unk0x000[0x148];
    int nIndex;                     // 0x148
};

struct Popup_140656720
{
    char unk0x000[0x1A0];
    Selection_140656720* pSelection; // 0x1A0
};

// A list widget holding up to 250 lines of text.
struct List_140656720
{
    char unk0x0000[0xE80];
    Text_140656720 aLines[250];     // 0x0E80
    char unk0x3590[4];
    int nLineCount;                 // 0x3594
    int nHighlighted;               // 0x3598
};

struct Screen_1406562A0;   // the same screen object, laid out in the 0x1406562A0 unit
void sub_0000000140656890(Screen_1406562A0* pScreen, int nMode);   // 0x0000000140656890

// Copies up to 250 lines into the list, resets the highlight and, when the list's popup is open, re-selects its line.
// 0x0000000140656720
void sub_0000000140656720(List_140656720* pThis, const TextList_140656720* pLines)
{
    const int nMax = 250;
    for (int i = 0; i < pLines->nCount; ++i)
    {
        if (i >= nMax)
            break;
        ((String_1400357E0*)(&pThis->aLines[i]))->assign(pLines->pData[i].pData, pLines->pData[i].nSize);
    }
    pThis->nHighlighted = -1;
    pThis->nLineCount = (int)pLines->nCount < nMax ? (int)pLines->nCount : nMax;
    if (Widget_1406569E0* pWidget = sub_00000001406569E0(reinterpret_cast<Widget_1406569E0*>(pThis)))
    {
        Popup_140656720* pPopup = reinterpret_cast<Popup_140656720*>(pWidget);
        int nIndex = 0;
        if (Selection_140656720* pSelection = pPopup->pSelection)
            nIndex = pSelection->nIndex;
        sub_0000000140656890(reinterpret_cast<Screen_1406562A0*>(pThis), nIndex);
    }
}
