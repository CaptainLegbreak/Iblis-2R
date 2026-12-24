#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_1405E7390
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1405E7390
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1405E7390* pMessage);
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
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_1405E7390* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1405E7390*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

bool sub_00000001400A62C0(bool);   // 0x00000001400A62C0
unsigned char sub_0000000140135F10(unsigned int nDevice);   // 0x0000000140135F10
void sub_0000000140663F70();   // 0x0000000140663F70
void sub_000000014061CDF0(UI* pUI);   // 0x000000014061CDF0
struct Table_1670A0;
void sub_0000000140138BC0(Table_1670A0* p, unsigned long long key);   // 0x0000000140138BC0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
bool sub_0000000140090E20(bool bA, bool bB);   // 0x0000000140090E20
struct Object_140138CB0
{
    bool bValue;                                // 0x00
};
Object_140138CB0* sub_0000000140138CB0();   // 0x0000000140138CB0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Channel_0000000140137FD0
{
    bool bActive;                           // 0x00
    char pad0x01[0x03];
    int nType;                              // 0x04
    char pad0x08[0x08];
    long long nDeviceId;                    // 0x10
};
extern Channel_0000000140137FD0 g_0000000141C2D670[8];   // 0x0000000141C2D670

inline void SetDirty_1405E7390(bool bValue)
{
    UI* pUI = g_0000000141E076A8;
    if (pUI != nullptr)
        pUI->bDirty = bValue;
}

// Switches the UI between keyboard/mouse and controller input (1). When the input method or the controller type
// changes, it reloads the input bindings and tells the UI that the input method changed. Returns whether it is set.
// 0x00000001405E7390
bool sub_00000001405E7390(int nMethod)
{
    UI* pUI = g_0000000141E076A8;
    if (pUI)
    {
        if (!sub_00000001400A62C0(false) || nMethod == 1)
        {
            bool bController = nMethod == 1;
            bool bTypeChanged = false;
            if (nMethod == 1)
            {
                char nChannel = sub_0000000140135F10(g_PlayerIndex);
                int nType;
                if ((unsigned char)nChannel <= 7)
                    nType = g_0000000141C2D670[nChannel].nType;
                else
                    nType = 9;
                if (nType != pUI->nControllerType)
                {
                    sub_0000000140663F70();
                    pUI->nControllerType = nType;
                    bTypeChanged = true;
                }
            }
            bool bWasController = g_0000000141DCF25F != 0;
            if (!pUI->bInputSet && (bController != bWasController || bTypeChanged))
            {
                sub_000000014061CDF0(pUI);
                sub_0000000140138BC0((Table_1670A0*)g_0000000141E076B0, 0x5c084b9abbd8df60ull);
                sub_0000000140138BC0((Table_1670A0*)g_0000000141E076B0, 0x56e7d51bc75d3895ull);
                sub_0000000140138BC0((Table_1670A0*)g_0000000141E076B0, 0xb7a0980a1670eaa1ull);
                sub_0000000140090E20(false, true);
                sub_0000000140663F70();
                pUI->bInputSet = true;
                pUI->nInputMethod = nMethod;
                auto nManager = sub_000000014005FAB0("ystemMessage", 0xaf640e4c86024182ull);
                auto nEvent = sub_000000014005FAB0("nputMethodChanged", 0xaf64044c86023084ull);
                Event_1405E7390 tEvent;
                tEvent.pData = nullptr;
                tEvent.bFlag = true;
                tEvent.nManager = nManager;
                tEvent.nEvent = nEvent;
                if (UI* pReceiver = g_0000000141E076A8)
                {
                    reinterpret_cast<Manager_1405E7390*>(pReceiver)->Send(&tEvent);
                    if (tEvent.pData)
                        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(tEvent.pData);
                    SetDirty_1405E7390(true);
                }
                if (bController != bWasController)
                    sub_0000000140138CB0()->bValue = false;
            }
        }
        return pUI->bInputSet;
    }
    return false;
}
