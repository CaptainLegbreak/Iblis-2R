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

inline void* Alloc_140773F70(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_140773F70(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// The characters of a shared text, after their count and length.
static __forceinline bool Is_140773F70(bool v) { return v; }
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
    union { char aText[16]; char* pText; }; // 0x20: the characters, || the address of them

    __forceinline char* Pick(char* p) { if (bElsewhere) p = pText; return p; }
    __forceinline char* Text()
    {
        char* p = aText;
        if (bElsewhere)
            p = pText;
        return p;
    }
    __forceinline bool Neg_() const { return nLength_() < 0; }
    __forceinline int nLength_() const { return *reinterpret_cast<const int*>(&n0C + 1); }
    __forceinline char* Data()
    {
        char* sz = aText;
        if (!bElsewhere)
            return sz;
        return *(char**)sz;
    }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
        {
            Destroy(0);
            Free_140773F70(this);
        }
    }
};
bool sub_0000000140773A90(Shared_00000001405A5060* pThis, unsigned int nSize);   // 0x0000000140773A90
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct Ref_140773F70 : SharedRef_00000001405A5060
{
    __forceinline Ref_140773F70() {}
    __forceinline bool HasRoom(bool bChange, unsigned int nSize) { return bChange && sub_0000000140773A90(pShared, nSize); }
    __forceinline ~Ref_140773F70()
    {
        if (pShared && pShared->nRefs-- == 1)
        {
            Shared_00000001405A5060* const p = pShared;
            p->Destroy(0);
            Free_140773F70(p);
        }
    }
};
__declspec(noalias) Ref_140773F70* sub_0000000140773960(Ref_140773F70* pOut, const char* pText, unsigned int nLength);   // 0x0000000140773960
void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20
// non-original: stands in for inlined code with byte storage that the compiler drops again.
__forceinline void DroppedBuffer_140773F70(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

static __forceinline unsigned int Sum_140773F70(unsigned int a, unsigned int b) { return a + b; }
struct Text_140773F70
{
    Ref_140773F70 tRef;                             // 0x00

    __forceinline char* Data() const { return tRef.pShared ? tRef.pShared->Data() : nullptr; }
    __forceinline bool IsEmpty() const
    {
        const char* const pData = Data();
        return !pData || !*pData;
    }
    // Nobody else holds the text, and its characters are in a block of their own.
    __forceinline bool CanChange() const { return tRef.pShared && tRef.pShared->nRefs == 1 && tRef.pShared->bElsewhere; }
    __forceinline void SetLength(unsigned int nNew)
    {
        Shared_00000001405A5060* const p = tRef.pShared;
        char* const pData = p->Data();
        unsigned int nOld = p->nLength;
        for (int nLeft = nOld - nNew; nLeft > 1; --nLeft)
            pData[--nOld] = 0;
        p->nLength = nNew;
    }
    inline void Assign(const char* pText, unsigned int nLength)
    {
        Ref_140773F70 tNew;
        sub_0000000140773960(&tNew, pText, nLength);
        sub_00000001405AD780(&tRef, tNew.pShared);
    }
    void Append(const char* pText, unsigned int nLength);
};

// Adds characters to the end of the text: in place when nobody else holds it and there is room, otherwise in a new one.
// 0x0000000140773F70
void Text_140773F70::Append(const char* pText, unsigned int p_nLength)
{
    unsigned int& nLength = p_nLength;   // non-original: read through a reference, for the register and home-slot order
    const bool bInPlace = CanChange();
    if (Is_140773F70(IsEmpty()) && !bInPlace)
    {
        Assign(pText, nLength);
        return;
    }
    const unsigned int nOld = tRef.pShared->nLength;
    const char* const pOld = tRef.pShared->Data();
    const bool bOverlap = pText > pOld ? static_cast<unsigned long long>(pText - pOld) < nOld : static_cast<unsigned long long>(pOld - pText) < nLength;
    int nNew;
    if (Is_140773F70(bInPlace && sub_0000000140773A90(tRef.pShared, nNew = nOld + nLength)))
    {
        char* const pTo = tRef.pShared->Data();
        if (Is_140773F70(bOverlap))
            sub_0000000140776D20(pTo + nOld, pTo - pOld + pText, nLength);
        else
            memcpy(pTo + nOld, pText, nLength);
        pTo[static_cast<unsigned int>(nNew)] = 0;
        SetLength(nNew);
        return;
    }
    const char* const pFrom = tRef.pShared->Data();
    Ref_140773F70 tNew;
    sub_0000000140773960(&tNew, nullptr, nOld + nLength);
    if (Is_140773F70(!!(tNew.pShared)))
    {
        char* const pTo = !tNew.pShared->bElsewhere ? tNew.pShared->aText : tNew.pShared->pText;
        if (Is_140773F70(!!(nOld)))
            memcpy(pTo, pFrom, nOld);
        memcpy(pTo + nOld, pText, nLength);
    }
    sub_00000001405AD780(&tRef, tNew.pShared);
}
