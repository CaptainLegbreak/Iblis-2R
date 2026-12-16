// A string stream buffer: the get and put areas are reached through pointers to the pointers and counts.
struct StringBuf_141357650
{
    const void* pVtbl;                  // 0x00
    char aUnknown08[0x10];
    char** ppGetFirst;                  // 0x18
    char** ppPutFirst;                  // 0x20
    char aUnknown28[0x10];
    char** ppGetNext;                   // 0x38
    char** ppPutNext;                   // 0x40
    char aUnknown48[8];
    int* pGetCount;                     // 0x50
    int* pPutCount;                     // 0x58
    char aUnknown60[8];
    char* pSeekHigh;                    // 0x68
    unsigned nState;                    // 0x70
};

extern const char g_00000001417FAAB8[];   // 0x00000001417FAAB8
void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90
void sub_00000001413578A0(StringBuf_141357650* pBuf);   // 0x00000001413578A0

// Destroys the buffer: frees the text it allocated, clears both areas, then runs the base destructor.
// 0x0000000141357650
void sub_0000000141357650(StringBuf_141357650* pBuf)
{
    pBuf->pVtbl = g_00000001417FAAB8;
    if (pBuf->nState & 1)
    {
        char* pEnd = *pBuf->ppPutNext ? *pBuf->ppPutNext + *pBuf->pPutCount : *pBuf->ppGetNext + *pBuf->pGetCount;
        char* pBase = *pBuf->ppGetFirst;
        sub_00000001407C3A90(pBase, pEnd - pBase);
    }
    *pBuf->ppGetFirst = 0;
    *pBuf->ppGetNext = 0;
    *pBuf->pGetCount = 0;
    *pBuf->ppPutFirst = 0;
    *pBuf->ppPutNext = 0;
    *pBuf->pPutCount = 0;
    pBuf->nState &= ~1u;
    pBuf->pSeekHigh = 0;
    sub_00000001413578A0(pBuf);
}
