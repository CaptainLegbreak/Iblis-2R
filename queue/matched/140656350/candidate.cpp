#include "D2R/Allocator.h"

__declspec(noalias) unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
// noalias: the link had this function's body and knew that it changes nothing the caller reads
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
extern char g_0000000141998D18[];   // 0x0000000141998D18
// iblis: differs the others declare it as IAllocator_0000000141527E90, this function needs the members

struct Event_140656350
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140656350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140656350* pMessage);
};

struct Focus_140656350
{
    char pad0x00[0x190];
    void* pFocused;                         // 0x190
};
struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
    char pad0xB9[0x17];
    Focus_140656350* group;                // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_140656350* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140656350*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141998D18)->Free(pMessage->pData);
}

extern void* g_0000000141E07B48;   // 0x0000000141E07B48
// iblis: differs the others declare it as Widget_1406569E0*, this function needs the members

struct Input_140656350
{
    char pad0x00[0x10];
    int nKey;                               // 0x10
};
struct Widget_1406569E0
{
    char pad000[0x1A0];
    struct Option_140656350* pOption;       // 0x1A0
};
struct Option_140656350
{
    char pad000[0x148];
    int nIndex;                             // 0x148
};
struct Receiver_140656350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Receive(Event_140656350* pMessage);
};
struct Screen_1406562A0
{
    char unk0x000[0xA88];
    Receiver_140656350 tListener;           // 0xA88
    char unk0xA90[0xE60 - 0xA90];
    Event_140656350 tOnChange;              // 0xE60
    char unk0xE80[0x3594 - 0xE80];
    int nOptions;                           // 0x3594
    int nSelected;                          // 0x3598
};
Widget_1406569E0* sub_00000001406569E0(Widget_1406569E0* root);   // 0x00000001406569E0
void sub_0000000140656890(Screen_1406562A0* pScreen, int nMode);   // 0x0000000140656890
void* sub_0000000140604180(void* pThis, unsigned __int64* pTypeId);   // 0x0000000140604180
void* sub_00000001405FDFC0(void* pThis, unsigned __int64* pTypeId);   // 0x00000001405FDFC0

inline void* Dispatch_140656350(void* pThis, unsigned __int64* pTypeId, unsigned __int64 nTypeId)
{
    if (nTypeId != 0x4AE067C6248B6042)
        return sub_0000000140604180(pThis, pTypeId);
    return sub_00000001405FDFC0(pThis, pTypeId);
}

inline int Clamp_140656350(int nValue, int nLow, int nHigh)
{
    if (nValue < nLow)
        return nLow;
    return nHigh < nValue ? nHigh : nValue;
}

// Message handler of a dropdown list: when one of its options is chosen it selects it, closes the list and sends
// the dropdown's change message with the new index; the up and down keys move the selection while it is focused.
// Everything else goes to the widget and then to its contents.
// 0x0000000140656350
void sub_0000000140656350(Screen_1406562A0* pThis, Event_140656350* pMessage)
{
    auto nDropdown = sub_000000014005FAB0("ropdownListWidgetMessage", 0xaf63f94c86021dd3ull);
    unsigned long long nTarget = pMessage->nManager;
    if (nTarget == nDropdown)
    {
        if (pMessage->nEvent != sub_000000014005FAB0("ptionSelected", 0xaf64024c86022d1eull) || g_0000000141E07B48 != pThis)
            return;
        Widget_1406569E0* pList = sub_00000001406569E0((Widget_1406569E0*)pThis);
        if (pList)
            sub_0000000140656890(pThis, pList->pOption ? pList->pOption->nIndex : 0);
        {
            auto nAction = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
            auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
            for (int nOnce = 1; nOnce; --nOnce) {}   // non-original, no code: an empty loop
            Event_140656350 tEvent;
            tEvent.pData = nullptr;
            tEvent.bFlag = true;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nAction;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "DropdownListContents", sizeof("DropdownListContents"));
            tEvent.bFlag = true;
            Send(&tEvent);
        }
        if (pThis->tOnChange.nManager && pThis->tOnChange.nEvent)
        {
            pThis->tOnChange.bFlag = false;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&pThis->tOnChange), &pThis->nSelected, sizeof(pThis->nSelected));
            if (g_0000000141E076A8)
                reinterpret_cast<Manager_140656350*>(g_0000000141E076A8)->Send(&pThis->tOnChange);
        }
        return;
    }
    if (nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull))
    {
        Input_140656350* pInput = (Input_140656350*)pMessage->pData;
        if (pMessage->nEvent == sub_000000014005FAB0("eyDown", 0xaf64064c860233eaull)
            && g_0000000141E076A8->group->pFocused == pThis)
        {
            int nIndex;
            if (pInput->nKey == 0x26)
            {
                const int nPrevious = pThis->nSelected - 1;
                nIndex = Clamp_140656350(nPrevious, 0, pThis->nOptions - 1);
            }
            else if (pInput->nKey == 0x28)
                nIndex = Clamp_140656350(pThis->nSelected + 1, 0, pThis->nOptions - 1);
            else
            {
                Dispatch_140656350(pThis, &pMessage->nManager, nTarget);
                return;
            }
            sub_0000000140656890(pThis, nIndex);
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
            return;
        }
        Dispatch_140656350(pThis, &pMessage->nManager, nTarget);
        return;
    }
    Dispatch_140656350(pThis, &pMessage->nManager, nTarget);
    pThis->tListener.Receive(pMessage);
}
