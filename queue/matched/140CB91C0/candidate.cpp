#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140CB91C0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CB91C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CB91C0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CB91C0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CB91C0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}


struct Screen_140CB91C0
{
    char _unk0x00[0x1A8];
    void* pContext;
};

struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
};

bool sub_0000000140C06250(unsigned long long index,unsigned char value);   // 0x0000000140C06250
void sub_0000000140C06300();   // 0x0000000140C06300
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct Widget_1405E6850;
void sub_00000001405E6850(Widget_1405E6850* pWidget);   // 0x00000001405E6850

inline void* Localize(StringView_1401A9400 tName)
{
    return sub_0000000140477D70(&tName);
}

// Close the EULA dialog and show the localized wait message.
// 0x0000000140CB91C0
void sub_0000000140CB91C0(Screen_140CB91C0* pScreen)
{
    sub_0000000140C06250((unsigned long long)pScreen->pContext, false);
    sub_0000000140C06300();
    {
        auto nAction = HashName("ClosePanel");
        auto nTarget = HashName("PanelManager");
        Event_140CB91C0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "EULAModal", sizeof("EULAModal"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }

    void* pText = Localize({ "strBNPleaseWait", sizeof("strBNPleaseWait") - 1 });
    sub_00000001405E6850((Widget_1405E6850*)pText);
}
