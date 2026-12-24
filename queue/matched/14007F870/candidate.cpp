// iblis: std:c++17
#include <string.h>
struct Step_1400893F0;
void* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0

// A step that waits, by its id; it owns the callback under that id.
struct Handle_1400892B0
{
    int nId;                                // 0x00

    __forceinline Handle_1400892B0() : nId(0) {}
    __forceinline explicit Handle_1400892B0(int n) : nId(n) {}
    __forceinline int Detach() { const int nOld = nId; nId = 0; return nOld; }
    __forceinline Handle_1400892B0(Handle_1400892B0&& tOther) : nId(tOther.Detach()) {}
    __forceinline ~Handle_1400892B0() { Reset(); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_00000001400892B0(nOld);
    }
    __forceinline Handle_1400892B0& operator=(Handle_1400892B0&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_1400892B0 TakeNext();
    __forceinline Handle_1400892B0& Append(Handle_1400892B0&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_1400893F0
{
    char aCallback[0x28];                   // 0x00
    Handle_1400892B0 tNext;                 // 0x28
};
__forceinline Handle_1400892B0 Handle_1400892B0::TakeNext()
{
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    if (!pEntry)
        return Handle_1400892B0();
    Handle_1400892B0 tNext(static_cast<Handle_1400892B0&&>(pEntry->tNext));
    return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNext));
}
__forceinline Handle_1400892B0& Handle_1400892B0::Append(Handle_1400892B0&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_1400892B0&&>(tNew);
        return *this;
    }
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_1400893F0*)sub_00000001400893F0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}


union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_1401672E0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401672E0* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
inline void Send(Event_1401672E0* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}
// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_1401672E0(const char* szEvent, const char* szPanel, unsigned long long nSize)
{
    Event_1401672E0 tEvent;
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}

struct EnumType_000000014014D5A0
{
    char unk0x00[0x10];
    EnumType_000000014014D5A0* pBase;       // 0x10
};
EnumType_000000014014D5A0* sub_000000014065B2A0();   // 0x000000014065B2A0
struct String_140035890
{
    char aData[0x28];
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
class Widget
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Refresh();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_000000014014D5A0* GetType();

    char unk0x08[0x168 - 8];
    String_140035890 tText;                 // 0x168
};
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
struct Instance_1415BB0D0
{
    char unk0x0000[0x6710];
    bool b6710;                             // 0x6710
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
void sub_000000014009BFD0();   // 0x000000014009BFD0
void sub_00000001400A23B0();   // 0x00000001400A23B0
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
int sub_0000000140522F40();   // 0x0000000140522F40
void sub_0000000140523830();   // 0x0000000140523830
struct Manager_C84210
{
    char unk0x0000[0x46B8];
    char t46B8[8];                          // 0x46B8
};
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
void sub_0000000140C85D20(void* pQueue);   // 0x0000000140C85D20
extern unsigned long long g_0000000141EC1640;   // 0x0000000141EC1640
extern int g_0000000141EC166C;   // 0x0000000141EC166C
extern void* g_00000001419F0968;   // 0x00000001419F0968
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
extern const unsigned short g_0000000141600EE0[];   // 0x0000000141600EE0

__forceinline Widget* FindTextPanel(const char* szName)
{
    if (Widget* pWidget = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, szName) : nullptr)
    {
        EnumType_000000014014D5A0* const pWanted = sub_000000014065B2A0();
        for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}
__forceinline const char* EventText(int nEvent)
{
    const char* szText = (const char*)sub_00000001404C3B50(g_0000000141600EE0[nEvent], g_00000001419F0968);
    if (g_0000000141D67CD0 != 1)
    {
        if (nEvent == 21)
            szText = (const char*)sub_00000001404C3B50(0x5522, g_00000001419F0968);
        else if (nEvent == 22)
            szText = (const char*)sub_00000001404C3B50(0x5521, g_00000001419F0968);
    }
    return szText;
}

// While the time to leave hasn't come: shows the fatal error panel with its text. After it: closes the panel and goes on.
// 0x000000014007F870
Handle_1400892B0 sub_000000014007F870(Handle_1400892B0 tIn)
{
    sub_000000014085BA30()->b6710 = false;
    if (TIME_GetNanoseconds() < g_0000000141EC1640)
    {
        sub_000000014009BFD0();
        PanelEvent_1401672E0("OpenPanel", "FatalErrorPanel", sizeof("FatalErrorPanel"));
        if (Widget* pPanel = FindTextPanel("FatalErrorPanel"))
        {
            const char* szText = EventText(g_0000000141EC166C);
            pPanel->tText.assign(szText, *szText ? strlen(szText) : 0);
            if (sub_0000000140522F40())
            {
                pPanel->Refresh();
                sub_0000000140523830();
            }
            sub_0000000140C84210();
            sub_0000000140C85D20(sub_0000000140C84210()->t46B8);
        }
        return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tIn));
    }
    PanelEvent_1401672E0("ClosePanel", "FatalErrorPanel", sizeof("FatalErrorPanel"));
    sub_00000001400A23B0();
    return tIn.TakeNext();
}
