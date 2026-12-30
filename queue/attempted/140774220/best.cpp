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

inline void* Alloc_140774220(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_140774220(void* pMemory)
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
    unsigned int nLength : 30;              // 0x10
    unsigned int bUnknown : 1;
    unsigned int bElsewhere : 1;            // the characters are in a block of their own
    int n14;
    unsigned int nCapacity;                 // 0x18: the size of that block
    int n1C;
    char aText[16];                         // 0x20: the characters, || the address of them

    __forceinline char* Data()
    {
        char* sz = aText;
        if (!bElsewhere)
            return sz;
        return *(char**)sz;
    }
    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if ((nRefs)-- == 1)
        {
            Destroy(0);
            Free_140774220(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct NoInit_140774220 {};
struct Ref_140774220 : SharedRef_00000001405A5060
{
    __forceinline Ref_140774220() { pShared = nullptr; }
    __forceinline Ref_140774220(Shared_00000001405A5060* p) { pShared = p; if (p) p->AddRef(); }
    __forceinline Ref_140774220(const Ref_140774220& t) { pShared = t.pShared; if (pShared) pShared->AddRef(); }
    __forceinline Ref_140774220(NoInit_140774220) {}
    __forceinline Ref_140774220(Ref_140774220&& t) { pShared = t.pShared; t.pShared = nullptr; }
    // Assigns by value: the parameter carries the old text away.
    __forceinline void Take(Ref_140774220 t)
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
            Free_140774220(p);
        }
    }
    __forceinline void Drop() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); pShared = nullptr; }
    __forceinline Ref_140774220& operator=(Ref_140774220&& t)
    {
        Shared_00000001405A5060* const pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780(&t, nullptr);
        return *this;
    }
    __forceinline ~Ref_140774220() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); }
};

bool sub_0000000140773A90(Shared_00000001405A5060* pThis, unsigned int nSize);   // 0x0000000140773A90
Ref_140774220* sub_0000000140773960(Ref_140774220* pOut, const char* pText, unsigned int nLength);   // 0x0000000140773960
void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

__forceinline bool Overlap_140774220(const char* pA, unsigned int nA, const char* pB, unsigned int nB)
{
    return pA > pB ? static_cast<unsigned long long>(pA - pB) < nB : static_cast<unsigned long long>(pB - pA) < nA;
}
__forceinline bool Overlap2_140774220(const char* pA, unsigned int nA, const char* pB, unsigned int nB)
{
    unsigned long long nGap;
    unsigned int nSize;
    if (pA > pB)
    {
        nGap = pA - pB;
        nSize = nB;
    }
    else
    {
        nGap = pB - pA;
        nSize = nA;
    }
    return nGap < nSize;
}
__forceinline bool Overlap3_140774220(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    return pA > pB ? static_cast<unsigned long long>(pA - pB) < nB : static_cast<unsigned long long>(pB - pA) < nA;
}
__forceinline bool Overlap4_140774220(const char* pA, unsigned int nA, const char* pB, unsigned int nB)
{
    bool bOver;
    if (pA > pB)
        bOver = static_cast<unsigned long long>(pA - pB) < nB;
    else
        bOver = static_cast<unsigned long long>(pB - pA) < nA;
    return bOver;
}
__forceinline void Copy_140774220(char* pTo, const char* pFrom, unsigned int nSize, unsigned int nRoom)
{
    if (Overlap_140774220(pTo, nRoom, pFrom, nSize))
        sub_0000000140776D20(pTo, pFrom, nSize);
    else
        memcpy(pTo, pFrom, nSize);
}
// Takes the slashes off the end; true when nothing is left of a text that was only slashes.
__forceinline bool Trim_140774220(const char* pText, unsigned int& nLength)
{
    const unsigned int nOld = nLength;
    while (nLength > 0 && pText[nLength - 1] == '/')
        --nLength;
    return nOld > 0 && nLength == 0 && pText[0] == '/';
}
__forceinline bool TrimR_140774220(const char* pText, unsigned int* pLength)
{
    unsigned int nLength = *pLength;
    const unsigned int nOld = nLength;
    while (nLength > 0 && pText[nLength - 1] == '/')
        --nLength;
    *pLength = nLength;
    return nOld > 0 && nLength == 0 && pText[0] == '/';
}
__forceinline unsigned int TrimN_140774220(const char* pText, unsigned int nLength, bool& bRoot)
{
    const unsigned int nOld = nLength;
    while (nLength > 0 && pText[nLength - 1] == '/')
        --nLength;
    bRoot = nOld > 0 && nLength == 0 && pText[0] == '/';
    return nLength;
}
struct Temp_140774220 : SharedRef_00000001405A5060
{
    __forceinline Temp_140774220() {}
    __forceinline ~Temp_140774220() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); }
};
struct Text_140774220
{
    Ref_140774220 tRef;                     // 0x00

    __forceinline void SetLength(unsigned int nNew)
    {
        Shared_00000001405A5060* const p = tRef.pShared;
        char* const pData = p->Data();
        unsigned int nOld = p->nLength;
        for (int nLeft = nOld - nNew; nLeft > 1; --nLeft)
            pData[--nOld] = 0;
        p->nLength = nNew;
    }
    __forceinline const char* Data() const { return tRef.pShared ? tRef.pShared->Data() : nullptr; }
    __forceinline unsigned int Length() const { return tRef.pShared ? tRef.pShared->nLength : 0; }
    void AppendPath(const char* pText, unsigned int nLength);
};

// Adds a path to the end of the text with one slash between the two.
// 0x0000000140774220
void Text_140774220::AppendPath(const char* pText, unsigned int nLength)
{
    const char* pOwn = Data();
    const char* pMore = pText;
    unsigned int nOwn = Length();
    unsigned int nHave = nOwn;
    bool bRoot = false;
    unsigned int nMore = nLength;
    while (nOwn > 0 && pOwn[nOwn - 1] == '/')
        --nOwn;
    if (nHave > 0 && nOwn == 0 && pOwn[0] == '/')
        bRoot = true;
    if (nMore)
    {
        while (*pMore == '/')
        {
            ++pMore;
            --nMore;
        }
    }
    const bool bSlash = (nOwn && nMore) || bRoot;
    const unsigned int nNew = bSlash + nMore + nOwn;
    Ref_140774220 tNew;
    char* pTo;
    if (tRef.pShared && tRef.pShared->nRefs == 1 && tRef.pShared->bElsewhere && !Overlap3_140774220(pMore, nMore, pOwn, nOwn)
        && sub_0000000140773A90(tRef.pShared, nHave > nNew ? nHave : nNew))
    {
        pTo = tRef.pShared->Data();
        pOwn = pTo;
    }
    else
    {
        {
            Temp_140774220 tMade;
            tNew = static_cast<Ref_140774220&&>(*sub_0000000140773960(reinterpret_cast<Ref_140774220*>(&tMade), nullptr, nNew));
        }
        if (!tNew.pShared)
            return;
        pTo = tNew.pShared->Data();
    }
    if (nOwn)
    {
        if (pOwn != pTo)
            Copy_140774220(pTo, pOwn, nOwn, nNew);
        pTo += nOwn;
    }
    if (bSlash)
        *pTo++ = '/';
    if (nMore)
    {
        Copy_140774220(pTo, pMore, nMore, nNew);
        pTo += nMore;
    }
    if (tNew.pShared)
        sub_00000001405AD780(&tRef, tNew.pShared);
    else if (nNew != nHave)
    {
        *pTo = 0;
        SetLength(nNew);
    }
}
