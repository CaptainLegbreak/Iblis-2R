bool sub_000000014006E4A0(void* pSet, void** ppItem);   // 0x000000014006E4A0
void sub_000000014011D1A0(void* pCtx);   // 0x000000014011D1A0
void sub_0000000140238090(void* pCtx);   // 0x0000000140238090
void* sub_0000000140244490();   // 0x0000000140244490

struct Ctx_1400CF6D0
{
    char pad0[0xC];
    int state;              // 0x0C
    char pad1[0x28 - 0x10];
    unsigned int rngLo;     // 0x28
    unsigned int rngHi;     // 0x2C
    char pad2[0x128 - 0x30];
    int init;               // 0x128
    char pad3[0x138 - 0x12C];
    long long counter;      // 0x138
};

inline unsigned long long NextRng_1400CF6D0(Ctx_1400CF6D0* pCtx)
{
    unsigned long long t = (unsigned long long)pCtx->rngLo * 0x6ac690c5u + pCtx->rngHi;
    pCtx->rngLo = (unsigned int)t;
    pCtx->rngHi = (unsigned int)(t >> 32);
    return t;
}

// 0x00000001400CF6D0
bool sub_00000001400CF6D0(Ctx_1400CF6D0* pThis)
{
    if (pThis->init == 0)
    {
        unsigned long long t = NextRng_1400CF6D0(pThis);
        pThis->init = 1;
        pThis->counter = (long long)(t & 0x3F);
    }
    long long n = pThis->counter;
    if (n % 64 == 0 && pThis->state != 1)
    {
        pThis->state = 1;
        sub_0000000140238090(pThis);
        void* pBase = sub_0000000140244490();
        void* pTmp = pThis;
        sub_000000014006E4A0((char*)pBase + 0x148, &pTmp);
        n = pThis->counter;
    }
    pThis->counter = n + 1;
    if (pThis->state == 2)
    {
        pThis->counter += NextRng_1400CF6D0(pThis) & 0x3F;
        pThis->state = 0;
        sub_0000000140238090(pThis);
        void* pBase = sub_0000000140244490();
        void* pTmp = pThis;
        sub_000000014006E4A0((char*)pBase + 0x148, &pTmp);
    }
    sub_000000014011D1A0(pThis);
    return true;
}
