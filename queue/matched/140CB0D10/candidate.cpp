struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                    // 0x10
};

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();                  // +0x30
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char unk0x08[0x50 - 0x08];
    bool active;                           // 0x50
    char unk0x51[7];
    Widget** begin;                    // 0x58
    unsigned long long count;           // 0x60
};
// non-original: a length passed as a one-member class, which settles the order the registers are given out in.
struct Length { unsigned long long n; Length(unsigned long long x) : n(x) {} };
void sub_00000001400648B0(void* pString, const char* pText, Length nLength);   // 0x00000001400648B0
// iblis: differs the length is passed as a one-member class

struct Panel_140607800 : Widget
{
    char unk0x68[0x88 - 0x68];
    char tText[0x28];                       // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};

struct Panel_140CB0D10 : Widget
{
    char unk0x68[0x168 - 0x68];
    bool b168;                              // 0x168
    Widget* p170;                           // 0x170
};

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140141D70();   // 0x0000000140141D70
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs its result, which the original keeps in eax, is used here
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0

extern int g_0000000141D27934;   // 0x0000000141D27934
extern bool g_0000000141DE56A5;   // 0x0000000141DE56A5
extern bool g_0000000141E759A4;   // 0x0000000141E759A4

// Finds the named descendant when its type is, or derives from, the text box's.
inline Panel_140607800* FindTextBox(Widget* pPanel, const char* szName)
{
    Widget* pChild = reinterpret_cast<Widget*>(UI_FindDescendantByName(reinterpret_cast<Object_00000001405F7C10*>(pPanel), szName));
    if (pChild)
    {
        WidgetType* pWanted = sub_00000001406063D0();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return static_cast<Panel_140607800*>(pChild);
        }
    }
    return nullptr;
}

inline bool Any(bool a, bool b) { return b ? true : a; }

// Sets up the title screen: shows the build version and the two prompts' first state, then updates its active children.
// 0x0000000140CB0D10
void sub_0000000140CB0D10(Panel_140CB0D10* pPanel)
{
    g_0000000141D27934 = 1;
    const int nPipe = sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140141D70()));
    const bool bSkip = nPipe ? true : g_0000000141DE56A5;
    Widget* pBox = pPanel->p170;
    pPanel->b168 = false;
    g_0000000141DE56A5 = bSkip;
    if (pBox)
    {
        pBox->SetEnabled(true);
        pPanel->p170->SetVisible(true);
    }
    if (Panel_140607800* pVersion = FindTextBox(pPanel, "BuildVersionTextBox"))
    {
        sub_00000001400648B0(pVersion->tText, "3.4.95032", Length(9));
        pVersion->sub_0000000140607800();
    }
    if (Panel_140607800* pPrompt = FindTextBox(pPanel, "InputPrompt"))
    {
        pPrompt->SetEnabled(false);
        pPrompt->SetVisible(false);
    }
    if (Panel_140607800* pPrompt = FindTextBox(pPanel, "LoadingPrompt"))
    {
        pPrompt->SetEnabled(false);
        pPrompt->SetVisible(false);
    }
    Widget** ppChild = pPanel->begin;
    Widget** ppEnd = ppChild + pPanel->count;
    g_0000000141E759A4 = true;
    for (; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Update();
    }
}
