#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C7BC90
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C7BC90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C7BC90* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C7BC90* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C7BC90*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}


struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095FF0();   // 0x0000000140095FF0
void sub_00000001407B3040(void* pObject, int nValue);   // 0x00000001407B3040
// iblis: differs this call loads a full 32-bit calibration value and the callee saves EDX as a dword

struct Screen_140C7BC90
{
    char _unk0x00[0x1E0];
    float fValue;
};

// Apply the selected screen calibration and accept changes before closing the panel.
// 0x0000000140C7BC90
void sub_0000000140C7BC90(Screen_140C7BC90* pScreen)
{
    auto pSetting = sub_0000000140095FF0();
    sub_00000001407B3040(pSetting, static_cast<int>(pScreen->fValue * 100.0f));
    auto nAccept = HashName("AcceptChanges");
    auto nOptions = HashName("OptionsPanelMessage");
    Event_140C7BC90 tAccept;
    tAccept.pData = nullptr;
    tAccept.bFlag = true;
    tAccept.nManager = nOptions;
    tAccept.nEvent = nAccept;
    Send(&tAccept);

    auto nUnload = HashName("UnloadPanel");
    auto nPanels = HashName("PanelManager");
    Event_140C7BC90 tUnload;
    tUnload.pData = nullptr;
    tUnload.bFlag = true;
    tUnload.nManager = nPanels;
    tUnload.nEvent = nUnload;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tUnload), "ScreenSpaceCalibrationPanel", sizeof("ScreenSpaceCalibrationPanel"));
    tUnload.bFlag = true;
    Send(&tUnload);
}
