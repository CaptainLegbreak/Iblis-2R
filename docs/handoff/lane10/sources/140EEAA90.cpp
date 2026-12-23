typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct Element_0000000140EEFA80
{
    char pad0x00[0x10];
};

struct Span_0000000140EEFA80
{
    Element_0000000140EEFA80* pData;        // 0x00
    unsigned int nCount;                    // 0x08

    Span_0000000140EEFA80(Element_0000000140EEFA80* pFirst, unsigned int nSize) : pData(pFirst), nCount(nSize) {}
};

struct System_0000000140EEFA80;
void sub_0000000140F32330(System_0000000140EEFA80* pThis, unsigned int nFirst, unsigned int nCount, const Span_0000000140EEFA80& span);   // 0x0000000140F32330
void sub_0000000140EEFDE0(Element_0000000140EEFA80* pFirst, Element_0000000140EEFA80* pLast, Element_0000000140EEFA80* pPrevious);   // 0x0000000140EEFDE0
struct Owner_140EEEE80;
void sub_0000000140F325F0(Owner_140EEEE80* pOwner, const Span_0000000140EEFA80& span);   // 0x0000000140F325F0
// iblis: differs the value goes in by address, the same span this caller fills for 0x140F32330
struct Owner_140EEC4F0;
void sub_0000000140EEC4F0(Owner_140EEC4F0* pOwner);   // 0x0000000140EEC4F0

inline void* Alloc_140EEAA90(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Part_140EEAA90
{
    char pad00[8];                          // 0x00
    unsigned int nCount;                    // 0x08
};

struct Cache_140EEAA90
{
    char pad00[0x30];
    Part_140EEAA90 tPart;                   // 0x30
    char pad40[0xB8 - 0x3C];
    Element_0000000140EEFA80* pElements;    // 0xB8
    bool bOwned;                            // 0xC0

    void Build(const void* pSource, const void* pRange, Element_0000000140EEFA80* pBuffer);
};
struct Source_140EEAA90;
bool sub_0000000140EEABA0(Cache_140EEAA90* pThis, const void* pSource, const void* pRange);   // 0x0000000140EEABA0

// Sets the cache up and fills its two halves: the elements and their derived values (in the caller's buffer, or in
// one it allocates and owns).
// 0x0000000140EEAA90
void Cache_140EEAA90::Build(const void* pSource, const void* pRange, Element_0000000140EEFA80* pBuffer)
{
    if (!sub_0000000140EEABA0(this, pSource, pRange))
        return;
    Part_140EEAA90* pPart = &tPart;
    const unsigned int nCount = pPart->nCount;
    if (nCount == 0)
        return;
    const unsigned int nAligned = (nCount + 1) & ~1u;
    if (!pBuffer)
    {
        bOwned = true;
        const unsigned long long nBytes = nAligned * 2 * sizeof(Element_0000000140EEFA80);
        if (nBytes != 0)
            pBuffer = (Element_0000000140EEFA80*)(g_0000000141DE7268 ? g_0000000141DE7268(nBytes, 0x10, 0) : sub_00000001407E2F70(nBytes, 0x10, 0));
        pElements = pBuffer;
        if (!pBuffer)
            return;
    }
    else
    {
        pElements = pBuffer;
    }
    Element_0000000140EEFA80* pSecond = pBuffer + nAligned;
    sub_0000000140F32330((System_0000000140EEFA80*)pPart, 0, nCount, Span_0000000140EEFA80(pBuffer, nCount));
    sub_0000000140EEFDE0(pBuffer, (Element_0000000140EEFA80*)((char*)pBuffer + (unsigned int)(nCount * sizeof(Element_0000000140EEFA80))), pSecond);
    sub_0000000140F325F0((Owner_140EEEE80*)pPart, Span_0000000140EEFA80(pSecond, nCount));
    sub_0000000140EEC4F0((Owner_140EEC4F0*)pPart);
}
