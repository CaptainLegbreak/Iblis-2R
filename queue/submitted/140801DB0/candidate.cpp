extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140801DB0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

extern const char g_0000000141756BC0[];   // 0x0000000141756BC0
extern const char g_0000000141756B20[];   // 0x0000000141756B20
extern const char g_0000000141756B78[];   // 0x0000000141756B78

inline void ReleaseShared_140801DB0(Shared_140801DB0* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct Refs_140801DB0
{
    Shared_140801DB0* p20;                  // 0x20
    Shared_140801DB0* p28;                  // 0x28

    ~Refs_140801DB0()
    {
        ReleaseShared_140801DB0(p28);
        ReleaseShared_140801DB0(p20);
    }
};

struct Object_140801DB0
{
    const void* volatile pVtbl;             // 0x00
    char pad08[8];
    const void* pVtbl10;                    // 0x10
    char pad18[8];
    Refs_140801DB0 t20;                     // 0x20
};

// Destructor: installs its two vtables, releases the shared references at 0x28 and 0x20 and installs the second base's
// own vtable.
// 0x0000000140801DB0
void sub_0000000140801DB0(Object_140801DB0* pThis)
{ { void* q_; if (pThis) q_ = 0; else q_ = (void*)(pThis); if (q_) { _ReadWriteBarrier(); } }
    pThis->pVtbl = g_0000000141756BC0;
    pThis->pVtbl10 = g_0000000141756B20;
    pThis->t20.~Refs_140801DB0();
    pThis->pVtbl10 = g_0000000141756B78;
}
