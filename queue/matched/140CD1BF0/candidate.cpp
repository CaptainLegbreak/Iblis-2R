#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140CD1BF0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CD1BF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CD1BF0* pMessage);
};

struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_140CD1BF0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CD1BF0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct Map_1400932B0;
unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey);   // 0x00000001400932B0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

struct WidgetEvent140CD10F0
{
    unsigned long long id;                  // 0x00
    unsigned long long subId;               // 0x08
    void* pText;                            // 0x10
    bool flag;                              // 0x18
};
struct Key_140CD1BF0
{
    char pad0x00[0x10];
    int nKey;                               // 0x10
};
struct Widget;
void sub_0000000140605CA0(Widget* panel, WidgetEvent140CD10F0* event);   // 0x0000000140605CA0

__forceinline void LoadCharacter_140CD1BF0(Event_140CD1BF0& tEvent, const char* szSlot)
{
    auto nEvent = sub_000000014005FAB0("oadCharacter", 0xaf64014c86022b6bull);
    auto nManager = sub_000000014005FAB0("haracterSelect", 0xaf63fe4c86022652ull);
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szSlot, 2);
    tEvent.bFlag = true;
    Send(&tEvent);
    if (g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
}

// Character select hotkeys: R, N and (when its setting is on) H load the first, second and third character slot.
// Other input goes to the panel.
// 0x0000000140CD1BF0
void sub_0000000140CD1BF0(Widget* pPanel, WidgetEvent140CD10F0* pEvent)
{
    Event_140CD1BF0 tFirst;
    Event_140CD1BF0 tSecond;
    Event_140CD1BF0 tThird;
    if (pEvent->id == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
        && pEvent->subId == sub_000000014005FAB0("eyDown", 0xaf64064c860233eaull))
    {
        switch (((Key_140CD1BF0*)pEvent->pText)->nKey)
        {
        case 'H':
            if (sub_00000001400932B0((const Map_1400932B0*)g_0000000141E076B0, 0xe5233ef19d7cef3dull))
            {
                LoadCharacter_140CD1BF0(tThird, "2");
                return;
            }
            break;
        case 'N':
            LoadCharacter_140CD1BF0(tSecond, "1");
            return;
        case 'R':
            LoadCharacter_140CD1BF0(tFirst, "0");
            return;
        }
    }
    sub_0000000140605CA0(pPanel, pEvent);
}
