struct Memory_140991890;
typedef void (*FreeFn_140991890)(Memory_140991890* pMemory, void* pBlock);

struct Memory_140991890
{
    void* pUser;
    void* pfnAlloc;
    FreeFn_140991890 pfnFree;   // 0x10
};

struct Stream_140991890
{
    void* pBase;                 // 0x00
    char pad8[0x20 - 8];
    void* pfnRead;               // 0x20
    char pad28[0x30 - 0x28];
    Memory_140991890* pMemory;   // 0x30
    unsigned char* pCursor;      // 0x38
    unsigned char* pLimit;       // 0x40
};

struct Face_140991890
{
    char pad0[0x28];
    Stream_140991890* pStream;   // 0x28
};

// 0x0000000140991890
void sub_0000000140991890(Face_140991890* pFace)
{
    Stream_140991890* pStream = pFace->pStream;
    if (pStream->pfnRead)
    {
        Memory_140991890* pMemory = pStream->pMemory;
        if (pStream->pBase)
            pMemory->pfnFree(pMemory, pStream->pBase);
        pStream->pBase = nullptr;
    }
    pStream->pCursor = nullptr;
    pStream->pLimit = nullptr;
}
