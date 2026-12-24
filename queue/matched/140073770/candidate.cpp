// iblis: std:c++17
#include <string.h>
struct Step_14007A5A0;
void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460

// A step that waits, by its id; it owns the callback under that id.
struct Handle_14007A460
{
    int nId;                                // 0x00

    __forceinline Handle_14007A460() : nId(0) {}
    __forceinline explicit Handle_14007A460(int n) : nId(n) {}
    __forceinline int Detach() { const int nOld = nId; nId = 0; return nOld; }
    __forceinline Handle_14007A460(Handle_14007A460&& tOther) : nId(tOther.Detach()) {}
    __forceinline ~Handle_14007A460() { Reset(); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_000000014007A460(nOld);
    }
    __forceinline Handle_14007A460& operator=(Handle_14007A460&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_14007A460 TakeNext();
    __forceinline Handle_14007A460& Append(Handle_14007A460&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_14007A5A0
{
    char aCallback[0x28];                   // 0x00
    Handle_14007A460 tNext;                 // 0x28
};
__forceinline Handle_14007A460 Handle_14007A460::TakeNext()
{
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    if (!pEntry)
        return Handle_14007A460();
    Handle_14007A460 tNext(static_cast<Handle_14007A460&&>(pEntry->tNext));
    return Handle_14007A460(static_cast<Handle_14007A460&&>(tNext));
}
__forceinline Handle_14007A460& Handle_14007A460::Append(Handle_14007A460&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_14007A460&&>(tNew);
        return *this;
    }
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}


union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_140138E00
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
    virtual void Send(Event_140138E00* pEvent);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
inline void Send(Event_140138E00* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}
// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140138E00(const char* szEvent, const char* szPanel, unsigned long long nSize)
{
    Event_140138E00 tEvent;
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}

struct EnumType_0000000140122310
{
    char unk0x00[0x10];
    EnumType_0000000140122310* pBase;       // 0x10
};
EnumType_0000000140122310* sub_00000001405EB950();   // 0x00000001405EB950
struct String_1400357E0
{
    char aData[0x28];
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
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
    virtual EnumType_0000000140122310* GetType();

    char unk0x08[0x168 - 8];
    String_1400357E0 tText;                 // 0x168
};
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
struct Instance_14152C930
{
    char unk0x0000[0x66F8];
    bool b6710;                             // 0x6710
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_000000014008B8C0();   // 0x000000014008B8C0
void sub_0000000140091AD0();   // 0x0000000140091AD0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
int sub_00000001404B4670();   // 0x00000001404B4670
void sub_00000001404B4F60();   // 0x00000001404B4F60
struct Manager_C84210
{
    char unk0x0000[0x46B8];
    char t46B8[8];                          // 0x46B8
};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
void sub_0000000140C0A3F0(void* pQueue);   // 0x0000000140C0A3F0
extern unsigned long long g_0000000141DD2368;   // 0x0000000141DD2368
extern int g_0000000141DD2394;   // 0x0000000141DD2394
extern void* g_00000001419018F8;   // 0x00000001419018F8
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
extern const unsigned short g_0000000141569070[];   // 0x0000000141569070

__forceinline Widget* FindTextPanel(const char* szName)
{
    if (Widget* pWidget = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, szName) : nullptr)
    {
        EnumType_0000000140122310* const pWanted = sub_00000001405EB950();
        for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}
__forceinline const char* EventText(int nEvent)
{
    const char* szText = (const char*)sub_0000000140477C70(g_0000000141569070[nEvent], g_00000001419018F8);
    if (g_0000000141C78ABF != 1)
    {
        if (nEvent == 21)
            szText = (const char*)sub_0000000140477C70(0x5522, g_00000001419018F8);
        else if (nEvent == 22)
            szText = (const char*)sub_0000000140477C70(0x5521, g_00000001419018F8);
    }
    return szText;
}

// While the time to leave hasn't come: shows the fatal error panel with its text. After it: closes the panel and goes on.
// 0x0000000140073770
Handle_14007A460 sub_0000000140073770(Handle_14007A460 tIn)
{
    sub_00000001407EA880()->b6710 = false;
    if (TIME_GetNanoseconds() < g_0000000141DD2368)
    {
        sub_000000014008B8C0();
        PanelEvent_140138E00("OpenPanel", "FatalErrorPanel", sizeof("FatalErrorPanel"));
        if (Widget* pPanel = FindTextPanel("FatalErrorPanel"))
        {
            const char* szText = EventText(g_0000000141DD2394);
            pPanel->tText.assign(szText, *szText ? strlen(szText) : 0);
            if (sub_00000001404B4670())
            {
                pPanel->Refresh();
                sub_00000001404B4F60();
            }
            sub_0000000140C088E0();
            sub_0000000140C0A3F0(sub_0000000140C088E0()->t46B8);
        }
        return Handle_14007A460(static_cast<Handle_14007A460&&>(tIn));
    }
    PanelEvent_140138E00("ClosePanel", "FatalErrorPanel", sizeof("FatalErrorPanel"));
    sub_0000000140091AD0();
    return tIn.TakeNext();
}
