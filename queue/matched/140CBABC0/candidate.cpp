// Panel refresh: keeps the "Confirm" child (when it has the expected widget type) and, when found, resets its text and
// redraws it; clears the pending word, stamps the current time in nanoseconds, then runs the base step.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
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

struct Button_140CBABC0 : Widget
{
    char pad0x008[0x718 - 0x8];
    char tRedraw[0x7A0 - 0x718];      // 0x718
    char tText[0x990 - 0x7A0];        // 0x7A0
    const char* szDefault;                // 0x990
    unsigned long long nDefault;            // 0x998
};

struct Panel_140CBABC0 : Widget
{
    char pad0x008[0x208 - 0x8];
    Button_140CBABC0* pConfirm;       // 0x208
    bool bPending;                    // 0x210
    bool bPressed;                    // 0x211
    char pad0x212[6];
    unsigned long long nTime;         // 0x218
};

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrapper ignores it
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
};
void sub_0000000140605FC0(Panel_140CBABC0* pPanel);   // 0x0000000140605FC0
// iblis: differs this unit's own types for the same values

template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140CBABC0(Panel_140CBABC0* pPanel, const char* szName)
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

// 0x0000000140CBABC0
void sub_0000000140CBABC0(Panel_140CBABC0* pPanel)
{
    Button_140CBABC0* pConfirm = (Button_140CBABC0*)FindTyped_140CBABC0<sub_00000001405FC760>(pPanel, "Confirm");
    if (pConfirm)
    {
        pPanel->pConfirm = pConfirm;
        sub_00000001400648B0(pConfirm->tText, pConfirm->szDefault, pConfirm->nDefault);
        ((Panel_140607800*)pConfirm->tRedraw)->sub_0000000140607800();
    }
    else
        pPanel->pConfirm = nullptr;
    pPanel->bPending = false;
    pPanel->bPressed = false;
    pPanel->nTime = TIME_GetNanoseconds();
    sub_0000000140605FC0(pPanel);
}
