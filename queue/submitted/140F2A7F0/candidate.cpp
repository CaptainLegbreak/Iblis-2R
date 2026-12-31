// iblis: std:c++17
#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

// A bound call: an object and the function to call with it.
struct Delegate_1408D2B50
{
    void* pOwner;                           // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct Event_1408D2B50
{
    void* pHandlers;                        // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0c
    long volatile nLock;                    // 0x10
    int nRemoved;                           // 0x14
};
Event_1408D2B50* sub_00000001408D2B50(Event_1408D2B50* pThis, const Delegate_1408D2B50* pHandler);   // 0x00000001408D2B50
struct Delegate_140F319A0;
void sub_00000001408D2A70(void* pThis, Delegate_140F319A0* pHandler);   // 0x00000001408D2A70

struct Shared_0000000140F2B910
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                  // 0x08 (the release below is a lock xadd)
    char a0c[0x28 - 0x0c];
    Event_1408D2B50 tChanged;               // 0x28
    char a40[0x58 - 0x40];
    Event_1408D2B50 tReloaded;              // 0x58
};
struct Ref_0000000140F17E50
{
    Shared_0000000140F2B910* pObject;
};
struct Registry_0000000140F17E50;
struct Handle_0000000140F2B910
{
    Shared_0000000140F2B910* pObject;       // 0x00
    Registry_0000000140F17E50* pRegistry;   // 0x08

    __forceinline ~Handle_0000000140F2B910()
    {
        Shared_0000000140F2B910* const p = pObject;
        if (p && p->nRefs-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};
struct Registry_0000000140F17E50
{
    Handle_0000000140F2B910 sub_0000000140F2B910(const Ref_0000000140F17E50& tSource, bool bFlag, void* pArg);   // 0x0000000140F2B910
};
struct Value_140F2B650;
Value_140F2B650* sub_0000000140F2B650(Value_140F2B650* pThis, const Value_140F2B650* pOther);   // 0x0000000140F2B650

struct Context_140F2A7F0
{
    virtual void Slot0();
    virtual Registry_0000000140F17E50* GetRegistry();
};
struct Control_140F2A6F0;
void sub_0000000140F2AFB0(Control_140F2A6F0* pControl, bool bLoaded);   // 0x0000000140F2AFB0
// iblis: differs the second argument is one byte: this caller sets only its low byte
void sub_0000000140F2A950(void* pObject);   // 0x0000000140F2A950
// iblis: differs called through a listener, which passes the object it was bound with

struct LoadFlags
{
    bool bAsync;
    bool bKeep;

    LoadFlags(bool a, bool k) : bAsync(a), bKeep(k) {}
};
struct Control_140F2A6F0
{
    char a00[0x40];
    Context_140F2A7F0* pContext;            // 0x40
    char a48[0x150 - 0x48];
    Ref_0000000140F17E50 tSource;           // 0x150
    char a158[0x9c0 - 0x158];
    Handle_0000000140F2B910 tAsset;         // 0x9c0

    __forceinline Delegate_1408D2B50 GetHandler()
    {
        Delegate_1408D2B50 tHandler;
        tHandler.pfnCall = sub_0000000140F2A950;
        tHandler.pOwner = sub_00000001402DCFB0(this);
        return tHandler;
    }
    bool sub_0000000140F2A7F0();
};

// Loads its asset again: stops listening to the old one, makes the new one and listens to that.
// 0x0000000140F2A7F0
bool Control_140F2A6F0::sub_0000000140F2A7F0()
{
    if (Shared_0000000140F2B910* const pOld = tAsset.pObject)
    {
        sub_00000001408D2A70(&pOld->tChanged, reinterpret_cast<Delegate_140F319A0*>(&GetHandler()));
        sub_00000001408D2A70(&tAsset.pObject->tReloaded, reinterpret_cast<Delegate_140F319A0*>(&GetHandler()));
    }
    // The original doesn't set the bFlag argument, which the callee never reads; what its source passes isn't known.
    sub_0000000140F2B650(reinterpret_cast<Value_140F2B650*>(&tAsset),
                             reinterpret_cast<const Value_140F2B650*>(&static_cast<const Handle_0000000140F2B910&>(
                                 pContext->GetRegistry()->sub_0000000140F2B910(
                                     tSource, false, const_cast<LoadFlags*>(&static_cast<const LoadFlags&>(LoadFlags{ false, true }))))));
    if (Shared_0000000140F2B910* const pNew = tAsset.pObject)
    {
        sub_00000001408D2B50(&pNew->tChanged, &GetHandler());
        sub_00000001408D2B50(&tAsset.pObject->tReloaded, &GetHandler());
    }
    sub_0000000140F2AFB0(this, true);
    return true;
}
