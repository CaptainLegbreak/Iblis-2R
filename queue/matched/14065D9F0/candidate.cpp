union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141E28FD8;   // 0x0000000141E28FD8
extern int g_0000000141EF6908;            // 0x0000000141EF6908
#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_14065D9F0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_14065D9F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14065D9F0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_14065D9F0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_14065D9F0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Widget
{
    virtual void Vf0(); virtual void Vf1();
    virtual void Update();   // 0x10
    char pad08[0x48];
    bool active;                            // 0x50
    char pad51[7];
    Widget** begin;                         // 0x58
    unsigned long long count;               // 0x60
};

struct SaveIndicator_14065D9F0 : Widget
{
    char pad68[0x168 - 0x68];
    unsigned long long nShownAt;            // 0x168
    float fDuration;                        // 0x170
};

// Once a finished save has been shown for its duration, closes the save indicator and resets the save state; then
// updates the active children.
// 0x000000014065D9F0
void sub_000000014065D9F0(SaveIndicator_14065D9F0* pPanel)
{
    if (g_0000000141EF6908 == 2)
    {
        long long nElapsedMs = (long long)(TIME_GetNanoseconds() - pPanel->nShownAt) / 1000000;
        if ((float)nElapsedMs >= pPanel->fDuration * 1000.0f)
        {
            auto nAction = HashName("ClosePanel");
            auto nTarget = HashName("PanelManager");
            Event_14065D9F0 tEvent;
            tEvent.pData = nullptr;
            tEvent.bFlag = true;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nAction;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "SaveIndicatorPanel", sizeof("SaveIndicatorPanel"));
            tEvent.bFlag = true;
            Send(&tEvent);
            AcquireSRWLockExclusive(&g_0000000141E28FD8);
            if (g_0000000141EF6908 == 2)
                g_0000000141EF6908 = 0;
            ReleaseSRWLockExclusive(&g_0000000141E28FD8);
        }
    }
    if (pPanel->active)
    {
        Widget** ppEnd = pPanel->begin + pPanel->count;
        for (Widget** ppChild = pPanel->begin; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->active)
                (*ppChild)->Update();
        }
    }
}
