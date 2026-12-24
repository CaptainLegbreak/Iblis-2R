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

struct State_140E60310
{
    char aPad00[0x08];
    int n08;                                // 0x08
    char aPad0C[0x14];
    int n20;                                // 0x20
    char aPad24[0x14];
    void* p38;                              // 0x38
    int n40;                                // 0x40
    char aPad44[4];
    int n48;                                // 0x48
    char aPad4C[0x0C];
    int n58;                                // 0x58
    char aPad5C[4];
    bool b60;                               // 0x60
    char aPad61[0x0F];
    int n70;                                // 0x70
    char aPad74[0x0C];
    char aTarget[8];                        // 0x80
    long volatile nReady;                   // 0x88

    __forceinline void Reset()
    {
        p38 = nullptr;
        n40 = 0;
        n48 = 0;
        b60 = false;
        n58 = 0;
        n70 = 0;
        n08 = 0;
        n20 = 0;
    }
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
// its reset.
// 0x0000000140E60310
void sub_0000000140E60310(State_140E60310* pState, bool bContinue)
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
        pState->Reset();
}
