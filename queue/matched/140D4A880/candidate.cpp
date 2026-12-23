#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140D4A880
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D4A880
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D4A880* pMessage);
};

struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140D4A880* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D4A880*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Message_140D4A880
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
};
struct Widget;
void sub_0000000140675550(Widget* pThis, Message_140D4A880* pMessage);   // 0x0000000140675550
// iblis: differs this caller passes its own message type
void sub_0000000140C04C60();   // 0x0000000140C04C60

inline void Cancel_140D4A880()
{
    sub_0000000140C04C60();
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
}

// The account linking modal's message handler: cancel (or a controller action while nothing is pending) cancels the
// linking; a change of input method closes the modal; everything else goes to the widget handler.
// 0x0000000140D4A880
void sub_0000000140D4A880(Widget* pModal, Message_140D4A880* pMessage)
{
    switch (pMessage->nTarget)
    {
    case 0xe65c7668783c470bull:
        if (pMessage->nEvent == sub_00000001400649B0("ancel", 0xaf63fe4c86022652ull))
        {
            Cancel_140D4A880();
            return;
        }
        break;
    case 0x4ae067c6248b6042ull:
        if (pMessage->nEvent == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
            && !(g_0000000141EF6910 && g_0000000141EF6910->pending))
        {
            Cancel_140D4A880();
            return;
        }
        break;
    case 0x0de12ed29786f15bull:
        if (pMessage->nEvent == sub_00000001400649B0("nputMethodChanged", 0xaf64044c86023084ull))
        {
            auto nAction = HashName("ClosePanel");
            auto nTarget = HashName("PanelManager");
            Event_140D4A880 tEvent;
            tEvent.pData = nullptr;
            tEvent.bFlag = true;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nAction;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "AccountLinkingModal", sizeof("AccountLinkingModal"));
            tEvent.bFlag = true;
            Send(&tEvent);
        }
        break;
    }
    sub_0000000140675550(pModal, pMessage);
}
