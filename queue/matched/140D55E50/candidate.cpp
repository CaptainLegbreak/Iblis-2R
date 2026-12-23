#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140D55E50
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D55E50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D55E50* pMessage);
};

struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140D55E50* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D55E50*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Map_1400A3BB0;
unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey);   // 0x00000001400A3BB0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

struct WidgetEvent140D55350
{
    unsigned long long id;                  // 0x00
    unsigned long long subId;               // 0x08
    void* pText;                            // 0x10
    bool flag;                              // 0x18
};
struct Key_140D55E50
{
    char pad0x00[0x10];
    int nKey;                               // 0x10
};
struct Widget;
void sub_0000000140675550(Widget* panel, WidgetEvent140D55350* event);   // 0x0000000140675550

__forceinline void LoadCharacter_140D55E50(Event_140D55E50& tEvent, const char* szSlot)
{
    auto nEvent = sub_00000001400649B0("oadCharacter", 0xaf64014c86022b6bull);
    auto nManager = sub_00000001400649B0("haracterSelect", 0xaf63fe4c86022652ull);
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szSlot, 2);
    tEvent.bFlag = true;
    Send(&tEvent);
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
}

// Character select hotkeys: R, N and (when its setting is on) H load the first, second and third character slot.
// Other input goes to the panel.
// 0x0000000140D55E50
void sub_0000000140D55E50(Widget* pPanel, WidgetEvent140D55350* pEvent)
{
    Event_140D55E50 tFirst;
    Event_140D55E50 tSecond;
    Event_140D55E50 tThird;
    if (pEvent->id == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
        && pEvent->subId == sub_00000001400649B0("eyDown", 0xaf64064c860233eaull))
    {
        switch (((Key_140D55E50*)pEvent->pText)->nKey)
        {
        case 'H':
            if (sub_00000001400A3BB0((const Map_1400A3BB0*)g_0000000141EF6918, 0xe5233ef19d7cef3dull))
            {
                LoadCharacter_140D55E50(tThird, "2");
                return;
            }
            break;
        case 'N':
            LoadCharacter_140D55E50(tSecond, "1");
            return;
        case 'R':
            LoadCharacter_140D55E50(tFirst, "0");
            return;
        }
    }
    sub_0000000140675550(pPanel, pEvent);
}
