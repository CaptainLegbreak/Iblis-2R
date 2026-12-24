// Handles the waiting platform events, then says which handle of a chain goes on: the next one once ten seconds have
// passed or nothing is paused, the same one while it is.
#include <new>
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Event_14009E4A0
{
    long long aData[2];                     // 0x00
};
struct OptionalEvent_14009E4A0
{
    Event_14009E4A0 tValue;                 // 0x00
    bool bHasValue;                         // 0x10
};
struct EventQueue_14009E4A0
{
    virtual OptionalEvent_14009E4A0 Pop(const long long& nTimeout) = 0;   // slot 0
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual bool IsActive() = 0;            // slot 7
};
extern char g_0000000141935890;             // 0x0000000141935890
extern int g_0000000141C7909C;              // 0x0000000141C7909C
extern int g_0000000141C7906C;              // 0x0000000141C7906C
extern unsigned int g_0000000141DDF144;     // 0x0000000141DDF144
void sub_00000001402C1B50();   // 0x00000001402C1B50
void sub_00000001400DDC30(const Event_14009E4A0* pEvent);   // 0x00000001400DDC30
void sub_000000014007A460(int nId);   // 0x000000014007A460
void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0

struct Handle_14009E4A0
{
    int nId;                                // 0x00

    Handle_14009E4A0() {}
    Handle_14009E4A0(Handle_14009E4A0&& t) { const int n = t.nId; t.nId = 0; nId = n; }
    ~Handle_14009E4A0() { const int n = nId; nId = 0; sub_000000014007A460(n); }
    Handle_14009E4A0& operator=(Handle_14009E4A0&& t)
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
static __forceinline Handle_14009E4A0 Resolve(int nId)
{
    Handle_14009E4A0 tResult;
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

static __forceinline EventQueue_14009E4A0* Queue()
{
    return reinterpret_cast<EventQueue_14009E4A0*>(&g_0000000141935890);
}
static __forceinline void HandleEvents()
{
    if (g_0000000141C7909C == 0)
        sub_00000001402C1B50();
    const long long nTimeout = 0;
    OptionalEvent_14009E4A0 tEvent = Queue()->Pop(nTimeout);
    while (tEvent.bHasValue)
    {
        sub_00000001400DDC30(&tEvent.tValue);
        tEvent.bHasValue = false;
        new (&tEvent) OptionalEvent_14009E4A0(Queue()->Pop(nTimeout));
    }
    if (g_0000000141C7909C == 5 || g_0000000141C7909C == 6)
        g_0000000141C7906C = !Queue()->IsActive() ? 0 : g_0000000141C7906C;
}

// 0x000000014009E4A0
Handle_14009E4A0 sub_000000014009E4A0(Handle_14009E4A0 tHandle)
{
    HandleEvents();
    const unsigned int nTicks = GetTickCount() - g_0000000141DDF144;
    if (nTicks > 10000)
        return Resolve(tHandle.nId);
    if (g_0000000141C7906C)
        return static_cast<Handle_14009E4A0&&>(tHandle);
    return Resolve(tHandle.nId);
}
