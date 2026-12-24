extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

extern void* g_0000000141D6B9B8;   // 0x0000000141D6B9B8
extern unsigned int g_0000000141D6B9C0;   // 0x0000000141D6B9C0
extern unsigned int g_0000000141D6B9C4;   // 0x0000000141D6B9C4
extern bool g_0000000141D6455C;   // 0x0000000141D6455C

struct Payload_140C246D0
{
    void* _unk00;               // 0x00
    const void* pData;          // 0x08
    unsigned long long nSize;   // 0x10
    char tExtra[8];             // 0x18
};

void sub_0000000140C24090(void* pThis, unsigned int nCount);   // 0x0000000140C24090
void* sub_0000000140749CE0();   // 0x0000000140749CE0
void sub_000000014074B4D0(void* pTarget, void* pExtra);   // 0x000000014074B4D0

struct FlagReset_140C246D0
{
    ~FlagReset_140C246D0() { g_0000000141D6455C = false; }
};

// 0x0000000140C246D0
void sub_0000000140C246D0(void* pThis, Payload_140C246D0** ppPayload, const int* pStatus)
{
    FlagReset_140C246D0 tReset;
    if (*pStatus == 3)
    {
        unsigned int nCount = (unsigned int)((*ppPayload)->nSize >> 3);
        if (nCount >= g_0000000141D6B9C0 && nCount > g_0000000141D6B9C4)
            sub_0000000140C24090(pThis, nCount);
        g_0000000141D6B9C0 = nCount;
        memcpy(g_0000000141D6B9B8, (*ppPayload)->pData, (*ppPayload)->nSize);
        void* pTarget = sub_0000000140749CE0();
        sub_000000014074B4D0(pTarget, (*ppPayload)->tExtra);
    }
}
