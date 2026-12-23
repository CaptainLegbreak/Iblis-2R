#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140D3C400
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D3C400
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D3C400* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140D3C400* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D3C400*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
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
bool sub_0000000140C81B80(unsigned long long index, unsigned char value);   // 0x0000000140C81B80
void sub_0000000140C81C30();   // 0x0000000140C81C30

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

__forceinline bool IsA_140D3C400(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

inline void ClosePanel_140D3C400(const char* pName, unsigned long long nSize)
{
    auto nAction = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
    auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Event_140D3C400 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), pName, nSize);
    tEvent.bFlag = true;
    Send(&tEvent);
}

inline Widget_140656180* Localize_140D3C400(const char* pKey, unsigned long long nSize)
{
    StringView_1401EB9D0 tKey;
    tKey.pData = pKey;
    tKey.nSize = nSize;
    return sub_00000001404C3C50(tKey);
}

struct Owner_140D3C350;
void sub_0000000140D3C350(Owner_140D3C350* pOwner);   // 0x0000000140D3C350
struct EulaModal_140D3C400 : Widget
{
    char unk0x08[0x1A0 - 0x08];
    unsigned long long nPages;                  // 0x1A0
    unsigned long long nIndex;                  // 0x1A8
};

// Accepts the current page of the licence modal and moves to the next one. After the last page it closes the modal
// and shows the please-wait box; otherwise it scrolls back to the top, disables Accept and shows the next page.
// 0x0000000140D3C400
void sub_0000000140D3C400(EulaModal_140D3C400* pModal)
{
    sub_0000000140C81B80(pModal->nIndex, true);
    ++pModal->nIndex;
    if (pModal->nIndex == pModal->nPages)
    {
        sub_0000000140C81C30();
        ClosePanel_140D3C400("EULAModal", sizeof("EULAModal"));
        sub_0000000140656180(Localize_140D3C400("strBNPleaseWait", 15));
        return;
    }
    Widget* pScroll = UI_FindDescendantByName(pModal, "ScrollController");
    if (pScroll && IsA_140D3C400(pScroll, sub_0000000140688240()))
        sub_0000000140688CF0((Owner_688CF0*)pScroll, 0.0f, true);
    Widget* pText = sub_0000000140D3DA50(pModal);
    if (pText)
        pText->SetProgress(0.0f, false);
    Control* pAccept = (Control*)UI_FindDescendantByName(pModal, "Accept");
    if (pAccept && IsA_140D3C400(pAccept, sub_000000014066C0A0()))
    {
        pAccept->inactive = true;
        sub_000000014066E050(pAccept);
    }
    sub_0000000140D3C350((Owner_140D3C350*)pModal);
}
