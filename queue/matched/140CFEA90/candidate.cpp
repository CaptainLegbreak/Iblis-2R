#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CFEA90
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CFEA90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CFEA90* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CFEA90* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CFEA90*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}


struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A68F0();   // 0x00000001400A68F0
void sub_0000000140824160(void* pObject, int nValue);   // 0x0000000140824160
// iblis: differs this call loads a full 32-bit calibration value and the callee saves EDX as a dword

struct Screen_140CFEA90
{
    char _unk0x00[0x1E8];
    float fValue;
};

// Apply the selected screen calibration and accept changes before closing the panel.
// 0x0000000140CFEA90
void sub_0000000140CFEA90(Screen_140CFEA90* pScreen)
{
    auto pSetting = sub_00000001400A68F0();
    sub_0000000140824160(pSetting, static_cast<int>(pScreen->fValue * 100.0f));
    auto nAccept = HashName("AcceptChanges");
    auto nOptions = HashName("OptionsPanelMessage");
    Event_140CFEA90 tAccept;
    tAccept.pData = nullptr;
    tAccept.bFlag = true;
    tAccept.nManager = nOptions;
    tAccept.nEvent = nAccept;
    Send(&tAccept);

    auto nUnload = HashName("UnloadPanel");
    auto nPanels = HashName("PanelManager");
    Event_140CFEA90 tUnload;
    tUnload.pData = nullptr;
    tUnload.bFlag = true;
    tUnload.nManager = nPanels;
    tUnload.nEvent = nUnload;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tUnload), "ScreenSpaceCalibrationPanel", sizeof("ScreenSpaceCalibrationPanel"));
    tUnload.bFlag = true;
    Send(&tUnload);
}
