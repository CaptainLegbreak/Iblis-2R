extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_1415D8460
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

extern void* g_0000000141F659F0;   // 0x0000000141F659F0
extern Shared_1415D8460* g_0000000141F659D8;   // 0x0000000141F659D8

// 0x00000001415D8460
void sub_00000001415D8460()
{
    if (g_0000000141F659F0)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(g_0000000141F659F0, 0);
        else
            sub_00000001407E3030(g_0000000141F659F0, 0);
        g_0000000141F659F0 = nullptr;
    }
    Shared_1415D8460* pShared = g_0000000141F659D8;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}
