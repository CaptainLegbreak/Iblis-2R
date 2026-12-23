// Says which handle of a chain goes on: the next one once ten seconds have passed or the platform is done, else the
// same one after the waiting platform events are handled.
#include <new>
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Event_1400AF2B0
{
    long long aData[2];                     // 0x00
};
struct OptionalEvent_1400AEAB0
{
    Event_1400AF2B0 tValue;                 // 0x00
    bool bHasValue;                         // 0x10
};
struct EventQueue_1400AEAB0
{
    virtual OptionalEvent_1400AEAB0 Pop(const long long& nTimeout) = 0;   // slot 0
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual bool IsPaused() = 0;            // slot 7
    virtual bool IsClosed() = 0;            // slot 8
};
extern char g_0000000141A24A90;             // 0x0000000141A24A90
extern int g_0000000141D68298;              // 0x0000000141D68298
extern int g_0000000141ECE420;              // 0x0000000141ECE420
extern unsigned int g_0000000141ECE424;     // 0x0000000141ECE424
void sub_000000014007F750(int nEvent);   // 0x000000014007F750
void sub_00000001400F9B20(const Event_1400AF2B0* pEvent);   // 0x00000001400F9B20
void sub_00000001400892B0(int nId);   // 0x00000001400892B0
void* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0

struct Handle_1400AEAB0
{
    int nId;                                // 0x00

    Handle_1400AEAB0() {}
    Handle_1400AEAB0(Handle_1400AEAB0&& t) { const int n = t.nId; t.nId = 0; nId = n; }
    ~Handle_1400AEAB0() { const int n = nId; nId = 0; sub_00000001400892B0(n); }
    Handle_1400AEAB0& operator=(Handle_1400AEAB0&& t)
    {
        const int n = t.nId; t.nId = 0; const int nOld = nId; nId = n; sub_00000001400892B0(nOld);
        return *this;
    }
};
struct Entry_140087940
{
    char aSlot[0x28];                       // 0x00
    int nTarget;                            // 0x28
};
// The handle the source's entry forwards to (taken out of the entry), or an empty one.
static __forceinline Handle_1400AEAB0 Resolve(int nId)
{
    Handle_1400AEAB0 tResult;
    Entry_140087940* pEntry = (Entry_140087940*)sub_00000001400893F0(nId);
    if (!pEntry)
    {
        tResult.nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = nTarget;
        sub_00000001400892B0(0);
    }
    return tResult;
}

static __forceinline EventQueue_1400AEAB0* Queue()
{
    return reinterpret_cast<EventQueue_1400AEAB0*>(&g_0000000141A24A90);
}
static __forceinline void HandleEvents()
{
    const long long nTimeout = 0;
    OptionalEvent_1400AEAB0 tEvent = Queue()->Pop(nTimeout);
    while (tEvent.bHasValue)
    {
        sub_00000001400F9B20(&tEvent.tValue);
        tEvent.bHasValue = false;
        new (&tEvent) OptionalEvent_1400AEAB0(Queue()->Pop(nTimeout));
    }
}

// 0x00000001400AEAB0
Handle_1400AEAB0 sub_00000001400AEAB0(Handle_1400AEAB0 tHandle)
{
    const unsigned int nTicks = GetTickCount() - g_0000000141ECE424;
    if (nTicks > 10000)
    {
        sub_000000014007F750(7);
        const int nId = tHandle.nId;
        g_0000000141ECE420 = 1;
        g_0000000141D68298 = 0;
        return Resolve(nId);
    }
    if (Queue()->IsClosed())
        return Resolve(tHandle.nId);
    g_0000000141D68298 = Queue()->IsPaused() ? 1 : g_0000000141D68298;
    HandleEvents();
    if (g_0000000141D68298)
        return Resolve(tHandle.nId);
    return static_cast<Handle_1400AEAB0&&>(tHandle);
}
