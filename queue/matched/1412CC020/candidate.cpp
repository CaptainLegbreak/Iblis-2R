// A string stream buffer: the get and put areas are reached through pointers to the pointers and counts.
struct Object_1412CC270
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

extern const char g_000000014170CCD0[];   // 0x000000014170CCD0
void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0
void sub_00000001412CC270(Object_1412CC270* pObject);   // 0x00000001412CC270

// Destroys the buffer: frees the text it allocated, clears both areas, then runs the base destructor.
// 0x00000001412CC020
void sub_00000001412CC020(Object_1412CC270* pBuf)
{
    pBuf->pVtbl = g_000000014170CCD0;
    if (pBuf->nState & 1)
    {
        char* pEnd = *pBuf->ppPutNext ? *pBuf->ppPutNext + *pBuf->pPutCount : *pBuf->ppGetNext + *pBuf->pGetCount;
        char* pBase = *pBuf->ppGetFirst;
        sub_0000000140752EC0(pBase, pEnd - pBase);
    }
    *pBuf->ppGetFirst = 0;
    *pBuf->ppGetNext = 0;
    *pBuf->pGetCount = 0;
    *pBuf->ppPutFirst = 0;
    *pBuf->ppPutNext = 0;
    *pBuf->pPutCount = 0;
    pBuf->nState &= ~1u;
    pBuf->pSeekHigh = 0;
    sub_00000001412CC270(pBuf);
}
