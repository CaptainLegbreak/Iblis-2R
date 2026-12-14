extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

extern void* g_0000000141E5AD88;   // 0x0000000141E5AD88
extern unsigned int g_0000000141E5AD90;   // 0x0000000141E5AD90
extern unsigned int g_0000000141E5AD94;   // 0x0000000141E5AD94
extern bool g_0000000141E5AD98;   // 0x0000000141E5AD98

struct Payload_140CA01E0
{
    void* _unk00;               // 0x00
    const void* pData;          // 0x08
    unsigned long long nSize;   // 0x10
    char tExtra[8];             // 0x18
};

void sub_0000000140C9FBA0(void* pThis, unsigned int nCount);   // 0x0000000140C9FBA0
void* sub_00000001407B9990();   // 0x00000001407B9990
void sub_00000001407BB2F0(void* pTarget, void* pExtra);   // 0x00000001407BB2F0

struct FlagReset_140CA01E0
{
    ~FlagReset_140CA01E0() { g_0000000141E5AD98 = false; }
};

// 0x0000000140CA01E0
void sub_0000000140CA01E0(void* pThis, Payload_140CA01E0** ppPayload, const int* pStatus)
{
    FlagReset_140CA01E0 tReset;
    if (*pStatus == 3)
    {
        unsigned int nCount = (unsigned int)((*ppPayload)->nSize >> 3);
        if (nCount >= g_0000000141E5AD90 && nCount > g_0000000141E5AD94)
            sub_0000000140C9FBA0(pThis, nCount);
        g_0000000141E5AD90 = nCount;
        memcpy(g_0000000141E5AD88, (*ppPayload)->pData, (*ppPayload)->nSize);
        void* pTarget = sub_00000001407B9990();
        sub_00000001407BB2F0(pTarget, (*ppPayload)->tExtra);
    }
}
