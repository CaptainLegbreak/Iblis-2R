extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchange)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Visitor_140E66560
{
    const void* pVtbl;                      // 0x00
    void* pTarget;                          // 0x08
};

class RefObject_000000014152BCA0
{
public:
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Visit(Visitor_140E66560* pVisitor);
    long volatile nRefCount;        // 0x08
};

extern RefObject_000000014152BCA0* g_0000000141D3BC28;   // 0x0000000141D3BC28
extern const char g_00000001416C0F88[];   // 0x00000001416C0F88

struct Object_140E5BA60;
void sub_0000000140E5BA60(Object_140E5BA60* pThis);   // 0x0000000140E5BA60

struct State_140E5D280
{
    char aPad00[0xA0];
    char aTarget[8];                        // 0xA0
    long volatile nReady;                   // 0xA8
};

// Holds a reference to the shared object while it is released.
struct Ref_140E66560
{
    RefObject_000000014152BCA0* pObject;

    Ref_140E66560(RefObject_000000014152BCA0* pFrom) : pObject(pFrom)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
    }
    ~Ref_140E66560()
    {
        RefObject_000000014152BCA0* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

// First time only: has the shared object visit the state's target, marks the state ready and, when asked, runs
// the follow-up step.
// 0x0000000140E5D280
void sub_0000000140E5D280(State_140E5D280* pState, bool bContinue)
{
    if (pState->nReady)
        return;
    Visitor_140E66560 tVisitor;
    tVisitor.pVtbl = g_00000001416C0F88;
    tVisitor.pTarget = pState->aTarget;
    {
        Ref_140E66560 tShared(g_0000000141D3BC28);
        tShared.pObject->Visit(&tVisitor);
    }
    _InterlockedExchange(&pState->nReady, 1);
    if (bContinue)
        sub_0000000140E5BA60((Object_140E5BA60*)pState);
}
