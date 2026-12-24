#include <atomic>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_00000001405A5060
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
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// 0x00000001405AD780
__declspec(noinline) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared)
{
    Shared_00000001405A5060* pOld = pRef->pShared;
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
        if (g_0000000141CF8068)
            g_0000000141CF8068(pOld, 0);
        else
            sub_0000000140771F10(pOld, 0);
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

struct String_1407737E0;

void sub_0000000140773860(String_1407737E0* pString, const char* pText, int nLength);   // 0x0000000140773860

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

// 0x00000001407737E0
__declspec(noinline) String_1407737E0* sub_00000001407737E0(String_1407737E0* pString, const char* pText)
{
    sub_0000000140773860(pString, pText, StringLength(pText));
    return pString;
}

// A shared text.
struct Text_140797CF0
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Text_140797CF0() : p(nullptr) {}
    __forceinline Text_140797CF0(Text_140797CF0&& t) : p(t.p) { t.p = nullptr; }
    __forceinline Text_140797CF0& operator=(Text_140797CF0&& t)
    {
        Shared_00000001405A5060* pOld = p;
        p = t.p;
        t.p = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
        return *this;
    }
    __forceinline ~Text_140797CF0()
    {
        if (p)
            p->Release();
    }
};
struct Raw_140797CF0
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline ~Raw_140797CF0()
    {
        if (p)
            p->Release();
    }
};
__forceinline Text_140797CF0 Make_140797CF0(const char* sz)
{
    Raw_140797CF0 tRaw;
    return Text_140797CF0((Text_140797CF0&&)*sub_00000001407737E0((String_1407737E0*)&tRaw, sz));
}
__forceinline Text_140797CF0 Make2_140797CF0(const char* sz)
{
    if (sz && *sz)
        return Make_140797CF0(sz);
    return Text_140797CF0();
}
struct New_140797CF0 : Text_140797CF0
{
    __forceinline New_140797CF0(const char* sz)
    {
        if (sz && *sz)
        {
            Raw_140797CF0 tRaw;
            Text_140797CF0& t = *(Text_140797CF0*)sub_00000001407737E0((String_1407737E0*)&tRaw, sz);
            p = t.p;
            t.p = nullptr;
            sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
        }
    }
};
// Takes the line ends off the end of a text of n characters.
static inline void Trim_140797CF0(char* sz, unsigned long n)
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
// 0x0000000140797CF0
Text_140797CF0 sub_0000000140797CF0()
{
    char* szMessage;
    const unsigned long nError = GetLastError();
    unsigned long n = FormatMessageA(0x1100, nullptr, nError, 0x400, (char*)&szMessage, 0, nullptr);
    if (szMessage)
    {
        Trim_140797CF0(szMessage, n);
        New_140797CF0 tText(szMessage);
        LocalFree(szMessage);
        return tText;
    }
    return Text_140797CF0();
}
