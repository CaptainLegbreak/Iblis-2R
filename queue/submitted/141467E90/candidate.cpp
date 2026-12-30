// iblis: std:c++17
#include <atomic>
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
     ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};

struct String_14007A040 : String_1400357E0
{
    __forceinline String_14007A040() {}
    __forceinline String_14007A040(const char* pText, unsigned long long nLength) : String_1400357E0(pText, nLength) {}
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    __forceinline void clear() { *pData = 0; nSize = 0; }
    __forceinline bool empty() const { return nSize == 0; }
};
__forceinline void Move(String_14007A040& t, const String_14007A040& tFrom) { t.MoveFrom(const_cast<String_14007A040&>(tFrom)); }
int sub_000000014144F570();   // 0x000000014144F570
__forceinline bool Logs()
{
    return sub_000000014144F570() != 0;
}
// 0x14005F000's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14005F000 { namespace {
// Finds pNeedle (nNeedleSize bytes) in pText (nTextSize bytes) at or after nStart; returns its offset or -1.
// 0x000000014005F000
__declspec(noinline) unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize)
{
    if (nStart > nTextSize)
        return (unsigned long long)-1;
    if (nNeedleSize == 0)
        return nStart;
    for (; nStart + nNeedleSize <= nTextSize; ++nStart)
    {
        const char* pCandidate = pText + nStart;
        for (unsigned long long i = 0; ; ++i)
        {
            if (i >= nNeedleSize)
                return nStart;
            if (pCandidate[i] != pNeedle[i])
                break;
        }
    }
    return (unsigned long long)-1;
}
} }
using namespace callee_14005F000;
__forceinline unsigned long long Find(const char* p, unsigned long long nSize, char c, unsigned long long nFrom)
{
    if (nFrom <= nSize)
        for (unsigned long long i = nFrom; i < nSize; ++i)
            if (p[i] == c)
                return i;
    return ~0ull;
}
__forceinline unsigned long long FindIn(const String_1400357E0& t, char c, unsigned long long nFrom) { return Find(t.pData, t.nSize, c, nFrom); }
__forceinline unsigned long long Min(unsigned long long a, unsigned long long b) { if (a < b) return a; return b; }
__forceinline bool StartsWith(const char* p, unsigned long long nSize, const char* pStart, unsigned long long nStart) { return sub_000000014005F000(p, nSize, pStart, 0, nStart) == 0; }
struct View { const char* p; unsigned long long n; };
__forceinline bool StartsWith(const String_1400357E0& t, const View& v) { return StartsWith(t.pData, t.nSize, v.p, v.n); }
__forceinline String_14007A040 Part(const String_1400357E0& t, unsigned long long nFrom, unsigned long long nCount)
{
    const unsigned long long nLeft = t.nSize - nFrom;
    return String_14007A040(t.pData + nFrom, Min(nCount, nLeft));
}
struct Registry_14147F720
{
    String_14007A040 sub_000000014147FC10(const String_1400357E0& tName, const String_1400357E0& tDefault);   // 0x000000014147FC10
    __forceinline String_14007A040 ProductName();
    void* hKey;                                 // 0x00
};
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pSection);   // 0x000000014154E9F8
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pSection);   // 0x000000014154EA00
struct ScopedLock
{
    _RTL_SRWLOCK* pLock;

    bool bOwned;
    __forceinline explicit ScopedLock(_RTL_SRWLOCK& t) : pLock(&t), bOwned(false) { AcquireSRWLockExclusive(pLock); bOwned = true; }
    __forceinline ~ScopedLock() { if (bOwned) ReleaseSRWLockExclusive(pLock); }
};
extern const char g_debug[];   // 0x0000000141568C30
__forceinline String_14007A040 Registry_14147F720::ProductName() { return sub_000000014147FC10(String_14007A040("ProductName", 11), String_14007A040(g_debug, 0)); }
struct Source_1414681C0
{
    virtual void Slot0();
    virtual bool IsValid();
    char a08[0x24];
    std::atomic<bool> bValid;                   // 0x2c
    char a2d[3];
    String_14007A040 tError;                    // 0x30
    _RTL_SRWLOCK tLock;                         // 0x58

    String_14007A040 sub_000000014147BF10(const String_1400357E0& tName);   // 0x000000014147BF10
    __forceinline String_14007A040 Caption()
    {
        const ScopedLock tScope(tLock);
        if (!bValid)
            return String_14007A040(g_debug, 0);
        return sub_000000014147BF10(String_14007A040("Caption", 7));
    }
};
__forceinline String_14007A040 TakeError(Source_1414681C0* p)
{
    String_14007A040 t(p->tError.pData, p->tError.nSize);
    p->tError.clear();
    return t;
}
void* sub_00000001413B1F60();   // 0x00000001413B1F60
void sub_00000001413B2410(char* szOut, unsigned long long nSize, void* pInfo);   // 0x00000001413B2410
// The system's name: from the first source, from the registry, or from the program's own table up to the bracket.
// 0x0000000141467E90
String_14007A040 sub_0000000141467E90(Source_1414681C0* pSource, Registry_14147F720& tRegistry)
{
    String_14007A040 tResult;
    if (pSource->IsValid())
    {
        Move(tResult, pSource->Caption());
        const String_14007A040 tError(TakeError(pSource));
        if (tError.nSize != 0 && Logs())
            Logs();
    }
    if (tResult.empty() && tRegistry.hKey)
    {
        String_14007A040 t(tRegistry.sub_000000014147FC10(String_14007A040("ProductName", 11), String_14007A040(g_debug, 0)));
        tResult.MoveFrom(t);
    }
    if (tResult.empty())
    {
        char szName[0x40];
        sub_00000001413B2410(szName, sizeof(szName), sub_00000001413B1F60());
        const String_14007A040 tName(szName, Length(szName));
        const unsigned long long nOpen = FindIn(tName, '(', 0);
        if (nOpen != ~0ull)
        {
            Move(tResult, Part(tName, 0, nOpen));
        }
    }
    return tResult;
}
