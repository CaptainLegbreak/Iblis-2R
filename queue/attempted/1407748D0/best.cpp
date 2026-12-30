// iblis: std:c++17
#include <intrin.h>
#include <new>
#include <atomic>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }

inline void* Alloc_1407748D0(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_1407748D0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
// The characters of a shared text, after their count and length.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[16];                         // 0x20: the characters, || the address of them

    __forceinline char* Data()
    {
        char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(char**)sz;
    }
    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if ((nRefs)-- == 1)
        {
            Destroy(0);
            Free_1407748D0(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct NoInit_1407748D0 {};
struct Ref_1407748D0 : SharedRef_00000001405A5060
{
    __forceinline Ref_1407748D0() { pShared = nullptr; }
    __forceinline Ref_1407748D0(Shared_00000001405A5060* p) { pShared = p; if (p) p->AddRef(); }
    __forceinline Ref_1407748D0(const Ref_1407748D0& t) { pShared = t.pShared; if (pShared) pShared->AddRef(); }
    __forceinline Ref_1407748D0(NoInit_1407748D0) {}
    __forceinline Ref_1407748D0(Ref_1407748D0&& t) { pShared = t.pShared; t.pShared = nullptr; }
    // Assigns by value: the parameter carries the old text away.
    __forceinline void Take(Ref_1407748D0 t)
    {
        Shared_00000001405A5060* const pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780(&t, nullptr);
        t.Leave();
        t.pShared = nullptr;
    }
    __forceinline void Leave()
    {
        if (pShared && (pShared->nRefs)-- == 1)
        {
            Shared_00000001405A5060* const p = pShared;
            p->Destroy(0);
            Free_1407748D0(p);
        }
    }
    __forceinline void Drop() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); pShared = nullptr; }
    __forceinline Ref_1407748D0& operator=(Ref_1407748D0&& t)
    {
        Shared_00000001405A5060* const pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780(&t, nullptr);
        return *this;
    }
    __forceinline ~Ref_1407748D0() { Leave(); }
};

extern "C" int strncmp(const char* pA, const char* pB, unsigned long long nSize);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
Ref_1407748D0* sub_00000001407737E0(Ref_1407748D0* pString, const char* pText);   // 0x00000001407737E0

static __forceinline unsigned long Scan_1407748D0(unsigned int nMask)
{
    unsigned long n;
    if (!_BitScanForward(&n, nMask))
        return 32;
    return n;
}
static inline int StringLength_1407748D0(const char* pText)
{
    const __m128i* pBlock = (const __m128i*)((unsigned long long)pText & ~15ull);
    unsigned int nShift = (unsigned int)(unsigned long long)pText & 15;
    __m128i vZero = _mm_setzero_si128();
    unsigned int nMask = ((unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock)) >> nShift) << nShift;
    unsigned long nIndex, nLast;
    if (!_BitScanForward(&nIndex, nMask))
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        nIndex = !_BitScanForward(&nLast, nMask) ? 32 : nLast;
    }
    return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;
}
struct View_1407748D0
{
    const char* pText;              // 0x00
    unsigned int nLength;           // 0x08
};
struct Text_1407748D0
{
    Ref_1407748D0 tRef;                     // 0x00

    __forceinline const char* Data() const { return tRef.pShared ? tRef.pShared->Data() : nullptr; }
    Ref_1407748D0 Replace(const View_1407748D0& tFind, const View_1407748D0& tWith) const;
};
struct Temp_1407748D0 : SharedRef_00000001405A5060
{
    __forceinline Temp_1407748D0() {}
    __forceinline ~Temp_1407748D0() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); }
};
__forceinline Ref_1407748D0 FromText_1407748D0(const char* pText)
{
    Ref_1407748D0 t;
    if (pText && *pText)
    {
        Temp_1407748D0 tNew;
        t = static_cast<Ref_1407748D0&&>(*sub_00000001407737E0(reinterpret_cast<Ref_1407748D0*>(&tNew), pText));
    }
    return t;
}

// The text with every place where the first text stands replaced by the second one.
// 0x00000001407748D0
Ref_1407748D0 Text_1407748D0::Replace(const View_1407748D0& tFind, const View_1407748D0& tWith) const
{
    const char* pText = Data();
    if (pText && tFind.nLength)
    {
        const unsigned int nFind = tFind.nLength;
        int nLength = StringLength_1407748D0(pText);
        const unsigned int nWith = tWith.nLength;
        if (nLength)
        {
            const unsigned int nRoom = nLength + 1;
            Ref_1407748D0 tResult;
            char* pNew = static_cast<char*>(Alloc_1407748D0(nRoom, 8));
            if (pNew)
            {
                if (nWith > nFind)
                {
                    memcpy(pNew, pText, nRoom);
                    int nLast = nLength - nFind + 1;
                    const int nMore = nWith - nFind;
                    for (int i = 0; i < nLast; ++i)
                    {
                        if (pNew[i] == *tFind.pText && strncmp(pNew + i, tFind.pText, nFind) == 0)
                        {
                            char* const pLonger = static_cast<char*>(Alloc_1407748D0(static_cast<unsigned int>(nLength + nMore + 1), 8));
                            if (!pLonger)
                                break;
                            nLength += nMore;
                            memcpy(pLonger, pNew, i);
                            memcpy(pLonger + i, tWith.pText, nWith);
                            memcpy(pLonger + i + nWith, pNew + i + nFind, nLength - nWith - i + 1);
                            if (pNew)
                                Free_1407748D0(pNew);
                            pNew = pLonger;
                            i += nWith - 1;
                            nLast += nMore;
                        }
                    }
                }
                else if (nWith < nFind)
                {
                    const char* pEnd = pText + static_cast<unsigned int>(nLength) - (nFind - 1);
                    unsigned int o_nOut = 0;
                    unsigned int& nOut = o_nOut;
                    while (pText < pEnd)
                    {
                        if (strncmp(pText, tFind.pText, nFind) == 0)
                        {
                            if (nWith)
                                memcpy(pNew + nOut, tWith.pText, nWith);
                            nOut += nWith;
                            pText += nFind;
                        }
                        else
                            pNew[nOut++] = *pText++;
                    }
                    pEnd += nFind;
                    while (pText < pEnd)
                        pNew[nOut++] = *pText++;
                }
                else
                {
                    memcpy(pNew, pText, nRoom);
                    int o_i = 0;
                    int& i = o_i;
                    const int nLast = nLength - nFind + 1;
                    while (i < nLast)
                    {
                        struct W_pAt_19 { char* v; }; W_pAt_19 w_pAt; w_pAt.v = pNew + i; char*& pAt = w_pAt.v;
                        if (strncmp(pAt, tFind.pText, nFind) == 0)
                        {
                            memcpy(pAt, tWith.pText, nWith);
                            i += nWith;
                        }
                        else
                            ++i;
                    }
                }
                tResult = FromText_1407748D0(pNew);
                if (pNew)
                    Free_1407748D0(pNew);
            }
            return tResult;
        }
    }
    return tRef;
}
