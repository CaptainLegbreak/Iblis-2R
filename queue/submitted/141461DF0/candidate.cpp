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
extern "C" int memcmp(const void* pA, const void* pB, unsigned long long nSize);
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

// The same text, with its constructor from one that goes away.
struct String_000000014005D040 : String_1400357E0
{
    __forceinline String_000000014005D040(const char* pText, unsigned long long nLength) : String_1400357E0(pText, nLength) {}
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};
String_1400357E0 sub_0000000141455ED0(const String_1400357E0& t);   // 0x0000000141455ED0
__forceinline unsigned long long Min(unsigned long long a, unsigned long long b) { if (a < b) return a; return b; }
__forceinline int CompareN(const char* a, const char* b, unsigned long long n) { return n ? memcmp(a, b, n) : 0; }
__forceinline int Compare(const char* a, unsigned long long nA, const char* b, unsigned long long nB)
{
    const unsigned long long n = Min(nB, nA);
    int r = CompareN(a, b, n);
    if (r == 0)
        r = (int)nA - (int)nB;
    return r;
}
__forceinline int Compare(const String_1400357E0& a, const String_1400357E0& b) { return Compare(a.pData, a.nSize, b.pData, b.nSize); }
__forceinline int Compare(const String_1400357E0& a, const char* sz) { return Compare(a.pData, a.nSize, sz, Length(sz)); }
// The text library's search for one piece in another.
__forceinline unsigned long long Find(const char* p, unsigned long long nSize, const char* pFind, unsigned long long nFrom, unsigned long long nFind)
{
    for (unsigned long long n = nFrom; n + nFind <= nSize; ++n)
    {
        for (unsigned long long i = 0; ; ++i)
        {
            if (i >= nFind)
                return n;
            if (p[n + i] != pFind[i])
                break;
        }
    }
    return ~0ull;
}
__forceinline char ToLower(char c) { return (unsigned char)(c - 'A') <= 25 ? c + 32 : c; }
// The text while it is changed. Its destructor is the one the compiler writes.
struct Holder
{
    String_000000014005D040 t;
    __forceinline Holder(const char* p, unsigned long long n) : t(p, n) {}
};
__forceinline String_000000014005D040 Lower(const String_1400357E0& t)
{
    Holder h(t.pData, t.nSize);
    String_000000014005D040& r = h.t;
    char* const pEnd = r.pData + r.nSize;
    for (char* p = r.pData; p != pEnd; ++p)
        *p = ToLower(*p);
    return String_000000014005D040(static_cast<String_000000014005D040&&>(r));
}
// Machine ids that many machines share.
static const char* const g_aszNames[3] = { "4b96a800-61bc-11e7-be5a-378fccc8f578", "00000000-0000-0000-0000-000000000000", "00000000-0040-0080-0000-000000000000" };
// Whether a text can't be a name: it is empty, has spaces round it or a zero in it, or is one of the words that say nothing.
// 0x0000000141461DF0
bool sub_0000000141461DF0(const String_1400357E0& t)
{
    if (sub_0000000141455ED0(t).nSize == 0)
        return true;
    if (Compare(sub_0000000141455ED0(t), t) != 0)
        return true;
    const char c = '\0';
    const unsigned long long n = Find(t.pData, t.nSize, &c, 0, 1);
    if (n != ~0ull && (n != t.nSize || n == 0) || n < t.nSize)
        return true;
    const String_000000014005D040 tLower(Lower(t));
    for (unsigned long long i = 0; i < 3; ++i)
        if (Compare(tLower, g_aszNames[i]) == 0)
            return true;
    return false;
}
