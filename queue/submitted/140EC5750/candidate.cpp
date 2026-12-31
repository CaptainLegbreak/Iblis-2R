typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

static inline void Free_140EC5750(void* p, int nFlags)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, nFlags);
    else
        sub_0000000140771F10(p, nFlags);
}
static inline void* Realloc_(void* p, unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
    {
        if (p)
            Free_140EC5750(p, 0);
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(p, nSize, nAlign, 0);
    return sub_0000000140771CE0(p, nSize, nAlign, 0);
}

// The blocks of one size that wait to be used again.
struct Bucket_140EC5B90
{
    unsigned int nSize;                         // 0x00
    void* pData;                                // 0x08
    unsigned int nCount;                        // 0x10
    unsigned int nCapacity;                     // 0x14

    __forceinline Bucket_140EC5B90() { nSize = 0; pData = nullptr; nCapacity = 0; nCount = 0; }
    __forceinline ~Bucket_140EC5B90()
    {
        if (pData)
        {
            Free_140EC5750(pData, 0);
            pData = nullptr;
        }
    }
    static __forceinline void* operator new(unsigned long long, void* p) noexcept { return p; }
};
struct Buckets_140EC5750
{
    Bucket_140EC5B90* pData;                    // 0x00
    unsigned int nCount;                        // 0x08
    unsigned int nCapacity;                     // 0x0c

    __forceinline bool SetCapacity(unsigned int n)
    {
        Bucket_140EC5B90* const p = static_cast<Bucket_140EC5B90*>(Realloc_(pData, n * static_cast<unsigned long long>(sizeof(Bucket_140EC5B90)), 8));
        if (!p)
            return false;
        pData = p;
        nCapacity = n;
        return true;
    }
    __forceinline void Truncate(unsigned int n)
    {
        const unsigned int nOld = nCount;
        if (nOld > n)
        {
            Bucket_140EC5B90* const pFirst = pData;
            const long long nEnd = nOld;
            for (int i = static_cast<int>(n - nOld); i < 0; ++i)
                pFirst[i + nEnd].~Bucket_140EC5B90();
        }
        if (nCount > n)
            nCount = n;
    }
    __forceinline bool SetCount(unsigned int n)
    {
        const unsigned int nOld = nCount;
        Truncate(n);
        if (nCapacity != n)
        {
            if (!SetCapacity(n))
                return false;
        }
        nCount = n;
        if (nOld < n)
        {
            Bucket_140EC5B90* const pEnd = pData + n;
            for (long long i = static_cast<int>(nOld - n); i < 0; ++i)
                new (&pEnd[i]) Bucket_140EC5B90;
        }
        return true;
    }
};
extern Buckets_140EC5750* g_0000000141D1F708;   // 0x0000000141D1F708

// Makes the 64 buckets of the pool and gives each the size it is for: from 512 bytes to a megabyte, growing with the square.
// 0x0000000140EC5750
bool sub_0000000140EC5750()
{
    Buckets_140EC5750& t = *g_0000000141D1F708;
    if (!t.SetCount(64))
        return false;
    for (unsigned int i = 0; i < t.nCount; ++i)
    {
        const float f = static_cast<float>(i + 1);
        t.pData[i].nSize = 0x200 + static_cast<int>(f * f * 255.875f + 0.5f);
    }
    return true;
}
