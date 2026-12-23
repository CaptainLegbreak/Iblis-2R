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
void sub_0000000140069E00(void* pString, const char* pText, Length nLength);   // 0x0000000140069E00
// iblis: differs the length is passed as a one-member class

struct Panel_1406770C0 : Widget
{
    char unk0x68[0x88 - 0x68];
    char tText[0x28];                       // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
};

struct Panel_140D33AB0 : Widget
{
    char unk0x68[0x168 - 0x68];
    bool b168;                              // 0x168
    Widget* p170;                           // 0x170
};

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_0000000140170510();   // 0x0000000140170510
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs its result, which the original keeps in eax, is used here
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90

extern int g_0000000141E16BB4;   // 0x0000000141E16BB4
extern bool g_0000000141ED497D;   // 0x0000000141ED497D
extern bool g_0000000141F64C14;   // 0x0000000141F64C14

// Finds the named descendant when its type is, or derives from, the text box's.
inline Panel_1406770C0* FindTextBox(Widget* pPanel, const char* szName)
{
    Widget* pChild = reinterpret_cast<Widget*>(UI_FindDescendantByName(reinterpret_cast<Object_0000000140667550*>(pPanel), szName));
    if (pChild)
    {
        WidgetType* pWanted = sub_0000000140675C90();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return static_cast<Panel_1406770C0*>(pChild);
        }
    }
    return nullptr;
}

inline bool Any(bool a, bool b) { return b ? true : a; }

// Sets up the title screen: shows the build version and the two prompts' first state, then updates its active children.
// 0x0000000140D33AB0
void sub_0000000140D33AB0(Panel_140D33AB0* pPanel)
{
    g_0000000141E16BB4 = 1;
    const int nPipe = sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_0000000140170510()));
    const bool bSkip = nPipe ? true : g_0000000141ED497D;
    Widget* pBox = pPanel->p170;
    pPanel->b168 = false;
    g_0000000141ED497D = bSkip;
    if (pBox)
    {
        pBox->SetEnabled(true);
        pPanel->p170->SetVisible(true);
    }
    if (Panel_1406770C0* pVersion = FindTextBox(pPanel, "BuildVersionTextBox"))
    {
        sub_0000000140069E00(pVersion->tText, "3.4.95032", Length(9));
        pVersion->sub_00000001406770C0();
    }
    if (Panel_1406770C0* pPrompt = FindTextBox(pPanel, "InputPrompt"))
    {
        pPrompt->SetEnabled(false);
        pPrompt->SetVisible(false);
    }
    if (Panel_1406770C0* pPrompt = FindTextBox(pPanel, "LoadingPrompt"))
    {
        pPrompt->SetEnabled(false);
        pPrompt->SetVisible(false);
    }
    Widget** ppChild = pPanel->begin;
    Widget** ppEnd = ppChild + pPanel->count;
    g_0000000141F64C14 = true;
    for (; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Update();
    }
}
