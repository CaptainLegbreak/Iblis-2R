union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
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

extern char g_0000000141A87F18[];   // 0x0000000141A87F18
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs this caller drops the returned string and passes the text and its length as two plain arguments
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrappers ignore it
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs this caller compares the returned type pointer with each widget ancestor
struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
};
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

// A message to send: where it goes, which it is, and its data, which it owns.
struct Message_1401EEB50
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18

    __forceinline Message_1401EEB50& operator=(Message_1401EEB50&& tOther)
    {
        nManager = tOther.nManager;
        nEvent = tOther.nEvent;
        void* const pNew = tOther.pData;
        tOther.pData = nullptr;
        void* const pOld = pData;
        pData = pNew;
        if (pOld)
            reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pOld);
        bFlag = tOther.bFlag;
        return *this;
    }
};
struct Button_1401EEB50
{
    char unk000[0x558];
    Message_1401EEB50 tMessage;             // 0x558
};
struct Dialog_1401EEB50
{
    char unk000[0x170];
    Message_1401EEB50 tMessage;             // 0x170
    unsigned long long nShown;              // 0x190
    bool bActive;                           // 0x198

    void sub_00000001401EEB50(const char* szPrompt, Message_1401EEB50&& tConfirm);
};

inline unsigned long long Length(const char* szText) { return *szText ? strlen(szText) : 0; }
inline Widget* FindText(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_0000000140675C90();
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
        WidgetType* pExpected = sub_000000014066C0A0();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// Opens a confirmation dialog: its text, and the message that confirming sends.
// 0x00000001401EEB50
void Dialog_1401EEB50::sub_00000001401EEB50(const char* szPrompt, Message_1401EEB50&& tConfirm)
{
    bActive = true;
    nShown = TIME_GetNanoseconds();
    if (!g_0000000141EBE4B7)
    {
        if (Widget* pButton = FindButton(reinterpret_cast<Widget*>(this), "Confirm"))
            reinterpret_cast<Button_1401EEB50*>(pButton)->tMessage = static_cast<Message_1401EEB50&&>(tConfirm);
    }
    else
        tMessage = static_cast<Message_1401EEB50&&>(tConfirm);
    if (Widget* pText = FindText(reinterpret_cast<Widget*>(this), "Prompt"))
    {
        sub_0000000140069E00(reinterpret_cast<char*>(pText) + 0x88, szPrompt, Length(szPrompt));
        reinterpret_cast<Panel_1406770C0*>(pText)->sub_00000001406770C0();
    }
}
