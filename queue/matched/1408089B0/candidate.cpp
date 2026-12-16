typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

inline void* Alloc_1408089B0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

// Mersenne twister: 624 words of state and the next index.
struct Twister_1408089B0
{
    unsigned int* pState;       // 0x00
    unsigned int nIndex;        // 0x08
};

// 0x00000001408089B0
Twister_1408089B0* sub_00000001408089B0(Twister_1408089B0* pThis)
{
    pThis->pState = nullptr;
    pThis->nIndex = 0;
    unsigned int* pState = (unsigned int*)Alloc_1408089B0(0x9C0, 0x10);
    pThis->pState = pState;
    if (pState)
    {
        pState[0] = 5489;
        for (unsigned int i = 1; i < 624; ++i)
            pState[i] = 1812433253 * (pState[i - 1] ^ (pState[i - 1] >> 30)) + i;
        pThis->nIndex = 624;
    }
    return pThis;
}
