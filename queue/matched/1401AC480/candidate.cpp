union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
#include "D2R/Allocator.h"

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

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
static char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrappers ignore it
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs this caller compares the returned type pointer with each widget ancestor
struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
};
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

// A message to send: where it goes, which it is, and its data, which it owns.
struct Message_1401AC480
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18

    __forceinline Message_1401AC480& operator=(Message_1401AC480&& tOther)
    {
        nManager = tOther.nManager;
        nEvent = tOther.nEvent;
        void* const pNew = tOther.pData;
        tOther.pData = nullptr;
        void* const pOld = pData;
        pData = pNew;
        if (pOld)
            reinterpret_cast<IAllocator*>(&g_0000000141998D18)->Free(pOld);
        bFlag = tOther.bFlag;
        return *this;
    }
};
struct Button_1401AC480
{
    char unk000[0x558];
    Message_1401AC480 tMessage;             // 0x558
};
struct Dialog_1401AC480
{
    char unk000[0x170];
    Message_1401AC480 tMessage;             // 0x170
    unsigned long long nShown;              // 0x190
    bool bActive;                           // 0x198

    void sub_00000001401AC480(const char* szPrompt, Message_1401AC480&& tConfirm);
};

inline unsigned long long Length(const char* szText) { return *szText ? strlen(szText) : 0; }
inline Widget* FindText(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_00000001406063D0();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}
inline Widget* FindButton(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_00000001405FC760();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// Opens a confirmation dialog: its text, and the message that confirming sends.
// 0x00000001401AC480
void Dialog_1401AC480::sub_00000001401AC480(const char* szPrompt, Message_1401AC480&& tConfirm)
{
    bActive = true;
    nShown = TIME_GetNanoseconds();
    if (!g_0000000141DCF25F)
    {
        if (Widget* pButton = FindButton(reinterpret_cast<Widget*>(this), "Confirm"))
            reinterpret_cast<Button_1401AC480*>(pButton)->tMessage = static_cast<Message_1401AC480&&>(tConfirm);
    }
    else
        tMessage = static_cast<Message_1401AC480&&>(tConfirm);
    if (Widget* pText = FindText(reinterpret_cast<Widget*>(this), "Prompt"))
    {
        reinterpret_cast<String_1400357E0*>(reinterpret_cast<char*>(pText) + 0x88)->assign(szPrompt, Length(szPrompt));
        reinterpret_cast<Panel_140607800*>(pText)->sub_0000000140607800();
    }
}
