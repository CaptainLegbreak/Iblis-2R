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
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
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
     __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            // non-original: a loop of one empty round, which leaves no code. It keeps two registers of this copy as the retail build has them; ten
            // ordinary forms of the two halves were tried
            for (int nOnce = 1; nOnce; --nOnce) { }
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, const String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(const_cast<String_1400357E0&>(tFrom))); }
struct _RTL_SRWLOCK
{
    void* p;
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
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern const char g_000000014162CE68[8];   // 0x000000014162CE68
__forceinline String_1400357E0 Add(String_1400357E0&& a, const String_1400357E0& b) { return static_cast<String_1400357E0&&>(a.append(b.pData, b.nSize)); }
// What the system says of itself.
struct Source_1414681C0
{
    char a00[0x2C];
    std::atomic<bool> bValid;                        // 0x2C
    char a2D[0x2B];
    _RTL_SRWLOCK tLock;            // 0x58

    String_1400357E0 sub_000000014147BF10(const String_1400357E0& tName);   // 0x000000014147BF10
    String_1400357E0 sub_000000014147A920();
};
// The version, with the service pack behind it.
// 0x000000014147A920
String_1400357E0 Source_1414681C0::sub_000000014147A920()
{
    const ScopedLock tScope(tLock);
    if (!bValid)
        return String_1400357E0(g_0000000141568C30, 0);
    String_1400357E0 tPack(sub_000000014147BF10(String_1400357E0("CSDVersion", 10)));
    if (tPack.nSize != 0)
    {
        String_1400357E0 t(static_cast<const String_1400357E0&>(String_1400357E0("-", 1).append(tPack.pData, tPack.nSize)));
        Move(tPack, t);
    }
    return Add(sub_000000014147BF10(String_1400357E0(g_000000014162CE68, *g_000000014162CE68 ? 7 : 0)), tPack);
}
