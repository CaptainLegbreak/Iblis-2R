typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, with the size, the alignment and the flags, since it stands in for the hook

struct Element_0000000140E6B750
{
    char pad0x00[0x10];
};

struct Span_0000000140E6B750
{
    Element_0000000140E6B750* pData;        // 0x00
    unsigned int nCount;                    // 0x08

    Span_0000000140E6B750(Element_0000000140E6B750* pFirst, unsigned int nSize) : pData(pFirst), nCount(nSize) { }
    unsigned int Size() const { return nCount; }
};

struct System_0000000140E6B750;
void sub_0000000140EAE000(System_0000000140E6B750* pThis, unsigned int nFirst, unsigned int nCount, const Span_0000000140E6B750& span);   // 0x0000000140EAE000
void sub_0000000140E6BAB0(Element_0000000140E6B750* pFirst, Element_0000000140E6B750* pLast, Element_0000000140E6B750* pPrevious);   // 0x0000000140E6BAB0
struct Owner_140E6AB50;
void sub_0000000140EAE2C0(Owner_140E6AB50* pOwner, const Span_0000000140E6B750& span);   // 0x0000000140EAE2C0
// iblis: differs the value goes in by address, the same span this caller fills for 0x140EAE000
struct Owner_140E681C0;
void sub_0000000140E681C0(Owner_140E681C0* pOwner);   // 0x0000000140E681C0

inline void* Alloc_140E66760(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlign, 0) : sub_0000000140771E50(nSize, nAlign, 0);
}

struct Part_140E66760
{
    char pad00[8];                          // 0x00
    unsigned int nCount;                    // 0x08
};

struct Cache_140E66760
{
    char pad00[0x30];
    Part_140E66760 tPart;                   // 0x30
    char pad40[0xB8 - 0x3C];
    Element_0000000140E6B750* pElements;    // 0xB8
    bool bOwned;                            // 0xC0

    // Allocates nItems elements of its own.
    __forceinline bool Allocate(unsigned int nItems, Element_0000000140E6B750* p)
    {
        bOwned = true;
        const unsigned long long nBytes = nItems * sizeof(Element_0000000140E6B750);
        if (nBytes)
            p = (Element_0000000140E6B750*)Alloc_140E66760(nBytes, 16);
        pElements = p;
        return p != nullptr;
    }
    // Takes the caller's buffer, or allocates one when there is none.
    bool SetBuffer(unsigned int nItems, Element_0000000140E6B750* p)
    {
        if (!p)
            return Allocate(nItems, p);
        pElements = p;
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: an empty loop, no code; settles which registers the count and the part get
        return true;
    }
    void Build(const void* pSource, const void* pRange, Element_0000000140E6B750* pBuffer);
};
struct Source_140E66760;
bool sub_0000000140E66870(Cache_140E66760* pThis, const void* pSource, const void* pRange);   // 0x0000000140E66870

// Sets the cache up and fills its two halves: the elements and their derived values (in the caller's buffer, or in
// one it allocates and owns).
// 0x0000000140E66760
void Cache_140E66760::Build(const void* pSource, const void* pRange, Element_0000000140E6B750* pBuffer)
{
    if (!sub_0000000140E66870(this, pSource, pRange))
        return;
    Part_140E66760* const pPart = &tPart;
    const unsigned int nCount = pPart->nCount;
    if (nCount == 0)
        return;
    const unsigned int nAligned = (nCount + 1) & ~1u;
    if (!SetBuffer(nAligned * 2, pBuffer))
        return;
    pBuffer = pElements;
    Element_0000000140E6B750* const pSecond = pBuffer + nAligned;
    sub_0000000140EAE000((System_0000000140E6B750*)pPart, 0, nCount, Span_0000000140E6B750(pBuffer, nCount));
    sub_0000000140E6BAB0(pBuffer, (Element_0000000140E6B750*)((char*)pBuffer + nCount * 16), pSecond);
    sub_0000000140EAE2C0((Owner_140E6AB50*)pPart, Span_0000000140E6B750(pSecond, nCount));
    sub_0000000140E681C0((Owner_140E681C0*)pPart);
}
