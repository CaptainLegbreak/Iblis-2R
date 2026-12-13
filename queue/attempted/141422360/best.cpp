struct Buffer_141422360
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

extern Buffer_141422360* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_00000001407245B0(void* pList);   // 0x00000001407245B0

struct Builder_141422360
{
    void* pUnused00;                        // 0x00
    char* pText;                            // 0x08
    unsigned long long nLength;             // 0x10
    char pad18[0x18];                       // 0x18
    unsigned int nFlags;                    // 0x30
    char pad34[4];                          // 0x34
    Buffer_141422360* pBuffer;              // 0x38
    char tList[8];                          // 0x40
};

// 0x0000000141422360
void sub_0000000141422360(Builder_141422360* pBuilder)
{
    if (pBuilder->nFlags & 1)
    {
        Buffer_141422360* pBuffer = pBuilder->pBuffer;
        if (pBuffer != g_0000000141DEAF58)
        {
            pBuffer->pData[0] = 0;
            pBuffer->nSize = 0;
        }
    }

    sub_00000001407245B0(pBuilder->tList);
    pBuilder->nFlags = 0;
    pBuilder->pText[0] = 0;
    pBuilder->nLength = 0;
}
