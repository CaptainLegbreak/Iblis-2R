extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140E83C80(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// An intrusively counted object; the last release destroys it in place and frees its memory.
struct Counted_140E83C80
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Holder_140E83C80
{
    Counted_140E83C80* pShared;             // 0x00
    void* pBuffer;                          // 0x08
    char pad10[8];
    void* pExtra;                           // 0x18

    Holder_140E83C80* Reset();
};

// Frees the two buffers and drops the shared reference.
// 0x0000000140E83C80
Holder_140E83C80* Holder_140E83C80::Reset()
{
    if (pExtra)
    {
        FreeMemory_140E83C80(pExtra);
        pExtra = nullptr;
    }
    if (pBuffer)
    {
        FreeMemory_140E83C80(pBuffer);
        pBuffer = nullptr;
    }
    Counted_140E83C80* pOld = pShared;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        FreeMemory_140E83C80(pOld);
    }
    return this;
}
