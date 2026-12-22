extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchange)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Visitor_140EEA890
{
    const void* pVtbl;                      // 0x00
    void* pTarget;                          // 0x08
};

class RefObject_00000001415BA440
{
public:
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Visit(Visitor_140EEA890* pVisitor);
    long volatile nRefCount;        // 0x08
};

extern RefObject_00000001415BA440* g_0000000141E2AED8;   // 0x0000000141E2AED8
extern const char g_00000001417AE558[];   // 0x00000001417AE558

struct State_140EE45E0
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
struct Ref_140EEA890
{
    RefObject_00000001415BA440* pObject;

    Ref_140EEA890(RefObject_00000001415BA440* pFrom) : pObject(pFrom)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
    }
    ~Ref_140EEA890()
    {
        RefObject_00000001415BA440* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

// First time only: has the shared object visit the state's target, marks the state ready and, when asked, runs
// its reset.
// 0x0000000140EE45E0
void sub_0000000140EE45E0(State_140EE45E0* pState, bool bContinue)
{
    if (pState->nReady)
        return;
    Visitor_140EEA890 tVisitor;
    tVisitor.pVtbl = g_00000001417AE558;
    tVisitor.pTarget = pState->aTarget;
    {
        Ref_140EEA890 tShared(g_0000000141E2AED8);
        tShared.pObject->Visit(&tVisitor);
    }
    _InterlockedExchange(&pState->nReady, 1);
    if (bContinue)
        pState->Reset();
}
