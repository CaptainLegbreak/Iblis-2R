extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140EDE180(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// An intrusively counted object; the last release destroys it in place and frees its memory.
struct Counted_140EDE180
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Holder_140EDE180
{
    Counted_140EDE180* pShared;             // 0x00
    char pad08[8];
    void* pBuffer;                          // 0x10
    char pad18[8];
    void* pExtra;                           // 0x20

    Holder_140EDE180* Reset();
};

// Frees the two buffers and drops the shared reference.
// 0x0000000140EDE180
Holder_140EDE180* Holder_140EDE180::Reset()
{
    if (pExtra)
    {
        FreeMemory_140EDE180(pExtra);
        pExtra = nullptr;
    }
    if (pBuffer)
    {
        FreeMemory_140EDE180(pBuffer);
        pBuffer = nullptr;
    }
    Counted_140EDE180* pOld = pShared;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        FreeMemory_140EDE180(pOld);
    }
    return this;
}
