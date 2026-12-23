// Copied from the verified 0x1406C62C0 unit so the prototype matches.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_1406C62C0 {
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
Widget_1406C62C0* sub_00000001406C62C0(Widget_1406C62C0* root); // 0x1406C62C0

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct Text_1406C6000
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    char unk0x10[0x18];
};

struct TextList_1406C6000
{
    Text_1406C6000* pData;          // 0x00
    unsigned long long nCount;      // 0x08
};

struct Selection_1406C6000
{
    char unk0x000[0x148];
    int nIndex;                     // 0x148
};

struct Popup_1406C6000
{
    char unk0x000[0x1A0];
    Selection_1406C6000* pSelection; // 0x1A0
};

// A list widget holding up to 250 lines of text.
struct List_1406C6000
{
    char unk0x0000[0xE80];
    Text_1406C6000 aLines[250];     // 0x0E80
    char unk0x3590[4];
    int nLineCount;                 // 0x3594
    int nHighlighted;               // 0x3598
};

struct Screen_1406C5B80;   // the same screen object, laid out in the 0x1406C5B80 unit
void sub_00000001406C6170(Screen_1406C5B80* pScreen, int nMode);   // 0x00000001406C6170

// Copies up to 250 lines into the list, resets the highlight and, when the list's popup is open, re-selects its line.
// 0x00000001406C6000
void sub_00000001406C6000(List_1406C6000* pThis, const TextList_1406C6000* pLines)
{
    const int nMax = 250;
    for (int i = 0; i < pLines->nCount; ++i)
    {
        if (i >= nMax)
            break;
        ((String_140035890*)(&pThis->aLines[i]))->assign(pLines->pData[i].pData, pLines->pData[i].nSize);
    }
    pThis->nHighlighted = -1;
    pThis->nLineCount = (int)pLines->nCount < nMax ? (int)pLines->nCount : nMax;
    if (Widget_1406C62C0* pWidget = sub_00000001406C62C0(reinterpret_cast<Widget_1406C62C0*>(pThis)))
    {
        Popup_1406C6000* pPopup = reinterpret_cast<Popup_1406C6000*>(pWidget);
        int nIndex = 0;
        if (Selection_1406C6000* pSelection = pPopup->pSelection)
            nIndex = pSelection->nIndex;
        sub_00000001406C6170(reinterpret_cast<Screen_1406C5B80*>(pThis), nIndex);
    }
}
