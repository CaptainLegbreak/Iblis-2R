// Panel refresh: keeps the "Confirm" child (when it has the expected widget type) and, when found, resets its text and
// redraws it; clears the pending word, stamps the current time in nanoseconds, then runs the base step.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const struct { unsigned long long v; } nWhole = { nCounter / nFrequency };
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole.v * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;   // 0x10
};

struct Widget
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
    virtual WidgetType* type() = 0;   // 0x58
};

struct Button_140D3DFD0 : Widget
{
    char pad0x008[0x718 - 0x8];
    char tRedraw[0x7A0 - 0x718];      // 0x718
    char tText[0x990 - 0x7A0];        // 0x7A0
    const char* szDefault;                // 0x990
    unsigned long long nDefault;            // 0x998
};

struct Panel_140D3DFD0 : Widget
{
    char pad0x008[0x208 - 0x8];
    Button_140D3DFD0* pConfirm;       // 0x208
    bool bPending;                    // 0x210
    bool bPressed;                    // 0x211
    char pad0x212[6];
    unsigned long long nTime;         // 0x218
};

extern const char g_000000014171EA38[];   // 0x000000014171EA38
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrapper ignores it
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
};
void sub_0000000140675870(Panel_140D3DFD0* pPanel);   // 0x0000000140675870
// iblis: differs this unit's own types for the same values

template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140D3DFD0(Panel_140D3DFD0* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        struct { WidgetType* v; } pExpected = { pfnType() };
        for (struct { WidgetType* v; } pType = { pChild->type() }; pType.v; pType.v = pType.v->parent)
        {
            if (pType.v == pExpected.v)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140D3DFD0
void sub_0000000140D3DFD0(Panel_140D3DFD0* pPanel)
{
    Button_140D3DFD0* pConfirm = (Button_140D3DFD0*)FindTyped_140D3DFD0<sub_000000014066C0A0>(pPanel, g_000000014171EA38);
    if (pConfirm)
    {
        pPanel->pConfirm = pConfirm;
        sub_0000000140069E00(pConfirm->tText, pConfirm->szDefault, pConfirm->nDefault);
        ((Panel_1406770C0*)pConfirm->tRedraw)->sub_00000001406770C0();
    }
    else
        pPanel->pConfirm = nullptr;
    pPanel->bPending = false;
    pPanel->bPressed = false;
    pPanel->nTime = TIME_GetNanoseconds();
    sub_0000000140675870(pPanel);
}
