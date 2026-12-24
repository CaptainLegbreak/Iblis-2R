#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140CB8FF0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CB8FF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CB8FF0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_140CB8FF0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CB8FF0*>(g_0000000141E076A8);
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
bool sub_0000000140C06250(unsigned long long index, unsigned char value);   // 0x0000000140C06250
void sub_0000000140C06300();   // 0x0000000140C06300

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

__forceinline bool IsA_140CB8FF0(Widget* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

inline void ClosePanel_140CB8FF0(const char* pName, unsigned long long nSize)
{
    auto nAction = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
    auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Event_140CB8FF0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), pName, nSize);
    tEvent.bFlag = true;
    Send(&tEvent);
}

inline Widget_1405E6850* Localize_140CB8FF0(const char* pKey, unsigned long long nSize)
{
    StringView_1401A9400 tKey;
    tKey.pData = pKey;
    tKey.nSize = nSize;
    return sub_0000000140477D70(tKey);
}

struct Owner_140CB8F40;
void sub_0000000140CB8F40(Owner_140CB8F40* pOwner);   // 0x0000000140CB8F40
struct EulaModal_140CB8FF0 : Widget
{
    char unk0x08[0x1A0 - 0x08];
    unsigned long long nPages;                  // 0x1A0
    unsigned long long nIndex;                  // 0x1A8
};

// Accepts the current page of the licence modal and moves to the next one. After the last page it closes the modal
// and shows the please-wait box; otherwise it scrolls back to the top, disables Accept and shows the next page.
// 0x0000000140CB8FF0
void sub_0000000140CB8FF0(EulaModal_140CB8FF0* pModal)
{
    sub_0000000140C06250(pModal->nIndex, true);
    ++pModal->nIndex;
    if (pModal->nIndex == pModal->nPages)
    {
        sub_0000000140C06300();
        ClosePanel_140CB8FF0("EULAModal", sizeof("EULAModal"));
        sub_00000001405E6850(Localize_140CB8FF0("strBNPleaseWait", 15));
        return;
    }
    Widget* pScroll = UI_FindDescendantByName(pModal, "ScrollController");
    if (pScroll && IsA_140CB8FF0(pScroll, sub_0000000140618850()))
        sub_0000000140619300((Owner_688CF0*)pScroll, 0.0f, true);
    Widget* pText = sub_0000000140CBA640(pModal);
    if (pText)
        pText->SetProgress(0.0f, false);
    Control* pAccept = (Control*)UI_FindDescendantByName(pModal, "Accept");
    if (pAccept && IsA_140CB8FF0(pAccept, sub_00000001405FC760()))
    {
        pAccept->inactive = true;
        sub_00000001405FE710(pAccept);
    }
    sub_0000000140CB8F40((Owner_140CB8F40*)pModal);
}
