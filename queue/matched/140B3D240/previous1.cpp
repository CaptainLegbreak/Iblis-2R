extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

struct Entry_140B3D650
{
    char aKey[16];                          // 0x00
    unsigned int nPages;                    // 0x10
    unsigned char* pPages;                  // 0x18
    unsigned char* pBits;                   // 0x20
};
struct EmplaceResult_140B3D650
{
    Entry_140B3D650* pEntry;                // 0x00
    bool bInserted;                         // 0x08
};
struct Key_140B3D650;
struct Map_140B3D650
{
    EmplaceResult_140B3D650 Emplace(const Key_140B3D650& tKey);   // 0x0000000140B3D650
};

typedef void* (*Alloc_140B2F0D0)(void* pContext, void* pOld, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nLine);
struct Adapter_140B2F0D0
{
    const void* pVtbl;                      // 0x00
    Alloc_140B2F0D0 pfnAlloc;               // 0x08
    void* pContext;                         // 0x10

    void* Allocate(unsigned long long nSize, unsigned long long nAlign, const char* szTag) { return pfnAlloc(pContext, nullptr, nSize, nAlign, true, szTag, 0); }
    void Free(void* pMemory)
    {
        if (pMemory)
            pfnAlloc(pContext, pMemory, 0, 0, true, nullptr, 0);
    }
};
Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0

struct Cache_140B3D240
{
    char pad00[8];
    Map_140B3D650 tFiles;                   // 0x08

    bool SetPages(const Key_140B3D650& tKey, unsigned int nPages);
};

// Gives a file's entry room for a byte and a bit for each of its pages, all zero; nothing changes when it has that many
// already.
// 0x0000000140B3D240
bool Cache_140B3D240::SetPages(const Key_140B3D650& tKey, unsigned int nPages)
{
    EmplaceResult_140B3D650 tResult = tFiles.Emplace(tKey);
    Entry_140B3D650* pEntry = tResult.pEntry;
    if (!tResult.bInserted)
    {
        if (pEntry->nPages == nPages)
            return false;
        void* pOld = pEntry->pPages;
        sub_0000000140B2F0D0()->Free(pOld);
    }
    const unsigned long long nBytes = (unsigned long long)((nPages + 7) / 8) + nPages;
    pEntry->nPages = nPages;
    unsigned char* pMemory = nBytes ? (unsigned char*)sub_0000000140B2F0D0()->Allocate(nBytes, 16, "") : nullptr;
    pEntry->pPages = pMemory;
    pEntry->pBits = nBytes ? pMemory + nPages : nullptr;
    memset(pMemory, 0, nBytes);
    return false;
}
