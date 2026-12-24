#include <atomic>
extern "C" int memcmp(const void*, const void*, unsigned long long);
struct Place_140818040 {};
inline void* operator new(unsigned long long, void* pWhere, Place_140818040) noexcept { return pWhere; }
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern unsigned int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the number of no place, compared with places

// The characters of a shared text, after their count and length. The original changes the count with lock inc [p+8] and
// lock xadd [p+8], so it is a std::atomic<int>.
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct Text_1407E6080
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline unsigned int Length() const { return pShared ? pShared->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (pShared)
        {
            x = pShared->aText;
            if (pShared->nLength < 0)
                x = *(const char* const*)x;
        }
        return x;
    }
    __forceinline bool Empty2() const
    {
        const char* p = Data();
        return !p || !*p;
    }
    __forceinline bool Empty() const
    {
        const char* p = Data();
        int n = 0;
        if (p && *p)
            n = 1;
        return n == 0;
    }
};
// Characters that need not end in a zero.
// Characters that need not end in a zero.
struct TextView_1407E6080
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline bool Empty() const { return nLength == 0; }
};

// Tells whether a text holds the characters of a view. A missing text equals an empty view.
// 0x00000001407E6080
static __declspec(noinline) bool sub_00000001407E6080(const Text_1407E6080& tText, const TextView_1407E6080& tView)
{
    if (tView.Empty() || tText.Empty())
        return tText.Empty2() == tView.Empty();
    return tText.Length() == tView.nLength && memcmp(tText.Data(), tView.pText, tView.nLength) == 0;
}

struct Text_140818040
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Text_140818040(const Text_140818040& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Text_140818040(Text_140818040&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    static __forceinline void Drop(Shared_0000000140614050** pp) { if (*pp) (*pp)->Release(); }
    __forceinline ~Text_140818040()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline unsigned int Length() const { return pShared ? pShared->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (pShared)
        {
            const char* q = pShared->aText;
            if (pShared->nLength < 0)
                q = *(const char* const*)q;
            x = q;
        }
        return x;
    }
};
// The characters of a text, and the text that owns them.
struct View_140818040
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_140818040() {}
    __forceinline View_140818040(const Text_140818040& t)
    {
        const unsigned int n = t.Length();
        const char* p = t.Data();
        pText = n ? p : nullptr;
        nLength = n;
    }
};
struct Named_140818040
{
    View_140818040 tView;                   // 0x00
    Text_140818040 tOwner;                  // 0x10

    __forceinline Named_140818040(const Text_140818040& t) : tView(t), tOwner(t) {}

    __forceinline Named_140818040(Named_140818040&& t) : tView(t.tView), tOwner((Text_140818040&&)t.tOwner) {}
};
struct TripleArray_1407EFEA0;
bool sub_00000001407EFEA0(TripleArray_1407EFEA0* pArray, unsigned int nCount);   // 0x00000001407EFEA0

struct Index_140818040
{
    unsigned int n;                         // 0x00

    __forceinline Index_140818040(unsigned int nNew) : n(nNew) {}
};
struct Names_140818040
{
    Named_140818040* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Index_140818040 IndexOf(const Text_140818040& t) const
    {
        const unsigned int nItems = nSize;
        for (unsigned int i = 0; i < nItems; ++i)
        {
            if (sub_00000001407E6080(*(const Text_1407E6080*)&t, *(const TextView_1407E6080*)&pData[i]))
                return i;
        }
        return g_0000000141D38140;
    }
    __forceinline bool Grow(unsigned int n)
    {
        unsigned int nGrow;
        if (!n)
            nGrow = n + 8;
        else
        {
            nGrow = n + 8 + (n >> 1);
            if (nGrow - n > nGrow)
                return false;
        }
        return sub_00000001407EFEA0((TripleArray_1407EFEA0*)this, nGrow);
    }
    static __forceinline void Construct(Named_140818040* p, Named_140818040&& t) { new (p, Place_140818040()) Named_140818040((Named_140818040&&)t); }
    __forceinline bool Reserve(unsigned int n)
    {
        if (n <= nCapacity)
            return true;
        return Grow(n);
    }
    __forceinline Index_140818040 Add(Named_140818040&& t)
    {
        const unsigned int nOld = nSize;
        if (nOld >= nCapacity)
        {
            if (!Grow(nOld + 1))
                return g_0000000141D38140;
        }
        nSize = nOld + 1;
        new (&pData[nOld], Place_140818040()) Named_140818040((Named_140818040&&)t);
        return nOld;
    }
};
struct Owner_140818040
{
    void* p00;                              // 0x00
    Names_140818040 tNames;                 // 0x08

    Index_140818040 sub_0000000140818040(const Text_140818040& tText);
};

// Gives the index of a name, adding it when it isn't there yet. The number of no place when there is no room.
// 0x0000000140818040
Index_140818040 Owner_140818040::sub_0000000140818040(const Text_140818040& tText)
{
    Index_140818040 tFound = tNames.IndexOf(tText);
    if (tFound.n == g_0000000141D38140)
        tFound = tNames.Add(Named_140818040(tText));
    return tFound;
}
