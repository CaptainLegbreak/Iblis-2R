extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140790C90
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

extern const char g_0000000141669A98[];   // 0x0000000141669A98
extern const char g_0000000141669A40[];   // 0x0000000141669A40
extern const char g_00000001416699F8[];   // 0x00000001416699F8

inline void ReleaseShared_140790C90(Shared_140790C90* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct Refs_140790C90
{
    Shared_140790C90* p20;                  // 0x20
    Shared_140790C90* p28;                  // 0x28

    ~Refs_140790C90()
    {
        ReleaseShared_140790C90(p28);
        ReleaseShared_140790C90(p20);
    }
};

struct Object_140790C90
{
    const void* volatile pVtbl;             // 0x00
    char pad08[8];
    const void* pVtbl10;                    // 0x10
    char pad18[8];
    Refs_140790C90 t20;                     // 0x20
};

// Destructor: installs its two vtables, releases the shared references at 0x28 and 0x20 and installs the second base's
// own vtable.
// 0x0000000140790C90
void sub_0000000140790C90(Object_140790C90* pThis)
{ { void* q_; if (pThis) q_ = 0; else q_ = (void*)(pThis); if (q_) { _ReadWriteBarrier(); } }
    pThis->pVtbl = g_0000000141669A98;
    pThis->pVtbl10 = g_0000000141669A40;
    pThis->t20.~Refs_140790C90();
    pThis->pVtbl10 = g_00000001416699F8;
}
