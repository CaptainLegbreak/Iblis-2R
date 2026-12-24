#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Event_140138280
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140138280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140138280* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140138280* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140138280*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141998D18)->Free(pMessage->pData);
}

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
struct Initializer_0000000140138280
{
    Initializer_0000000140138280()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Device_0000000140137FD0
{
    long long nId;                          // 0x00
    char pad0x08[0xA0];
};
struct Channel_0000000140137FD0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};
extern Device_0000000140137FD0 g_0000000141D3AA90[4];   // 0x0000000141D3AA90
extern Channel_0000000140137FD0 g_0000000141C2D670[8];   // 0x0000000141C2D670
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Table_1634B0;
void sub_0000000140137220(Table_1634B0* p);   // 0x0000000140137220
struct Entry_140138280
{
    char pad[0x1C8];
};
extern Entry_140138280 g_0000000141E99E90[8];   // 0x0000000141E99E90
// iblis: differs this unit sees the eight 0x1C8-byte slots

static inline long long ChannelDevice_0000000140138280(char nChannel)
{
    if ((unsigned char)nChannel <= 7)
        return g_0000000141C2D670[nChannel].nDeviceId;
    return -1;
}

static inline unsigned int FindDevice_0000000140138280(long long nDeviceId)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (g_0000000141D3AA90[i].nId == nDeviceId)
            return i;
    }
    return 0xFFFFFFFF;
}

struct PadEvent_140138280
{
    char unk0x00[0x10];
    char nChannel;                          // 0x10
};

// A controller was disconnected: clears its slot's input state and, when it was the local player's only channel on
// that device, opens the reconnect panel. The event is not consumed.
// 0x0000000140138280
bool sub_0000000140138280(PadEvent_140138280* pEvent)
{
    static Initializer_0000000140138280 s_tInit;
    long long nDeviceId = ChannelDevice_0000000140138280(pEvent->nChannel);
    int nSlot = (int)FindDevice_0000000140138280(nDeviceId);
    sub_0000000140137220((Table_1634B0*)&g_0000000141E99E90[nSlot]);
    if (g_PlayerIndex == nSlot)
    {
        int nChannels = 0;
        for (Channel_0000000140137FD0& tChannel : g_0000000141C2D670)
        {
            if (tChannel.nDeviceId == nDeviceId)
                ++nChannels;
        }
        if (nChannels == 1)
        {
            auto nAction = HashName("OpenPanel");
            auto nTarget = HashName("PanelManager");
            Event_140138280 tEvent;
            tEvent.pData = nullptr;
            tEvent.bFlag = true;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nAction;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ControllerReconnectPanel", sizeof("ControllerReconnectPanel"));
            tEvent.bFlag = true;
            Send(&tEvent);
        }
    }
    return false;
}
