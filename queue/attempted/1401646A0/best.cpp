#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_1401646A0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1401646A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401646A0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_1401646A0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1401646A0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
struct Initializer_00000001401646A0
{
    Initializer_00000001401646A0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Device_00000001401643F0
{
    long long nId;                          // 0x00
    char pad0x08[0xA0];
};
struct Channel_00000001401643F0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};
extern Device_00000001401643F0 g_0000000141E29D10[4];   // 0x0000000141E29D10
extern Channel_00000001401643F0 g_0000000141D1C820[8];   // 0x0000000141D1C820
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Table_1634B0;
void sub_00000001401634B0(Table_1634B0* p);   // 0x00000001401634B0
struct Entry_1401646A0
{
    char pad[0x1C8];
};
extern Entry_1401646A0 g_0000000141F892A0[8];   // 0x0000000141F892A0
// iblis: differs this unit sees the eight 0x1C8-byte slots

static inline long long ChannelDevice_00000001401646A0(char nChannel)
{
    if ((unsigned char)nChannel <= 7)
        return g_0000000141D1C820[nChannel].nDeviceId;
    return -1;
}

static inline unsigned int FindDevice_00000001401646A0(long long nDeviceId)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (g_0000000141E29D10[i].nId == nDeviceId)
            return i;
    }
    return 0xFFFFFFFF;
}

struct PadEvent_1401646A0
{
    char unk0x00[0x10];
    char nChannel;                          // 0x10
};

// A controller was disconnected: clears its slot's input state and, when it was the local player's only channel on
// that device, opens the reconnect panel. The event is not consumed.
// 0x00000001401646A0
bool sub_00000001401646A0(PadEvent_1401646A0* pEvent)
{
    static Initializer_00000001401646A0 s_tInit;
    long long nDeviceId = ChannelDevice_00000001401646A0(pEvent->nChannel);
    int nSlot = (int)FindDevice_00000001401646A0(nDeviceId);
    sub_00000001401634B0((Table_1634B0*)&g_0000000141F892A0[nSlot]);
    if (g_PlayerIndex == nSlot)
    {
        int nChannels = 0;
        for (Channel_00000001401643F0& tChannel : g_0000000141D1C820)
        {
            if (tChannel.nDeviceId == nDeviceId)
                ++nChannels;
        }
        if (nChannels == 1)
        {
            auto nAction = HashName("OpenPanel");
            auto nTarget = HashName("PanelManager");
            Event_1401646A0 tEvent;
            tEvent.pData = nullptr;
            tEvent.bFlag = true;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nAction;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ControllerReconnectPanel", sizeof("ControllerReconnectPanel"));
            tEvent.bFlag = true;
            Send(&tEvent);
        }
    }
    return false;
}
