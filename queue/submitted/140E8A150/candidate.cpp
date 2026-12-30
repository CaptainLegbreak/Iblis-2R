extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_0000000140E8ABC0(void*);   // 0x0000000140E8ABC0
// iblis: differs a delegate keeps its function as one on an untyped object
void sub_0000000140E8A5D0(void*);   // 0x0000000140E8A5D0
void sub_0000000140E8AD00(void*);   // 0x0000000140E8AD00
// iblis: differs a delegate keeps its function as one on an untyped object

// An object paired with the function to call on it.
struct Delegate_140F319A0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)(void*);             // 0x08
};
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70

static inline void Free_140E8A150(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct First_140E8A150
{
    virtual void Destroy(int nFlags);       // 0x00
};
struct Second_140E8A150
{
    virtual void Slot00();
    virtual void Destroy(int nFlags);       // 0x08
};

// The source of the events this object listens to; it counts the ones that hold it.
struct Source_140E8A150
{
    char unk000[0x0C];
    long volatile nHeld;                    // 0x00C
    char unk010[0x1F0 - 0x10];
    char tThird[0x18];                      // 0x1F0
    char tFirst[0x18];                      // 0x208
    char tSecond[0x18];                     // 0x220
};
struct SourceRef_140E8A150
{
    Source_140E8A150* p;

    void Reset()
    {
        Source_140E8A150* pOld = p;
        if (pOld)
        {
            p = nullptr;
            _InterlockedDecrement(&pOld->nHeld);
        }
    }
    ~SourceRef_140E8A150()
    {
        if (p)
            _InterlockedDecrement(&p->nHeld);
    }
};
struct Memory_140E8A150
{
    void* p;

    ~Memory_140E8A150()
    {
        if (p)
            Free_140E8A150(p);
        p = nullptr;
    }
};

extern const char g_00000001416C2710[];   // 0x00000001416C2710

struct Object_140E8A150
{
    const void* pVtbl;                      // 0x00

    char unk08[0x10];
    First_140E8A150* pFirst;                // 0x18
    Second_140E8A150* pSecond;              // 0x20
    char unk28[0x10];
    SourceRef_140E8A150 tSource;            // 0x38
    Memory_140E8A150 tMemory;               // 0x40
};

// Stops listening to its source, deletes the two objects it owns and lets go of the source.
// 0x0000000140E8A150
void sub_0000000140E8A150(Object_140E8A150* pThis)
{
    pThis->pVtbl = g_00000001416C2710;
    SourceRef_140E8A150& t = pThis->tSource;
    if (Source_140E8A150* const pSource = t.p)
    {
        Delegate_140F319A0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140E8ABC0;
        tDelegate.pObject = sub_00000001402DCFB0(pThis);
        sub_00000001408D2A70(pSource->tFirst, &tDelegate);
        Delegate_140F319A0 tDelegate2;
        tDelegate2.pfnCallback = sub_0000000140E8A5D0;
        tDelegate2.pObject = sub_00000001402DCFB0(pThis);
        sub_00000001408D2A70(t.p->tSecond, &tDelegate2);
        Delegate_140F319A0 tDelegate3;
        tDelegate3.pfnCallback = sub_0000000140E8AD00;
        tDelegate3.pObject = sub_00000001402DCFB0(pThis);
        sub_00000001408D2A70(t.p->tThird, &tDelegate3);
    }
    if (Second_140E8A150* const p = pThis->pSecond)
    {
        p->Destroy(0);
        Free_140E8A150(p);
    }
    pThis->pSecond = nullptr;
    if (First_140E8A150* const p = pThis->pFirst)
    {
        p->Destroy(0);
        Free_140E8A150(p);
    }
    pThis->pFirst = nullptr;
    pThis->tSource.Reset();
    pThis->tMemory.~Memory_140E8A150();
    pThis->tSource.~SourceRef_140E8A150();
}
