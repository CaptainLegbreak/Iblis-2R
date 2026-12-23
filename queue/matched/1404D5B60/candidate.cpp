#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_1404D5B60
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1404D5B60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1404D5B60* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_1404D5B60* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1404D5B60*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_00000001404D3100(void* pLobby);   // 0x00000001404D3100
void sub_00000001404E50A0(int nState, bool bOn);   // 0x00000001404E50A0

struct LobbyState_1404D5B60
{
    char unk0x000000[0x516410];
    bool b516410;                           // 0x516410
    char unk0x516411[0x7];
    bool b516418;                           // 0x516418
};
struct Screen_1404D5B60
{
    char unk0x00[0x10];
    bool bReady;                            // 0x10
    char unk0x11[0x28 - 0x11];
    void* pLobby;                           // 0x28
};

inline void OpenPanel_1404D5B60(const char* szPanel, unsigned long long nSize)
{
    auto nAction = HashName("OpenPanel");
    auto nTarget = HashName("PanelManager");
    Event_1404D5B60 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
    tEvent.bFlag = true;
    Send(&tEvent);
}

// Once ready, goes to the lobby already joined or opens the console lobby panel.
// 0x00000001404D5B60
void sub_00000001404D5B60(Screen_1404D5B60* pScreen)
{
    if (!pScreen->bReady)
        return;
    LobbyState_1404D5B60* pState = reinterpret_cast<LobbyState_1404D5B60*>(sub_0000000140C062C0());
    if (!pState->b516418 && pState->b516410)
    {
        sub_00000001404D3100(pScreen->pLobby);
        return;
    }
    OpenPanel_1404D5B60("ConsoleLobbyPanel", sizeof("ConsoleLobbyPanel"));
    sub_00000001404E50A0(0x10, true);
}
