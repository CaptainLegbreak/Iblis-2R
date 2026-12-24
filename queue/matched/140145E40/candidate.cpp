#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C4F430
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C4F430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C4F430* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C4F430* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C4F430*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

void sub_00000001401453F0(unsigned char nMode);   // 0x00000001401453F0
// iblis: differs the callee ignores its argument; this caller passes its own byte straight through
bool sub_0000000140145720(unsigned char nMode);   // 0x0000000140145720
// iblis: differs the callee ignores its argument; this caller passes its own byte straight through
int sub_00000001400609B0(); // 0x00000001400609B0
int sub_0000000140060A40(); // 0x0000000140060A40
void sub_0000000140164DD0(int nX, int nY, void* pArg3, void* pArg4, int nFlag);   // 0x0000000140164DD0
inline void* OpenDialog_140145E40(int nX, int nY, bool (*pfnClose)(unsigned char))
{
    // The tree declares the dialog opener as void; this caller keeps the dialog it returns.
    using Fn = void* (*)(int, int, void*, void*, int);
    return reinterpret_cast<Fn>(sub_0000000140164DD0)(nX, nY, (void*)pfnClose, nullptr, 0);
}
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBD58;   // 0x0000000141DEBD58

// Toggles the hire menu: closes it when open, else opens its dialog centred on screen and the HireMenuPanel.
// 0x0000000140145E40
bool sub_0000000140145E40(unsigned char nMode)
{
    sub_00000001401453F0(nMode);
    if (g_0000000141DEBD58)
    {
        sub_0000000140145720(nMode);
        return false;
    }
    int nWidth = sub_0000000140060A40() / 2;
    int nHeight = (sub_00000001400609B0() - 0x1EA) / 2;
    g_0000000141DEBD58 = OpenDialog_140145E40(nHeight, nWidth - 0xC3, sub_0000000140145720);
    unsigned long long nValue = 0;
    sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
    auto nAction = HashName("OpenPanel");
    auto nTarget = HashName("PanelManager");
    Event_140C4F430 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "HireMenuPanel", sizeof("HireMenuPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
    return true;
}
