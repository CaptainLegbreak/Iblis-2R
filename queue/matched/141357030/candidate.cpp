typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t, void* p) noexcept { return p; }
// A short-buffer string.
class String_141357030
{
public:
    String_141357030() : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
    }
    String_141357030* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// A string stream buffer: the get and put areas are reached through pointers to the pointers.
class StringBuf_141357030
{
public:
    String_141357030 GetString() const;

    void* pVtbl;                        // 0x00
    char aUnknown08[0x18];
    char** ppGetFirst;                  // 0x20
    char** ppPutFirst;                  // 0x28
    char aUnknown30[0x10];
    char** ppGetNext;                   // 0x40
    char** ppPutNext;                   // 0x48
    char aUnknown50[8];
    int* pGetCount;                     // 0x58
    char aUnknown60[0x10];
    char* pSeekHigh;                    // 0x70
    int nState;                         // 0x78
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_141357030(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Copies the buffer's text into pResult: the written part when writing is allowed, else the readable part.
// 0x0000000141357030
String_141357030* sub_0000000141357030(const StringBuf_141357030* pBuf, String_141357030* pResult)
{
    DroppedBuffer_141357030(3);
    new (pResult) String_141357030();
    int nState = pBuf->nState;
    if (!(nState & 2))
    {
        char* pNext = *pBuf->ppPutNext;
        if (pNext)
        {
            char* pBase = *pBuf->ppPutFirst;
            char* pEnd = pNext < pBuf->pSeekHigh ? pBuf->pSeekHigh : pNext;
            pResult->Assign(pBase, pEnd - pBase);
            return pResult;
        }
    }
    if (!(nState & 4))
    {
        char* pNext = *pBuf->ppGetNext;
        if (pNext)
        {
            char* pBase = *pBuf->ppGetFirst;
            pResult->Assign(pBase, pNext + *pBuf->pGetCount - pBase);
        }
    }
    return pResult;
}
