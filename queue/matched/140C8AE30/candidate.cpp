#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C8AE30
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C8AE30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C8AE30* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C8AE30* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C8AE30*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

// Accept the options before closing the calibration panel.
// 0x0000000140C8AE30
void sub_0000000140C8AE30()
{
    auto nAccept = HashName("AcceptChanges");
    auto nOptions = HashName("OptionsPanelMessage");
    Event_140C8AE30 tAccept;
    tAccept.pData = nullptr;
    tAccept.bFlag = true;
    tAccept.nManager = nOptions;
    tAccept.nEvent = nAccept;
    Send(&tAccept);

    auto nUnload = HashName("UnloadPanel");
    auto nPanels = HashName("PanelManager");
    Event_140C8AE30 tUnload;
    tUnload.pData = nullptr;
    tUnload.bFlag = true;
    tUnload.nManager = nPanels;
    tUnload.nEvent = nUnload;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tUnload), "GammaCalibrationPanel", sizeof("GammaCalibrationPanel"));
    tUnload.bFlag = true;
    Send(&tUnload);
}
