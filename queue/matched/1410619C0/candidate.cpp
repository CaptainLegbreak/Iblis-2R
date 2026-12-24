typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
inline void Free_1410619C0(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

typedef void* (*Alloc_1410619C0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Alloc_1410619C0 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook
inline void* Alloc_16_1410619C0(unsigned long long nSize)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 16, 0);
    return sub_0000000140771E50(nSize, 16, 0);
}
extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nSize);   // 0x00000001414E2EA0
#pragma function(memcpy)
int fastlz1_decompress(const void* input, int length, void* output, int maxout);   // 0x0000000141062EA0
int fastlz2_decompress(const void* input, int length, void* output, int maxout);   // 0x0000000141063040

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
struct Header_1410619C0
{
    unsigned int nSize;                     // 0x00: the size once unpacked
    unsigned char nKind;                    // 0x04: 0 as it is, 1 FastLZ
};

// Unpacks a block, into pBuffer (of *pnSize bytes) if there is one and otherwise into new memory. Gives the size in *pnSize.
// 0x00000001410619C0
void* sub_00000001410619C0(const Header_1410619C0* pHeader, const void* pSource, unsigned int nSourceSize, unsigned int* pnSize, void* pBuffer)
{
    const unsigned int nSize = pHeader->nSize;
    const int nKind = pHeader->nKind;
    if (!nSize)
        return nullptr;
    bool bOwn = false;
    if (!pBuffer)
    {
        pBuffer = Alloc_16_1410619C0(nSize);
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
                Free_1410619C0(pBuffer);
            pBuffer = nullptr;
            *pnSize = 0;
        }
        break;
    default:
        if (bOwn)
            Free_1410619C0(pBuffer);
        pBuffer = nullptr;
        *pnSize = 0;
        break;
    }
    return pBuffer;
}
