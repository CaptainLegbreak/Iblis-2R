#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140CB8B80
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CB8B80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CB8B80* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_140CB8B80* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CB8B80*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
};
struct Widget_1405E6850;
Widget_1405E6850* sub_0000000140477D70(StringView_1401A9400 tName);   // 0x0000000140477D70
// iblis: differs the name is passed by value (a copy the caller makes), and the localized text is returned
void sub_00000001405E6850(Widget_1405E6850* pWidget);   // 0x00000001405E6850

struct EnumType_0000000140122310
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_0000000140122310* pBase;           // 0x10
};
EnumType_0000000140122310* sub_0000000140618850();   // 0x0000000140618850
EnumType_0000000140122310* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs returns the class's type descriptor, which this caller compares against

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();
    virtual void SetProgress(float fRatio, bool bManual);
};
struct Control : Widget
{
    char unk0x08[0x57A - 0x08];
    bool inactive;                              // 0x57A
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710
struct Owner_688CF0;
void sub_0000000140619300(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140619300
struct Element_140CBA640;
Widget* sub_0000000140CBA640(Widget* pRoot);   // 0x0000000140CBA640
// iblis: differs the element is a widget here (its slot 12 sets the scroll position)

__forceinline bool IsA_140CB8B80(Widget* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

inline void ClosePanel_140CB8B80(const char* pName, unsigned long long nSize)
{
    auto nAction = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
    auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Event_140CB8B80 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), pName, nSize);
    tEvent.bFlag = true;
    Send(&tEvent);
}

struct EulaModal_140CB8FF0 : Widget
{
};
void sub_0000000140CB8FF0(EulaModal_140CB8FF0* pModal);   // 0x0000000140CB8FF0
struct Screen_140CB91C0;
void sub_0000000140CB91C0(Screen_140CB91C0* pScreen);   // 0x0000000140CB91C0
struct Owner_140CB8F40;
void sub_0000000140CB92A0(Owner_140CB8F40* pOwner);   // 0x0000000140CB92A0
struct HWND__;
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328
extern "C" __declspec(dllimport) int __stdcall ShowWindow(HWND__* hWnd, int nCmdShow);
void sub_0000000140B40060(void* pUnused, const char* pText);   // 0x0000000140B40060
struct WidgetEvent140CD10F0
{
    unsigned long long id;      // 0x00
    unsigned long long subId;   // 0x08
    const char* pText;          // 0x10
    bool bShowText;             // 0x18
};
void sub_0000000140605CA0(Widget* panel, WidgetEvent140CD10F0* event);   // 0x0000000140605CA0
struct ControllerAction_140CB8B80
{
    char unk0x00[0x10];
    int nAction;                                // 0x10
};
struct UI
{
    char unk0x00[0xB8];
    bool pending;                               // 0xB8
};

// Message handler of the licence modal: controller Accept or Back, the Accept, Decline and Open link buttons, and
// closing the modal when the input method changes or re-laying it out when the resolution does.
// 0x0000000140CB8B80
void sub_0000000140CB8B80(EulaModal_140CB8FF0* pModal, WidgetEvent140CD10F0* pEvent)
{
    switch (pEvent->id)
    {
    case 0x4AE067C6248B6042ull:
        if (pEvent->subId == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
        {
            if (g_0000000141E076A8 && g_0000000141E076A8->pending)
                break;
            int nAction = reinterpret_cast<ControllerAction_140CB8B80*>(const_cast<char*>(pEvent->pText))->nAction;
            if (nAction == 0x17)
            {
                sub_0000000140CB91C0((Screen_140CB91C0*)pModal);
            }
            else if (nAction == 0)
            {
                Control* pAccept = (Control*)UI_FindDescendantByName(pModal, "Accept");
                if (pAccept && IsA_140CB8B80(pAccept, sub_00000001405FC760()) && !pAccept->inactive)
                    sub_0000000140CB8FF0(pModal);
            }
            else
            {
                break;
            }
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
            return;
        }
        break;
    case 0x26F22FB9192AD8F6ull:
    {
        unsigned long long nAccept = sub_000000014005FAB0("ccept", 0xaf63fc4c860222ecull);
        unsigned long long nButton = pEvent->subId;
        if (nButton == nAccept)
        {
            sub_0000000140CB8FF0(pModal);
            return;
        }
        if (nButton == sub_000000014005FAB0("ecline", 0xaf63f94c86021dd3ull))
        {
            sub_0000000140CB91C0((Screen_140CB91C0*)pModal);
            return;
        }
        if (nButton == sub_000000014005FAB0("penLink", 0xaf64024c86022d1eull))
        {
            const char* pText = pEvent->pText && pEvent->bShowText ? pEvent->pText : nullptr;
            sub_0000000140B40060((void*)pText, pText);
            ShowWindow(g_0000000141E37328, 6);
        }
        return;
    }
    case 0x0DE12ED29786F15Bull:
    {
        unsigned long long nInput = sub_000000014005FAB0("nputMethodChanged", 0xaf64044c86023084ull);
        unsigned long long nChange = pEvent->subId;
        if (nChange == nInput)
            ClosePanel_140CB8B80("EULAModal", sizeof("EULAModal"));
        else if (nChange == sub_000000014005FAB0("esolutionChanged", 0xaf640f4c86024335ull))
            sub_0000000140CB92A0((Owner_140CB8F40*)pModal);
        break;
    }
    }
    sub_0000000140605CA0(pModal, pEvent);
}
