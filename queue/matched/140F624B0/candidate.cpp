extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140F624B0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// An intrusively counted object; the last release destroys it in place and frees its memory.
struct Counted_140F624B0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Holder_140F624B0
{
    Counted_140F624B0* pShared;             // 0x00
    char pad08[8];
    void* pBuffer;                          // 0x10
    char pad18[8];
    void* pExtra;                           // 0x20

    Holder_140F624B0* Reset();
};

// Frees the two buffers and drops the shared reference.
// 0x0000000140F624B0
Holder_140F624B0* Holder_140F624B0::Reset()
{
    if (pExtra)
    {
        FreeMemory_140F624B0(pExtra);
        pExtra = nullptr;
    }
    if (pBuffer)
    {
        FreeMemory_140F624B0(pBuffer);
        pBuffer = nullptr;
    }
    Counted_140F624B0* pOld = pShared;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        FreeMemory_140F624B0(pOld);
    }
    return this;
}
