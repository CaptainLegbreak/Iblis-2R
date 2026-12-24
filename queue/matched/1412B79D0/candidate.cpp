#include <atomic>

struct Listener_1412B79D0;

// The shared pointer's control block.
struct RefCount_1412B79D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;     // 0x08
    std::atomic<int> nWeaks;    // 0x0C

    bool Lock()
    {
        int nCount;
        do
        {
            nCount = nUses.load();
            if (nCount == 0)
                return false;
        } while (!nUses.compare_exchange_strong(nCount, nCount + 1));
        return true;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};

struct WeakPtr_1412B79D0
{
    Listener_1412B79D0* pObject;                  // 0x00
    RefCount_1412B79D0* pRep;       // 0x08
};
struct StrongPtr_1412B79D0
{
    Listener_1412B79D0* pObject = nullptr;
    RefCount_1412B79D0* pRep = nullptr;

    StrongPtr_1412B79D0(const WeakPtr_1412B79D0& tWeak)
    {
        pRep = tWeak.pRep;
        if (pRep)
        {
            if (pRep->Lock())
                pObject = tWeak.pObject;
            else
                pRep = nullptr;
        }
    }

    ~StrongPtr_1412B79D0()
    {
        if (pRep)
            pRep->Release();
    }
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Listener_1412B79D0
{
    virtual void Slot0();
    virtual void Notify(void* pArg1, void* pArg2, void* pArg3);   // 0x08
};

struct Sink_1412B79D0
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

struct Settings_1412B79D0
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179
};

extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct Logger_1412B79D0
{
    char pad00[0xE8];
    Settings_1412B79D0* pSettings;          // 0xE8
    char padF0[0x1E8 - 0xF0];
    Sink_1412B79D0* pSink;                  // 0x1E8
    char pad1F0[0x258 - 0x1F0];
    WeakPtr_1412B79D0 tListener;            // 0x258
};

// Forwards a message: when enabled and a sink exists, hands it to the listener if it is still alive, else to the sink.
// 0x00000001412B79D0
void sub_00000001412B79D0(Logger_1412B79D0* pThis, void* pArg1, void* pArg2, void* pArg3)
{
    if (pThis->pSettings && (bool)((pThis->pSettings->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    if (!pThis->pSettings->bEnabled || !pThis->pSink)
        return;
    StrongPtr_1412B79D0 tListener(pThis->tListener);
    if (tListener.pObject)
        tListener.pObject->Notify(pArg1, pArg2, pArg3);
    else
        pThis->pSink->Write(pArg1, pArg2, pArg3);
}
