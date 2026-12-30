// iblis: std:c++17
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
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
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
struct Less_141473860;
struct Key_141473860
{
    String_1400357E0 tService;                  // 0x00
    String_1400357E0 tName;                     // 0x28
};
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nLength);
#pragma intrinsic(memcmp)
__forceinline int Compare(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    const unsigned long long n = nB >= nA ? nA : nB;
    int nResult = 0;
    int& r = nResult;
    if (n)
        r = memcmp(pA, pB, n);
    if (r == 0)
    {
        r = static_cast<int>(nA);
        r -= static_cast<int>(nB);
    }
    return r;
}
struct View { const char* p; unsigned long long n; };
__forceinline int Compare(const View& a, const View& b) { return Compare(a.p, a.n, b.p, b.n); }
__forceinline bool operator<(const String_1400357E0& a, const String_1400357E0& b) { return Compare(View{ a.pData, a.nSize }, View{ b.pData, b.nSize }) < 0; }
// Goes by the service, then by the name.
// 0x0000000141473790
bool sub_0000000141473790(const Less_141473860* pLess, const Key_141473860* pA, const Key_141473860* pB)
{
    return pA->tService < pB->tService || (!(pB->tService < pA->tService) && pA->tName < pB->tName);
}
