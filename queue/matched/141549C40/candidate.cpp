extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_141549C40
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

extern void* g_0000000141E76780;   // 0x0000000141E76780
extern Shared_141549C40* g_0000000141E76768;   // 0x0000000141E76768

// 0x0000000141549C40
void sub_0000000141549C40()
{
    if (g_0000000141E76780)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(g_0000000141E76780, 0);
        else
            sub_0000000140771F10(g_0000000141E76780, 0);
        g_0000000141E76780 = nullptr;
    }
    Shared_141549C40* pShared = g_0000000141E76768;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}
