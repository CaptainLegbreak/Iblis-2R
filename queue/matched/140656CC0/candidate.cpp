#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140656CC0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140656CC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140656CC0* pMessage);
};

struct UI
{
    void* pVtbl;                                // 0x00
    char pad08[0xDA - 0x08];
    bool bDirty;                         // 0xDA
    bool bInputSet;                             // 0xDB
    int nInputMethod;                           // 0xDC
    int nControllerType;                        // 0xE0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140656CC0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140656CC0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

bool sub_00000001400BD230(bool);   // 0x00000001400BD230
unsigned char sub_0000000140162150(unsigned int nDevice);   // 0x0000000140162150
void sub_00000001406D3BA0();   // 0x00000001406D3BA0
void sub_000000014068C7E0(UI* pUI);   // 0x000000014068C7E0
struct Table_1670A0;
void sub_00000001401670A0(Table_1670A0* p, unsigned long long key);   // 0x00000001401670A0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
bool sub_00000001400A1550(bool bA, bool bB);   // 0x00000001400A1550
struct Object_140167190
{
    bool bValue;                                // 0x00
};
Object_140167190* sub_0000000140167190();   // 0x0000000140167190
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Channel_00000001401643F0
{
    bool bActive;                           // 0x00
    char pad0x01[0x03];
    int nType;                              // 0x04
    char pad0x08[0x08];
    long long nDeviceId;                    // 0x10
};
extern Channel_00000001401643F0 g_0000000141D1C820[8];   // 0x0000000141D1C820

inline void SetDirty_140656CC0(bool bValue)
{
    UI* pUI = g_0000000141EF6910;
    if (pUI != nullptr)
        pUI->bDirty = bValue;
}

// Switches the UI between keyboard/mouse and controller input (1). When the input method or the controller type
// changes, it reloads the input bindings and tells the UI that the input method changed. Returns whether it is set.
// 0x0000000140656CC0
bool sub_0000000140656CC0(int nMethod)
{
    UI* pUI = g_0000000141EF6910;
    if (pUI)
    {
        if (!sub_00000001400BD230(false) || nMethod == 1)
        {
            bool bController = nMethod == 1;
            bool bTypeChanged = false;
            if (nMethod == 1)
            {
                char nChannel = sub_0000000140162150(g_PlayerIndex);
                int nType;
                if ((unsigned char)nChannel <= 7)
                    nType = g_0000000141D1C820[nChannel].nType;
                else
                    nType = 9;
                if (nType != pUI->nControllerType)
                {
                    sub_00000001406D3BA0();
                    pUI->nControllerType = nType;
                    bTypeChanged = true;
                }
            }
            bool bWasController = g_0000000141EBE4B7 != 0;
            if (!pUI->bInputSet && (bController != bWasController || bTypeChanged))
            {
                sub_000000014068C7E0(pUI);
                sub_00000001401670A0((Table_1670A0*)g_0000000141EF6918, 0x5c084b9abbd8df60ull);
                sub_00000001401670A0((Table_1670A0*)g_0000000141EF6918, 0x56e7d51bc75d3895ull);
                sub_00000001401670A0((Table_1670A0*)g_0000000141EF6918, 0xb7a0980a1670eaa1ull);
                sub_00000001400A1550(false, true);
                sub_00000001406D3BA0();
                pUI->bInputSet = true;
                pUI->nInputMethod = nMethod;
                auto nManager = sub_00000001400649B0("ystemMessage", 0xaf640e4c86024182ull);
                auto nEvent = sub_00000001400649B0("nputMethodChanged", 0xaf64044c86023084ull);
                Event_140656CC0 tEvent;
                tEvent.pData = nullptr;
                tEvent.bFlag = true;
                tEvent.nManager = nManager;
                tEvent.nEvent = nEvent;
                if (UI* pReceiver = g_0000000141EF6910)
                {
                    reinterpret_cast<Manager_140656CC0*>(pReceiver)->Send(&tEvent);
                    if (tEvent.pData)
                        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(tEvent.pData);
                    SetDirty_140656CC0(true);
                }
                if (bController != bWasController)
                    sub_0000000140167190()->bValue = false;
            }
        }
        return pUI->bInputSet;
    }
    return false;
}
