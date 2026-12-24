extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Handle_0000000140F23F80;
void sub_000000014093FBF0(Handle_0000000140F23F80* pHandle);   // 0x000000014093FBF0
struct Holder_140F179F0;
void sub_0000000140F179F0(Handle_0000000140F23F80* pHolder);   // 0x0000000140F179F0
struct Object_0000000140F1EC40;
void sub_0000000140F1EC40(Object_0000000140F1EC40* pThis);   // 0x0000000140F1EC40
extern const char g_00000001416C9140[];   // 0x00000001416C9140

inline void Free_140F163D0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_140F163D0
{
    void* p;
    ~Buffer_140F163D0()
    {
        if (p)
        {
            Free_140F163D0(p);
            p = 0;
        }
    }
};

struct Shared_140F163D0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140F163D0
{
    Shared_140F163D0* p;
    ~Ref_140F163D0()
    {
        Shared_140F163D0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140F163D0(pShared);
        }
    }
};

struct Object_140F163D0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x140];
    Ref_140F163D0 t148;                     // 0x148
    char unk0x150[0x10];
    Ref_140F163D0 t160;                     // 0x160
    char unk0x168[0x28];
    char t190[8];                    // 0x190
    char unk0x198[0x8];
    char t1A0[8];                    // 0x1A0
    char unk0x1A8[0x18];
    Ref_140F163D0 t1C0;                     // 0x1C0
    Ref_140F163D0 t1C8;                     // 0x1C8
    Ref_140F163D0 t1D0;                     // 0x1D0
    char unk0x1D8[0x8];
    Buffer_140F163D0 t1E0;                  // 0x1E0
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x0000000140F163D0
void sub_0000000140F163D0(Object_140F163D0* pThis)
{
    pThis->pVtbl = g_00000001416C9140;
    pThis->t1E0.~Buffer_140F163D0();
    pThis->t1D0.~Ref_140F163D0();
    pThis->t1C8.~Ref_140F163D0();
    pThis->t1C0.~Ref_140F163D0();
    sub_000000014093FBF0((Handle_0000000140F23F80*)pThis->t1A0);
    sub_0000000140F179F0((Handle_0000000140F23F80*)((Holder_140F179F0*)pThis->t190));
    pThis->t160.~Ref_140F163D0();
    pThis->t148.~Ref_140F163D0();
    sub_0000000140F1EC40((Object_0000000140F1EC40*)pThis);
}
