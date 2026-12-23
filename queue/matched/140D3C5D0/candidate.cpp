#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140D3C5D0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D3C5D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D3C5D0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140D3C5D0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D3C5D0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}


struct Screen_140D3C5D0
{
    char _unk0x00[0x1A8];
    void* pContext;
};

struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
};

bool sub_0000000140C81B80(unsigned long long index,unsigned char value);   // 0x0000000140C81B80
void sub_0000000140C81C30();   // 0x0000000140C81C30
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
struct Widget_140656180;
void sub_0000000140656180(Widget_140656180* pWidget);   // 0x0000000140656180

inline void* Localize(StringView_1401EB9D0 tName)
{
    return sub_00000001404C3C50(&tName);
}

// Close the EULA dialog and show the localized wait message.
// 0x0000000140D3C5D0
void sub_0000000140D3C5D0(Screen_140D3C5D0* pScreen)
{
    sub_0000000140C81B80((unsigned long long)pScreen->pContext, false);
    sub_0000000140C81C30();
    {
        auto nAction = HashName("ClosePanel");
        auto nTarget = HashName("PanelManager");
        Event_140D3C5D0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "EULAModal", sizeof("EULAModal"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }

    void* pText = Localize({ "strBNPleaseWait", sizeof("strBNPleaseWait") - 1 });
    sub_0000000140656180((Widget_140656180*)pText);
}
