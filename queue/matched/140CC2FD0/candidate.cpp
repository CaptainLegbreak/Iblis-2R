#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CC2FD0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CC2FD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CC2FD0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CC2FD0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CC2FD0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_0000000140689550();   // 0x0000000140689550
// iblis: differs this caller compares the returned type with the widget's type chain
EnumType_000000014014D5A0* sub_00000001406B5A30();   // 0x00000001406B5A30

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
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A9650();   // 0x00000001400A9650
Setting_00000001400A4060* sub_00000001400A9770();   // 0x00000001400A9770
void sub_0000000140824160(void* pObject, int nInput);   // 0x0000000140824160
// iblis: differs this caller passes the setting it got back
void sub_000000014068A5E0(Widget* pTabs, int nIndex);   // 0x000000014068A5E0
// iblis: differs this caller passes the found widget
void sub_00000001406B6360(Widget* pThis, int nValue, bool bManual, bool bNotify);   // 0x00000001406B6360
// iblis: differs this caller passes the found widget

inline bool IsA(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

struct ColorBlindPanel_140CC2FD0 : Widget
{
    char unk0x008[0x1E8 - 0x8];
    int nMode;                              // 0x1E8
    int nStrength;                          // 0x1EC
};

// Applies the chosen color blind mode and strength to the settings and to their controls, then unloads the
// calibration panel.
// 0x0000000140CC2FD0
void sub_0000000140CC2FD0(ColorBlindPanel_140CC2FD0* pPanel)
{
    sub_0000000140824160(sub_00000001400A9650(), pPanel->nMode);
    Widget* pMode = UI_FindDescendantByName(pPanel, "ColorBlindMode");
    if (pMode)
    {
        EnumType_000000014014D5A0* pWanted = sub_0000000140689550();
        if (IsA(pMode, pWanted))
            sub_000000014068A5E0(pMode, pPanel->nMode);
    }
    sub_0000000140824160(sub_00000001400A9770(), pPanel->nStrength);
    Widget* pStrength = UI_FindDescendantByName(pPanel, "ColorBlindStrength");
    if (pStrength)
    {
        EnumType_000000014014D5A0* pWanted = sub_00000001406B5A30();
        if (IsA(pStrength, pWanted))
            sub_00000001406B6360(pStrength, pPanel->nStrength, true, true);
    }
    auto nAction = HashName("UnloadPanel");
    auto nTarget = HashName("PanelManager");
    Event_140CC2FD0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ColorBlindCalibrationPanel", sizeof("ColorBlindCalibrationPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
}
