extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct Entry_140AC3690
{
    char aKey[16];                          // 0x00
    unsigned int nPages;                    // 0x10
    unsigned char* pPages;                  // 0x18
    unsigned char* pBits;                   // 0x20
};
struct EmplaceResult_140AC3690
{
    Entry_140AC3690* pEntry;                // 0x00
    bool bInserted;                         // 0x08
};
struct Key_140AC3690;
struct Map_140AC3690
{
    EmplaceResult_140AC3690 Emplace(const Key_140AC3690& tKey);   // 0x0000000140AC3690
};

typedef void* (*Alloc_140AB60C0)(void* pContext, void* pOld, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nLine);
struct Hooks_140AC6E00
{
    const void* pVtbl;                      // 0x00
    Alloc_140AB60C0 pfnAlloc;               // 0x08
    void* pContext;                         // 0x10

    void* Allocate(unsigned long long nSize, unsigned long long nAlign, const char* szTag) { return pfnAlloc(pContext, nullptr, nSize, nAlign, true, szTag, 0); }
};
Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0

struct Cache_140AC3280
{
    char pad00[8];
    Map_140AC3690 tFiles;                   // 0x08

    char StorePages(const Key_140AC3690& tKey, const void* pPages, unsigned int nPages);
};

// Stores a file's page bytes in its entry and marks every page as present; 9 when the entry already has another number of
// pages.
// 0x0000000140AC3370
char Cache_140AC3280::StorePages(const Key_140AC3690& tKey, const void* pPages, unsigned int nPages)
{
    EmplaceResult_140AC3690 tResult = tFiles.Emplace(tKey);
    Entry_140AC3690* pEntry = tResult.pEntry;
    if (!tResult.bInserted)
    {
        if (pEntry->nPages == nPages)
        {
            memcpy(pEntry->pPages, pPages, nPages);
            return 0;
        }
        return 9;
    }
    const unsigned long long nBits = (nPages + 7) / 8;
    const unsigned long long nSize = nPages;
    const unsigned long long nBytes = nSize + nBits;
    pEntry->nPages = nPages;
    unsigned char* pMemory = nBytes ? (unsigned char*)sub_0000000140AB60C0()->Allocate(nBytes, 16, "") : nullptr;
    pEntry->pPages = pMemory;
    pEntry->pBits = nBytes ? pMemory + nPages : nullptr;
    memcpy(pMemory, pPages, nSize);
    memset(pEntry->pPages + nSize, 0xFF, nBits);
    return 0;
}
