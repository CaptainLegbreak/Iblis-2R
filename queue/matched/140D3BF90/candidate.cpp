#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140D3BF90
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D3BF90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D3BF90* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140D3BF90* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D3BF90*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
};
struct Widget_140656180;
Widget_140656180* sub_00000001404C3C50(StringView_1401EB9D0 tName);   // 0x00000001404C3C50
// iblis: differs the name is passed by value (a copy the caller makes), and the localized text is returned
void sub_0000000140656180(Widget_140656180* pWidget);   // 0x0000000140656180

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_0000000140688240();   // 0x0000000140688240
EnumType_000000014014D5A0* sub_000000014066C0A0();   // 0x000000014066C0A0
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
    virtual EnumType_000000014014D5A0* GetType();
    virtual void SetProgress(float fRatio, bool bManual);
};
struct Control : Widget
{
    char unk0x08[0x57A - 0x08];
    bool inactive;                              // 0x57A
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050
struct Owner_688CF0;
void sub_0000000140688CF0(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140688CF0
struct Element_140D3DA50;
Widget* sub_0000000140D3DA50(Widget* pRoot);   // 0x0000000140D3DA50
// iblis: differs the element is a widget here (its slot 12 sets the scroll position)

__forceinline bool IsA_140D3BF90(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

inline void ClosePanel_140D3BF90(const char* pName, unsigned long long nSize)
{
    auto nAction = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
    auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Event_140D3BF90 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), pName, nSize);
    tEvent.bFlag = true;
    Send(&tEvent);
}

struct EulaModal_140D3C400 : Widget
{
};
void sub_0000000140D3C400(EulaModal_140D3C400* pModal);   // 0x0000000140D3C400
struct Screen_140D3C5D0;
void sub_0000000140D3C5D0(Screen_140D3C5D0* pScreen);   // 0x0000000140D3C5D0
struct Owner_140D3C350;
void sub_0000000140D3C6B0(Owner_140D3C350* pOwner);   // 0x0000000140D3C6B0
struct HWND__;
extern void* g_0000000141F26598;   // 0x0000000141F26598
// iblis: differs the same global, seen through the types this unit names
extern "C" __declspec(dllimport) int __stdcall ShowWindow(HWND__* hWnd, int nCmdShow);
void sub_0000000140BBA110(void* pUnused, const char* pText);   // 0x0000000140BBA110
struct WidgetEvent140D55350
{
    unsigned long long id;      // 0x00
    unsigned long long subId;   // 0x08
    const char* pText;          // 0x10
    bool bShowText;             // 0x18
};
void sub_0000000140675550(Widget* panel, WidgetEvent140D55350* event);   // 0x0000000140675550
struct ControllerAction_140D3BF90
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
// 0x0000000140D3BF90
void sub_0000000140D3BF90(EulaModal_140D3C400* pModal, WidgetEvent140D55350* pEvent)
{
    switch (pEvent->id)
    {
    case 0x4AE067C6248B6042ull:
        if (pEvent->subId == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
        {
            if (g_0000000141EF6910 && g_0000000141EF6910->pending)
                break;
            int nAction = reinterpret_cast<ControllerAction_140D3BF90*>(const_cast<char*>(pEvent->pText))->nAction;
            if (nAction == 0x17)
            {
                sub_0000000140D3C5D0((Screen_140D3C5D0*)pModal);
            }
            else if (nAction == 0)
            {
                Control* pAccept = (Control*)UI_FindDescendantByName(pModal, "Accept");
                if (pAccept && IsA_140D3BF90(pAccept, sub_000000014066C0A0()) && !pAccept->inactive)
                    sub_0000000140D3C400(pModal);
            }
            else
            {
                break;
            }
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
            return;
        }
        break;
    case 0x26F22FB9192AD8F6ull:
    {
        unsigned long long nAccept = sub_00000001400649B0("ccept", 0xaf63fc4c860222ecull);
        unsigned long long nButton = pEvent->subId;
        if (nButton == nAccept)
        {
            sub_0000000140D3C400(pModal);
            return;
        }
        if (nButton == sub_00000001400649B0("ecline", 0xaf63f94c86021dd3ull))
        {
            sub_0000000140D3C5D0((Screen_140D3C5D0*)pModal);
            return;
        }
        if (nButton == sub_00000001400649B0("penLink", 0xaf64024c86022d1eull))
        {
            const char* pText = pEvent->pText && pEvent->bShowText ? pEvent->pText : nullptr;
            sub_0000000140BBA110((void*)pText, pText);
            ShowWindow((HWND__*)g_0000000141F26598, 6);
        }
        return;
    }
    case 0x0DE12ED29786F15Bull:
    {
        unsigned long long nInput = sub_00000001400649B0("nputMethodChanged", 0xaf64044c86023084ull);
        unsigned long long nChange = pEvent->subId;
        if (nChange == nInput)
            ClosePanel_140D3BF90("EULAModal", sizeof("EULAModal"));
        else if (nChange == sub_00000001400649B0("esolutionChanged", 0xaf640f4c86024335ull))
            sub_0000000140D3C6B0((Owner_140D3C350*)pModal);
        break;
    }
    }
    sub_0000000140675550(pModal, pEvent);
}
