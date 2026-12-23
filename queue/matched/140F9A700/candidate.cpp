extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Handle_0000000140FA82B0;
void sub_00000001409B2840(Handle_0000000140FA82B0* pHandle);   // 0x00000001409B2840
struct Holder_140F9BD20;
void sub_0000000140F9BD20(Handle_0000000140FA82B0* pHolder);   // 0x0000000140F9BD20
struct Object_0000000140FA2F70;
void sub_0000000140FA2F70(Object_0000000140FA2F70* pThis);   // 0x0000000140FA2F70
extern const char g_00000001417B6730[];   // 0x00000001417B6730

inline void Free_140F9A700(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_140F9A700
{
    void* p;
    ~Buffer_140F9A700()
    {
        if (p)
        {
            Free_140F9A700(p);
            p = 0;
        }
    }
};

struct Shared_140F9A700
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140F9A700
{
    Shared_140F9A700* p;
    ~Ref_140F9A700()
    {
        Shared_140F9A700* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140F9A700(pShared);
        }
    }
};

struct Object_140F9A700
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x140];
    Ref_140F9A700 t148;                     // 0x148
    char unk0x150[0x10];
    Ref_140F9A700 t160;                     // 0x160
    char unk0x168[0x28];
    char t190[8];                    // 0x190
    char unk0x198[0x8];
    char t1A0[8];                    // 0x1A0
    char unk0x1A8[0x18];
    Ref_140F9A700 t1C0;                     // 0x1C0
    Ref_140F9A700 t1C8;                     // 0x1C8
    Ref_140F9A700 t1D0;                     // 0x1D0
    char unk0x1D8[0x8];
    Buffer_140F9A700 t1E0;                  // 0x1E0
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x0000000140F9A700
void sub_0000000140F9A700(Object_140F9A700* pThis)
{
    pThis->pVtbl = g_00000001417B6730;
    pThis->t1E0.~Buffer_140F9A700();
    pThis->t1D0.~Ref_140F9A700();
    pThis->t1C8.~Ref_140F9A700();
    pThis->t1C0.~Ref_140F9A700();
    sub_00000001409B2840((Handle_0000000140FA82B0*)pThis->t1A0);
    sub_0000000140F9BD20((Handle_0000000140FA82B0*)((Holder_140F9BD20*)pThis->t190));
    pThis->t160.~Ref_140F9A700();
    pThis->t148.~Ref_140F9A700();
    sub_0000000140FA2F70((Object_0000000140FA2F70*)pThis);
}
