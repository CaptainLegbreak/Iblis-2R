// iblis: std:c++17
// The imbue panel's messages: confirming, closing, and clicks, keys or controller buttons that it takes as its own.
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct Point
{
    int x;
    int y;
};
struct UI
{
    char pad00[0xB8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    struct Group_1401660D0* group;                  // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual bool Contains(Point tPoint);    // +0x40
};
struct Group_1401660D0
{
    char pad000[0x170];
    Widget* pTop;                           // 0x170
};
struct Input_1401660D0
{
    int nBinding;                           // 0x00
    int x;                                  // 0x04
    int y;                                  // 0x08
    int nC;                                 // 0x0C
    int nButton;                            // 0x10

    Point GetPosition() const { return {x, y}; }
};
struct Event_1401660D0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    Input_1401660D0* pInput;                        // 0x10
};
void sub_00000001401655A0();   // 0x00000001401655A0
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
const char* sub_000000014008FF60(int);   // 0x000000014008FF60
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0

inline Widget* FindOpen_1401660D0(int nPanel)
{
    return g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, sub_000000014008FF60(nPanel)) : nullptr;
}
inline bool OnClick_1401660D0(Widget* pPanel, Input_1401660D0* pInput)
{
    if (pPanel->Contains({pInput->x, pInput->y}))
        return false;
    return g_0000000141E076A8->group->pTop != FindOpen_1401660D0(1);
}

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void*, const void*, unsigned long long);   // 0x00000001414E2EA0
// One line of a dialog.
struct DialogLine_140164DD0
{
    char szText[0x78];                      // 0x00
    unsigned long long n78;                 // 0x78
    void* pfnAction;                        // 0x80
    int n88;                                // 0x88
};
struct Request_140164DD0
{
    char pad00[0x1C];
    int nLines;                             // 0x1C
    char pad20[0x10];
    DialogLine_140164DD0 aLines[10];        // 0x30
};
Request_140164DD0* sub_0000000140164DD0(int nX, int nY, void* pArg3, void* pArg4, int nFlag);   // 0x0000000140164DD0
// iblis: differs it returns the dialog that it opens
bool sub_00000001401455C0();   // 0x00000001401455C0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
extern void* g_00000001419018F8;   // 0x00000001419018F8
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
struct Unit;
struct Unit_1400D95C0;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_00000001400B5040(int nArg, Unit_1400D95C0* pUnit, int nX, int nY);   // 0x00000001400B5040
void sub_0000000140149530(int nItemId);   // 0x0000000140149530
extern int g_PlayerIndex;   // 0x0000000141DD2314
static int g_0000000141DEBE60;   // 0x0000000141DEBE60
extern int g_0000000141DEBE64;   // 0x0000000141DEBE64
extern int g_0000000141DEBE68;   // 0x0000000141DEBE68
extern int g_0000000141DEBE6C;   // 0x0000000141DEBE6C
extern void* g_0000000141DEBE70;   // 0x0000000141DEBE70

__forceinline void AddLine(Request_140164DD0* pDialog, const char* szText, unsigned long long n78, void* pfnAction, int n88)
{
    DialogLine_140164DD0& tLine = pDialog->aLines[pDialog->nLines++]; DialogLine_140164DD0* pLine = &tLine; 
    pLine->n78 = n78;
    pLine->pfnAction = pfnAction;
    pLine->n88 = n88;
    const unsigned long long nText = strlen(szText); const unsigned long long nLength = nText < 0x77 ? nText : 0x77;
    memcpy(pLine->szText, szText, nLength);
    pLine->szText[nLength] = 0; pLine->szText[0x77] = 0;
}
// Starts the imbue: opens the dialog that says so and tells the server.
inline void Confirm_1401660D0()
{
    if (g_0000000141DEBE64 != 2)
        return;
    SOUNDINST_PlaySound(2, nullptr, nullptr, nullptr, false);
    Request_140164DD0* pDialog = sub_0000000140164DD0(0x96, 0x82, reinterpret_cast<void*>(sub_00000001401455C0), nullptr, 0);
    g_0000000141DEBE70 = pDialog;
    AddLine(pDialog, static_cast<const char*>(sub_0000000140477C70(0xD19, g_00000001419018F8)), 1, nullptr, 0);
    g_0000000141DEBE64 = 3; if (!g_0000000141DEBE60)
        sub_00000001400B5040(0x41, reinterpret_cast<Unit_1400D95C0*>(sub_000000014006B290(g_PlayerIndex)), 2, g_0000000141DEBE68);
    else
        sub_0000000140149530(g_0000000141DEBE6C);
}
// 0x00000001401660D0
void sub_00000001401660D0(Widget* pPanel, Event_1401660D0* pEvent)
{
    bool bHandled = false;
    const unsigned long long nPanelMessage = HashName("ImbueItemPanelMessage");
    if (pEvent->nTarget == nPanelMessage)
    {
        switch (pEvent->nEvent)
        {
        case 0x5E8250FB85D64C23ULL:         // "Close"
            sub_00000001401655A0();
            bHandled = true;
            break;
        case 0xB85774DC5D18FF0FULL:         // "Confirm"
            Confirm_1401660D0();
            bHandled = true;
            break;
        }
    }
    else if (pEvent->nTarget == HashName("InputMessage"))
    {
        Input_1401660D0* pInput = pEvent->pInput;
        switch (pEvent->nEvent)
        {
        case 0x02D5172CAC7C938CULL:         // "RightMouseButtonDown"
        case 0xBDF8DAFF2E44666FULL:         // "LeftMouseButtonDown"
            bHandled = OnClick_1401660D0(pPanel, pInput);
            break;
        case 0x1E439768F7DD4594ULL:         // "ControllerActionBegin"
            if (!(g_0000000141E076A8 && g_0000000141E076A8->pending))
            {
                switch (pInput->nButton)
                {
                case 5:
                    sub_00000001405FECC0(reinterpret_cast<Object_140C4D2B0*>(pPanel));
                    bHandled = true;
                    break;
                case 23:
                    if (g_0000000141DEBBA8 != 5)
                    {
                        sub_00000001401655A0();
                        bHandled = true;
                    }
                    break;
                }
            }
            break;
        case 0x4969A1819CF7201AULL:         // "BindingDown"
            if (pInput->nBinding == 0x3B || (pInput->nBinding >= 0x3F && pInput->nBinding <= 0x42))
                bHandled = true;
            break;
        }
    }
    if (bHandled)
    {
        if (g_0000000141E076A8)
            g_0000000141E076A8->pending = true;
    }
    else
        sub_00000001405F7FA0(pPanel, pEvent);
}
