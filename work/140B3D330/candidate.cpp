extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Key_140B3D650
{
    unsigned long long nLow;                // 0x00
    unsigned long long nHigh;               // 0x08
};
struct Value_140B3D330
{
    unsigned int nSize;                     // 0x10
    unsigned char* pData;                   // 0x18
    unsigned char* pBits;                   // 0x20
};
struct Entry_140B3D330
{
    Key_140B3D650 tKey;                     // 0x00
    Value_140B3D330 tValue;                 // 0x10
};
struct EmplaceResult_140B3D650
{
    Entry_140B3D330* pEntry;                // 0x00
    bool bInserted;                         // 0x08
};
struct Map_140B3D650
{
    EmplaceResult_140B3D650 Emplace(const Key_140B3D650& tKey);   // 0x0000000140B3D650
};

typedef void* (*Alloc_140B2F0D0)(void* pContext, void* pOld, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nLine);
struct Hooks_140B40DC0
{
    const void* pVtbl;                      // 0x00
    Alloc_140B2F0D0 pfnAlloc;               // 0x08
    void* pContext;                         // 0x10

    void* Allocate(unsigned long long nSize, unsigned long long nAlign, const char* szTag) { return pfnAlloc(pContext, nullptr, nSize, nAlign, true, szTag, 0); }
};
Hooks_140B40DC0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Cache_140B3D330
{
    char pad00[8];
    Map_140B3D650 tFiles;                   // 0x08

    unsigned char SetData(const Key_140B3D650& tKey, const unsigned char* pData, unsigned int nSize);
};

// 0x0000000140B3D330
unsigned char Cache_140B3D330::SetData(const Key_140B3D650& tKey, const unsigned char* pData, unsigned int nSize)
{
    EmplaceResult_140B3D650 tResult = tFiles.Emplace(tKey);
    Entry_140B3D330* pEntry = tResult.pEntry;
    if (!tResult.bInserted)
    {
        if (pEntry->tValue.nSize != nSize)
            return 9;
        memcpy(pEntry->tValue.pData, pData, nSize);
        return 0;
    }
    const unsigned long long nBitsBytes = ((unsigned long long)nSize + 7) / 8;
    const unsigned long long nBytes = nSize + nBitsBytes;
    pEntry->tValue.nSize = nSize;
    unsigned char* pMemory = nBytes ? (unsigned char*)sub_0000000140B2F0D0()->Allocate(nBytes, 16, g_00000001415F6C40) : nullptr;
    pEntry->tValue.pData = pMemory;
    pEntry->tValue.pBits = nBytes ? pMemory + nSize : nullptr;
    memcpy(pMemory, pData, nSize);
    memset(pEntry->tValue.pBits, 0xff, nBitsBytes);
    return 0;
}
