#include <intrin.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefCount_14133E490
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Listener_14133E490
{
    virtual void Slot0();
    virtual void Notify(void* pArg1, void* pArg2, void* pArg3);   // 0x08
};

struct Sink_14133E490
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Write(void* pArg1, void* pArg2, void* pArg3);   // 0x40
};

struct Settings_14133E490
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179
};

extern void* g_0000000141EBD620;   // 0x0000000141EBD620

struct Logger_14133E490
{
    char pad00[0xE8];
    Settings_14133E490* pSettings;          // 0xE8
    char padF0[0x1E8 - 0xF0];
    Sink_14133E490* pSink;                  // 0x1E8
    char pad1F0[0x258 - 0x1F0];
    Listener_14133E490* pListener;          // 0x258   weak reference: the object
    RefCount_14133E490* pListenerRef;       // 0x260   weak reference: the control block
};

// Forwards a message: when enabled and a sink exists, hands it to the listener if it is still alive, else to the sink.
// 0x000000014133E490
void sub_000000014133E490(Logger_14133E490* pThis, void* pArg1, void* pArg2, void* pArg3)
{
    if (pThis->pSettings && ((pThis->pSettings->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    if (!pThis->pSettings->bEnabled || !pThis->pSink)
        return;
    RefCount_14133E490* pRef = pThis->pListenerRef;
    if (pRef)
    {
        long nCount = pRef->nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&pRef->nUses, nCount + 1, nCount);
            if (nOld == nCount)
                break;
            nCount = nOld;
        }
        if (nCount == 0)
            pRef = nullptr;
    }
    if (pRef && pThis->pListener)
        pThis->pListener->Notify(pArg1, pArg2, pArg3);
    else
        pThis->pSink->Write(pArg1, pArg2, pArg3);
    if (pRef)
    {
        if (_InterlockedDecrement(&pRef->nUses) == 0)
        {
            pRef->Destroy();
            if (_InterlockedDecrement(&pRef->nWeaks) == 0)
                pRef->DeleteThis();
        }
    }
}
