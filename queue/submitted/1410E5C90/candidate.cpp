typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
inline void Free_1410E5C90(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

typedef void* (*Alloc_1410E5C90)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Alloc_1410E5C90 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook
inline void* Alloc_16_1410E5C90(unsigned long long nSize)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 16, 0);
    return sub_00000001407E2F70(nSize, 16, 0);
}
extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nSize);   // 0x00000001415714E0
#pragma function(memcpy)
int fastlz1_decompress(const void* input, int length, void* output, int maxout);   // 0x00000001410E7170
int fastlz2_decompress(const void* input, int length, void* output, int maxout);   // 0x00000001410E7310

// fastlz_decompress of FastLZ (MIT licence, Ariya Hidayat), inlined: the level is in the first byte's top three bits.
inline int fastlz_decompress(const void* input, int length, void* output, int maxout)
{
    int level = ((*(const unsigned char*)input) >> 5) + 1;
    if (level == 1)
        return fastlz1_decompress(input, length, output, maxout);
    if (level == 2)
        return fastlz2_decompress(input, length, output, maxout);
    return 0;
}
struct Header_1410E5C90
{
    unsigned int nSize;                     // 0x00: the size once unpacked
    unsigned char nKind;                    // 0x04: 0 as it is, 1 FastLZ
};

// Unpacks a block, into pBuffer (of *pnSize bytes) if there is one and otherwise into new memory. Gives the size in *pnSize.
// 0x00000001410E5C90
void* sub_00000001410E5C90(const Header_1410E5C90* pHeader, const void* pSource, unsigned int nSourceSize, unsigned int* pnSize, void* pBuffer)
{
    const unsigned int nSize = pHeader->nSize;
    const int nKind = pHeader->nKind;
    if (!nSize)
        return nullptr;
    bool bOwn = false;
    if (!pBuffer)
    {
        pBuffer = Alloc_16_1410E5C90(nSize);
        if (!pBuffer)
            return nullptr;
        bOwn = true;
    }
    else if (nSize > *pnSize)
        return nullptr;
    *pnSize = nSize;
    switch (nKind)
    {
    case 0:
        if (nSize == nSourceSize)
            memcpy(pBuffer, pSource, nSize);
        else
        {
            pBuffer = nullptr;
            *pnSize = 0;
        }
        break;
    case 1:
        if (fastlz_decompress(pSource, nSourceSize, pBuffer, nSize) != *pnSize)
        {
            if (bOwn)
                Free_1410E5C90(pBuffer);
            pBuffer = nullptr;
            *pnSize = 0;
        }
        break;
    default:
        if (bOwn)
            Free_1410E5C90(pBuffer);
        pBuffer = nullptr;
        *pnSize = 0;
        break;
    }
    return pBuffer;
}
