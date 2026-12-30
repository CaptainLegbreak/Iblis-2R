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
     __forceinline bool empty() const { return nSize == 0; }
    __forceinline void clear() { *pData = 0; nSize = 0; }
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
extern const char g_0000000141568C30[];   // 0x0000000141568C30
__forceinline unsigned long long Min(unsigned long long a, unsigned long long b) { if (a < b) return a; return b; }
// The text library looks for one of several characters; a single one is a set of one.
__forceinline unsigned long long FindLastOf(const char* p, unsigned long long nSize, char c, unsigned long long nPos)
{
    if (nPos > nSize)
        nPos = nSize;
    if (!nSize)
        return ~0ull;
    unsigned long long n = nSize - 1;
    if (nPos < n)
        n = nPos;
    const char* const pSet = &c;
    for (;;)
    {
        for (unsigned long long i = 0; i < 1; ++i)
            if (p[n] == pSet[i])
                return n;
        if (!n)
            break;
        --n;
    }
    return ~0ull;
}
__forceinline String_1400357E0 From(const String_1400357E0& t, unsigned long long nFrom) { return String_1400357E0(t.pData + nFrom, t.nSize - nFrom); }
__forceinline String_1400357E0 Part(const String_1400357E0& t, unsigned long long nFrom, unsigned long long nCount) { return String_1400357E0(t.pData + nFrom, Min(nCount, t.nSize - nFrom)); }
String_1400357E0 sub_0000000141477E50(const String_1400357E0& tFolder, void* pFirst);   // 0x0000000141477E50
// Splits a path into its folder and the name after the last backslash. A path without one gets the folder that is the default.
// 0x0000000141477CA0
void sub_0000000141477CA0(const String_1400357E0& tPath, String_1400357E0& tFolder, String_1400357E0& tName)
{
    tFolder.clear();
    tName.clear();
    if (tPath.nSize != 0)
    {
        const unsigned long long n = FindLastOf(tPath.pData, tPath.nSize, '\\', ~0ull);
        if (n == ~0ull)
        {
            String_1400357E0 tNone(g_0000000141568C30, 0);
            sub_0000000141477CA0(sub_0000000141477E50(tPath, &tNone), tFolder, tName);
        }
        else
        {
            Move(tFolder, Part(tPath, 0, n));
            Move(tName, From(tPath, n + 1));
        }
    }
}
