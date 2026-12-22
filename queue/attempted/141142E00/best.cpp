struct _iobuf;
typedef struct _iobuf FILE;
extern "C" unsigned long long __cdecl _fread_nolock(void* pBuffer, unsigned long long nElementSize, unsigned long long nCount, FILE* pStream);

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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct FileBuf_141142E00
{
    void* pVtbl;                    // 0x00
    char* pGetBegin;                // 0x08
    char* pGetCur;                  // 0x10
    char* pGetEnd;                  // 0x18
    char* pPutBegin;                // 0x20
    char* pPutCur;                  // 0x28
    char* pPutEnd;                  // 0x30
    FILE* pFile;                    // 0x38
    char pad40[8];                  // 0x40
    char* pBuffer;                  // 0x48
    unsigned long long nBufferSize; // 0x50
    char aOneChar[2];               // 0x58
    char aPutback[6];               // 0x5A
    char* pSavedCur;                // 0x60
    char* pSavedEnd;                // 0x68
};

// underflow(): leaves putback mode by restoring the saved read area, sets up the read buffer on first use
// (heap if a size was set, else the one-char buffer), refills it from the file and returns the next byte, or -1.
// 0x0000000141142E00
int sub_0000000141142E00(FileBuf_141142E00* pThis)
{
    FILE* pFile = pThis->pFile;
    if (pFile)
    {
        char* pBegin = pThis->pGetBegin;
        if (pBegin == pThis->aPutback)
        {
            char* pCur = pThis->pSavedCur;
            char* pEnd = pThis->pSavedEnd;
            pBegin = pThis->pBuffer;
            pThis->pGetBegin = pBegin;
            pThis->pGetCur = pCur;
            pThis->pGetEnd = pEnd;
            if (pCur < pEnd)
                return static_cast<unsigned char>(*pCur);
        }
        if (!pBegin)
        {
            char* pStart;
            char* pEnd;
            if (pThis->nBufferSize)
            {
                pStart = pThis->pBuffer;
                if (!pStart)
                {
                    pStart = static_cast<char*>(GetAllocator()->Allocate(pThis->nBufferSize, 0x10));
                    pFile = pThis->pFile;
                    pThis->pBuffer = pStart;
                }
                pEnd = pStart + pThis->nBufferSize;
            }
            else
            {
                pStart = pThis->aOneChar;
                pEnd = pThis->aOneChar + 1;
            }
            pThis->pGetBegin = pStart;
            pThis->pGetCur = pEnd;
            pThis->pGetEnd = pEnd;
            pThis->pPutBegin = nullptr;
            pThis->pPutCur = nullptr;
            pThis->pPutEnd = nullptr;
            pBegin = pThis->pGetBegin;
        }
        unsigned long long nRead = _fread_nolock(pBegin, 1, pThis->pGetEnd - pBegin, pFile);
        if (nRead)
        {
            pBegin = pThis->pGetBegin;
            pThis->pGetCur = pBegin;
            pThis->pGetEnd = pBegin + nRead;
            return static_cast<unsigned char>(*pBegin);
        }
    }
    char* pBuffer = pThis->pBuffer;
    pThis->pGetBegin = pBuffer;
    pBuffer += pThis->nBufferSize;
    pThis->pGetCur = pBuffer;
    pThis->pGetEnd = pBuffer;
    return -1;
}
