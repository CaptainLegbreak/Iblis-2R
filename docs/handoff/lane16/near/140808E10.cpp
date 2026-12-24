#include <atomic>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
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
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// 0x000000014061D0E0
__declspec(noinline) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared)
{
    Shared_0000000140614050* pOld = pRef->pShared;
    if (pShared == pOld)
    {
        return;
    }
    if (pShared)
    {
        pShared->AddRef();
        pOld = pRef->pShared;
    }
    pRef->pShared = pShared;
    if (pOld && (*(std::atomic<int>*)&pOld->nRefs)-- == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOld, 0);
        else
            sub_00000001407E3030(pOld, 0);
    }
}
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long dwFlags, const void* pSource, unsigned long dwMessageId, unsigned long dwLanguageId, char* pBuffer, unsigned long nSize, char** pArguments);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    int m128i_i32[4];
    long long m128i_i64[2];
} __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i vLeft, __m128i vRight);
extern "C" int _mm_movemask_epi8(__m128i vValue);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

struct String_1407E4900;

void sub_00000001407E4980(String_1407E4900* pString, const char* pText, int nLength);   // 0x00000001407E4980

static inline int StringLength(const char* pText)
{
    if (!pText)
        return 0;
    const __m128i* pBlock = (const __m128i*)((unsigned long long)pText & ~15ull);
    unsigned int nShift = (unsigned int)(unsigned long long)pText & 15;
    __m128i vZero = _mm_setzero_si128();
    unsigned int nMask = ((unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock)) >> nShift) << nShift;
    unsigned long nIndex;
    if (!_BitScanForward(&nIndex, nMask))
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        unsigned long nLast;
        if (!_BitScanForward(&nLast, nMask))
            nLast = 32;
        nIndex = nLast;
    }
    return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;
}

// 0x00000001407E4900
__declspec(noinline) String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText)
{
    sub_00000001407E4980(pString, pText, StringLength(pText));
    return pString;
}

// A shared text.
struct Text_140808E10
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Text_140808E10() : p(nullptr) {}
    __forceinline Text_140808E10(Text_140808E10&& t) : p(t.p) { t.p = nullptr; }
    __forceinline Text_140808E10& operator=(Text_140808E10&& t)
    {
        Shared_0000000140614050* pOld = p;
        p = t.p;
        t.p = pOld;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
        return *this;
    }
    __forceinline ~Text_140808E10()
    {
        if (p)
            p->Release();
    }
};
struct Raw_140808E10
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline ~Raw_140808E10()
    {
        if (p)
            p->Release();
    }
};
__forceinline Text_140808E10 Make_140808E10(const char* sz)
{
    Raw_140808E10 tRaw;
    return Text_140808E10((Text_140808E10&&)*sub_00000001407E4900((String_1407E4900*)&tRaw, sz));
}
__forceinline Text_140808E10 Make2_140808E10(const char* sz)
{
    if (sz && *sz)
        return Make_140808E10(sz);
    return Text_140808E10();
}
struct New_140808E10 : Text_140808E10
{
    __forceinline New_140808E10(const char* sz)
    {
        if (sz && *sz)
        {
            Raw_140808E10 tRaw;
            Text_140808E10& t = *(Text_140808E10*)sub_00000001407E4900((String_1407E4900*)&tRaw, sz);
            p = t.p;
            t.p = nullptr;
            sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
        }
    }
};
// Takes the line ends off the end of a text of n characters.
static inline void Trim_140808E10(char* sz, unsigned long n)
{
    while (n != 0)
    {
        --n;
        if (sz[n] != '\n' && sz[n] != '\r')
            break;
        sz[n] = 0;
    }
}

// The system's words for the last error, without the line ends after them.
// 0x0000000140808E10
Text_140808E10 sub_0000000140808E10()
{
    char* szMessage;
    const unsigned long nError = GetLastError();
    unsigned long n = FormatMessageA(0x1100, nullptr, nError, 0x400, (char*)&szMessage, 0, nullptr);
    if (szMessage)
    {
        Trim_140808E10(szMessage, n);
        New_140808E10 tText(szMessage);
        LocalFree(szMessage);
        return tText;
    }
    return Text_140808E10();
}
