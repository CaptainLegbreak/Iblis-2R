// Says which handle of a chain goes on: the next one once ten seconds have passed or the platform is done, else the
// same one after the waiting platform events are handled.
#include <new>
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Event_14009E4A0
{
    long long aData[2];                     // 0x00
};
struct OptionalEvent_14009DCA0
{
    Event_14009E4A0 tValue;                 // 0x00
    bool bHasValue;                         // 0x10
};
struct EventQueue_14009DCA0
{
    virtual OptionalEvent_14009DCA0 Pop(const long long& nTimeout) = 0;   // slot 0
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual bool IsPaused() = 0;            // slot 7
    virtual bool IsClosed() = 0;            // slot 8
};
extern char g_0000000141935890;             // 0x0000000141935890
extern int g_0000000141C7906C;              // 0x0000000141C7906C
extern int g_0000000141DDF148;              // 0x0000000141DDF148
extern unsigned int g_0000000141DDF14C;     // 0x0000000141DDF14C
void sub_0000000140073650(int nEvent);   // 0x0000000140073650
void sub_00000001400DDC30(const Event_14009E4A0* pEvent);   // 0x00000001400DDC30
void sub_000000014007A460(int nId);   // 0x000000014007A460
void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0

struct Handle_14009DCA0
{
    int nId;                                // 0x00

    Handle_14009DCA0() {}
    Handle_14009DCA0(Handle_14009DCA0&& t) { const int n = t.nId; t.nId = 0; nId = n; }
    ~Handle_14009DCA0() { const int n = nId; nId = 0; sub_000000014007A460(n); }
    Handle_14009DCA0& operator=(Handle_14009DCA0&& t)
    {
        const int n = t.nId; t.nId = 0; const int nOld = nId; nId = n; sub_000000014007A460(nOld);
        return *this;
    }
};
struct Entry_140078AF0
{
    char aSlot[0x28];                       // 0x00
    int nTarget;                            // 0x28
};
// The handle the source's entry forwards to (taken out of the entry), or an empty one.
static __forceinline Handle_14009DCA0 Resolve(int nId)
{
    Handle_14009DCA0 tResult;
    Entry_140078AF0* pEntry = (Entry_140078AF0*)sub_000000014007A5A0(nId);
    if (!pEntry)
    {
        tResult.nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = nTarget;
        sub_000000014007A460(0);
    }
    return tResult;
}

static __forceinline EventQueue_14009DCA0* Queue()
{
    return reinterpret_cast<EventQueue_14009DCA0*>(&g_0000000141935890);
}
static __forceinline void HandleEvents()
{
    const long long nTimeout = 0;
    OptionalEvent_14009DCA0 tEvent = Queue()->Pop(nTimeout);
    while (tEvent.bHasValue)
    {
        sub_00000001400DDC30(&tEvent.tValue);
        tEvent.bHasValue = false;
        new (&tEvent) OptionalEvent_14009DCA0(Queue()->Pop(nTimeout));
    }
}

// 0x000000014009DCA0
Handle_14009DCA0 sub_000000014009DCA0(Handle_14009DCA0 tHandle)
{
    const unsigned int nTicks = GetTickCount() - g_0000000141DDF14C;
    if (nTicks > 10000)
    {
        sub_0000000140073650(7);
        const int nId = tHandle.nId;
        g_0000000141DDF148 = 1;
        g_0000000141C7906C = 0;
        return Resolve(nId);
    }
    if (Queue()->IsClosed())
        return Resolve(tHandle.nId);
    g_0000000141C7906C = Queue()->IsPaused() ? 1 : g_0000000141C7906C;
    HandleEvents();
    if (g_0000000141C7906C)
        return Resolve(tHandle.nId);
    return static_cast<Handle_14009DCA0&&>(tHandle);
}
