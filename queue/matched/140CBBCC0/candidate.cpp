#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140CBBCC0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CBBCC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CBBCC0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CBBCC0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CBBCC0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}


void sub_00000001406060E0(void* pPanel);   // 0x00000001406060E0
// iblis: differs the caller restores the panel in RCX and the callee reads its members at +0x180 and +0x188.

// Close the movie player before calling the base panel handler.
// 0x0000000140CBBCC0
void sub_0000000140CBBCC0(void* pPanel)
{
    {
        auto nAction = HashName("ClosePanel");
        auto nTarget = HashName("PanelManager");
        Event_140CBBCC0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "MoviePlayerPanel", sizeof("MoviePlayerPanel"));
        tEvent.bFlag = true;
        Send(&tEvent);
    }
    sub_00000001406060E0(pPanel);
}
