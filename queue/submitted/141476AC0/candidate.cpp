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
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData = other.aBuffer;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    __forceinline char* end() { return pData + nSize; }
    __forceinline void push_back(char c)
    {
        const unsigned long long nNew = nSize + 1;
        reserve(nNew);
        *end() = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};
extern "C" void* __cdecl memcpy(void* pTo, const void* pFrom, unsigned long long nLength);
#pragma intrinsic(memcpy)
String_1400357E0 sub_00000001414766E0(bool b);   // 0x00000001414766E0
extern char g_0000000141D218E0[0x400];   // 0x0000000141D218E0
extern char g_0000000141D21CE0[0x400];   // 0x0000000141D21CE0
// Ends a path with a backslash.
__forceinline void AddSlash(String_1400357E0& tPath)
{
    if (*(tPath.end() - 1) != '\\')
        tPath.push_back('\\');
}
__forceinline void AddFolder(String_1400357E0& tPath, const char* szName, unsigned long long nLength)
{
    tPath.append(szName, nLength);
    tPath.push_back('\\');
}
template <unsigned long long N>
__forceinline void CopyText(char (&szTo)[N], const char* szFrom)
{
    const unsigned long long nLength = strlen(szFrom);
    const unsigned long long n = nLength < N - 1 ? nLength : N - 1;
    memcpy(szTo, szFrom, n);
    szTo[n] = 0;
}
__forceinline String_1400357E0 MakePath(bool bFirst)
{
    String_1400357E0 tPath(sub_00000001414766E0(bFirst));
    (void)*tPath.pData;   // non-original: nothing is read, but the compiler meets the pointer before the size
    if (tPath.nSize == 0)
        tPath.assign("C:\\ProgramData\\", 15);
    AddSlash(tPath);
    AddFolder(tPath, "Blizzard Entertainment", 22);
    AddFolder(tPath, "Telemetry", 9);
    AddSlash(tPath);
    if (tPath.nSize < 0x400)
    {
        if (bFirst)
            CopyText(g_0000000141D218E0, tPath.pData);
        else
            CopyText(g_0000000141D21CE0, tPath.pData);
    }
    return String_1400357E0(static_cast<String_1400357E0&&>(tPath));
}
// The folder that the service keeps its files in, with a backslash at the end; the folder that was given goes first.
// 0x0000000141476AC0
String_1400357E0 sub_0000000141476AC0(bool bFirst)
{
    if (bFirst)
    {
        if (*g_0000000141D218E0)
            return String_1400357E0(g_0000000141D218E0);
    }
    else
    {
        if (*g_0000000141D21CE0)
            return String_1400357E0(g_0000000141D21CE0);
    }
    return MakePath(bFirst);
}
