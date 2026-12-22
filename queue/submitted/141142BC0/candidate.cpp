struct _iobuf;
extern "C" unsigned long long __cdecl fwrite(const void* pBuffer, unsigned long long nSize, unsigned long long nCount, _iobuf* pFile);

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// A stream buffer over a C file; output goes through a buffer of nBufferSize bytes, or one character when that is 0.
struct StreamBuffer_141142BC0
{
    void* pVtbl;          // 0x00
    char* pBack;          // 0x08
    char* pGet;           // 0x10
    char* pGetEnd;        // 0x18
    char* pPutBase;       // 0x20
    char* pPut;           // 0x28
    char* pPutEnd;        // 0x30
    _iobuf* pFile;        // 0x38
    char pad40[8];
    char* pBuffer;        // 0x48
    unsigned long long nBufferSize;   // 0x50
    char chPut;           // 0x58
    char chPutEnd;        // 0x59

    int sub_0000000141142BC0(int nChar);
};

// overflow(): sets up the put area on first use, stores the character, and writes the area to the file when it is
// full or when flushing (nChar == -1). Returns the character, 0 for a successful flush, or -1 on failure.
// 0x0000000141142BC0
int StreamBuffer_141142BC0::sub_0000000141142BC0(int nChar)
{
    if (!pFile)
        return -1;
    if (!pPutBase)
    {
        char* pBegin;
        char* pEnd;
        unsigned long long nSize = nBufferSize;
        if (nSize)
        {
            char* pBuf = pBuffer;
            if (!pBuf)
            {
                pBuf = (char*)GetAllocator()->Allocate(nSize, 0x10);
                pBuffer = pBuf;
            }
            pBegin = pBuf;
            pEnd = pBuf + (nBufferSize - 1);
        }
        else
        {
            pEnd = &chPutEnd;
            pBegin = &chPut;
        }
        pPutBase = pBegin;
        pPut = pBegin;
        pPutEnd = pEnd;
        pBack = nullptr;
        pGet = nullptr;
        pGetEnd = nullptr;
    }
    if (nChar != -1)
    {
        *pPut = (char)nChar;
        ++pPut;
    }
    char* p = pPut;
    if (p >= pPutEnd || nChar == -1)
    {
        unsigned long long n = p - pPutBase;
        if (fwrite(pPutBase, 1, n, pFile) == n)
            nChar = nChar == -1 ? 0 : nChar;
        else
            nChar = -1;
        pPut = pPutBase;
    }
    if (!nBufferSize)
    {
        pPutBase = nullptr;
        pPut = nullptr;
        pPutEnd = nullptr;
    }
    return nChar;
}
