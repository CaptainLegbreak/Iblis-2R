#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CCA320
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CCA320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CCA320* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CCA320* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CCA320*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

void sub_0000000140174090(unsigned char nMode);   // 0x0000000140174090
// iblis: differs the callee ignores its argument; this caller passes its own byte straight through
bool sub_00000001401743A0(unsigned char nMode);   // 0x00000001401743A0
// iblis: differs the callee ignores its argument; this caller passes its own byte straight through
int sub_00000001400658B0(); // 0x00000001400658B0
int sub_0000000140065940(); // 0x0000000140065940
void sub_00000001401A0330(int nX, int nY, void* pArg3, void* pArg4, int nFlag);   // 0x00000001401A0330
inline void* OpenDialog_140174AE0(int nX, int nY, bool (*pfnClose)(unsigned char))
{
    // The tree declares the dialog opener as void; this caller keeps the dialog it returns.
    using Fn = void* (*)(int, int, void*, void*, int);
    return reinterpret_cast<Fn>(sub_00000001401A0330)(nX, nY, (void*)pfnClose, nullptr, 0);
}
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDAFC8;   // 0x0000000141EDAFC8

// Toggles the hire menu: closes it when open, else opens its dialog centred on screen and the HireMenuPanel.
// 0x0000000140174AE0
bool sub_0000000140174AE0(unsigned char nMode)
{
    sub_0000000140174090(nMode);
    if (g_0000000141EDAFC8)
    {
        sub_00000001401743A0(nMode);
        return false;
    }
    int nWidth = sub_0000000140065940() / 2;
    int nHeight = (sub_00000001400658B0() - 0x1EA) / 2;
    g_0000000141EDAFC8 = OpenDialog_140174AE0(nHeight, nWidth - 0xC3, sub_00000001401743A0);
    unsigned long long nValue = 0;
    sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
    auto nAction = HashName("OpenPanel");
    auto nTarget = HashName("PanelManager");
    Event_140CCA320 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "HireMenuPanel", sizeof("HireMenuPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
    return true;
}
