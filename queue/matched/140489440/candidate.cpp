#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140489440
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140489440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140489440* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140489440* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140489440*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140486A00(void* pLobby);   // 0x0000000140486A00
void sub_0000000140498970(int nState, bool bOn);   // 0x0000000140498970

struct LobbyState_140489440
{
    char unk0x000000[0x516410];
    bool b516410;                           // 0x516410
    char unk0x516411[0x7];
    bool b516418;                           // 0x516418
};
struct Screen_140489440
{
    char unk0x00[0x10];
    bool bReady;                            // 0x10
    char unk0x11[0x28 - 0x11];
    void* pLobby;                           // 0x28
};

inline void OpenPanel_140489440(const char* szPanel, unsigned long long nSize)
{
    auto nAction = HashName("OpenPanel");
    auto nTarget = HashName("PanelManager");
    Event_140489440 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nSize);
    tEvent.bFlag = true;
    Send(&tEvent);
}

// Once ready, goes to the lobby already joined or opens the console lobby panel.
// 0x0000000140489440
void sub_0000000140489440(Screen_140489440* pScreen)
{
    if (!pScreen->bReady)
        return;
    LobbyState_140489440* pState = reinterpret_cast<LobbyState_140489440*>(sub_0000000140B8B7B0());
    if (!pState->b516418 && pState->b516410)
    {
        sub_0000000140486A00(pScreen->pLobby);
        return;
    }
    OpenPanel_140489440("ConsoleLobbyPanel", sizeof("ConsoleLobbyPanel"));
    sub_0000000140498970(0x10, true);
}
