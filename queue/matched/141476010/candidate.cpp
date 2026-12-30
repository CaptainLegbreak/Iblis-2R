// iblis: std:c++17
extern "C" int memcmp(const void* pA, const void* pB, unsigned long long nSize);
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
            other.pData = other.aBuffer;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    __forceinline String_1400357E0& insert(unsigned long long nAt, const String_1400357E0& t);
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
String_1400357E0* sub_000000014005EE20(String_1400357E0* pString, unsigned long long nAt, const char* pText, unsigned long long nCount);   // 0x000000014005EE20
// iblis: differs the string type is spelled out here; the verified definition uses its own name for it
__forceinline String_1400357E0& String_1400357E0::insert(unsigned long long nAt, const String_1400357E0& t) { return *sub_000000014005EE20(this, nAt, t.pData, t.nSize); }
__forceinline int CompareN(const char* a, const char* b, unsigned long long n) { return n ? memcmp(a, b, n) : 0; }
__forceinline unsigned long long Min(unsigned long long a, unsigned long long b) { if (a < b) return a; return b; }
__forceinline int Compare(const char* a, unsigned long long nA, const char* b, unsigned long long nB)
{
    const unsigned long long n = Min(nB, nA);
    const int r = CompareN(a, b, n);
    return r != 0 ? r : (int)nA - (int)nB;
}
__forceinline int Compare(const String_1400357E0& a, const String_1400357E0& b) { return Compare(a.pData, a.nSize, b.pData, b.nSize); }
unsigned long sub_0000000140B4C080(const char* pFrom, const char* pTo);   // 0x0000000140B4C080
bool sub_0000000140B4D3A0(const char* szPath);   // 0x0000000140B4D3A0
unsigned long sub_0000000140B4D460(const char* szPath, bool bCreateParents);   // 0x0000000140B4D460
bool sub_0000000140B4BEE0(const char* szPath);   // 0x0000000140B4BEE0
unsigned long sub_0000000140B4BFA0(const char* szPath);   // 0x0000000140B4BFA0
int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
extern const char g_0000000141568C30[];   // 0x0000000141568C30
struct StringArray_14005CB50
{
    String_1400357E0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~StringArray_14005CB50();   // 0x000000014005CC40
};
StringArray_14005CB50 sub_0000000141477440(const String_1400357E0& tFolder, const String_1400357E0& tMask);   // 0x0000000141477440
bool sub_00000001414770B0(const String_1400357E0& tFolder);   // 0x00000001414770B0
__forceinline void Log()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
__forceinline void Log(const char* szMessage, const String_1400357E0& tPath)
{
    if (sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, szMessage, tPath.pData);
}
__forceinline String_1400357E0 operator+(const String_1400357E0& a, String_1400357E0&& b) { return static_cast<String_1400357E0&&>(b.insert(0, a)); }
__forceinline String_1400357E0 NewName(const String_1400357E0& tOld, const String_1400357E0& tFrom, const String_1400357E0& tTo) { return tTo + String_1400357E0(tOld.pData + tFrom.nSize, tOld.nSize - tFrom.nSize); }
__forceinline void MoveTo(const String_1400357E0& tOld, const String_1400357E0& tNew)
{
        if (sub_0000000140B4BEE0(tNew.pData))
        {
            Log();
            if (sub_0000000140B4BFA0(tOld.pData) != 0)
                Log("Failed to delete old file: %s", tOld);
        }
        else if (sub_0000000140B4C080(tOld.pData, tNew.pData) != 0)
            Log("Failed to move file: %s", tOld);
}
__forceinline void MoveOne(const String_1400357E0& tFile, const String_1400357E0& tFrom, const String_1400357E0& tTo)
{
        const String_1400357E0 tOld(tFile);
        const String_1400357E0 tNew(tTo + String_1400357E0(tOld.pData + tFrom.nSize, tOld.nSize - tFrom.nSize));
        if (sub_0000000140B4BEE0(tNew.pData))
        {
            Log();
            if (sub_0000000140B4BFA0(tOld.pData) != 0)
                Log("Failed to delete old file: %s", tOld);
        }
        else if (sub_0000000140B4C080(tOld.pData, tNew.pData) != 0)
            Log("Failed to move file: %s", tOld);
}
__forceinline StringArray_14005CB50 Files(const String_1400357E0& tFolder) { return sub_0000000141477440(tFolder, String_1400357E0(g_0000000141568C30, 0)); }
// Moves the files of one folder to another, when the folder itself can't be moved.
// 0x0000000141476010
void sub_0000000141476010(const String_1400357E0& tFrom, const String_1400357E0& tTo)
{
    if (Compare(tFrom, tTo) == 0)
        return;
    if (sub_0000000140B4C080(tFrom.pData, tTo.pData) == 0)
        return;
    if (!sub_0000000140B4D3A0(tTo.pData))
        sub_0000000140B4D460(tTo.pData, false);
    const StringArray_14005CB50 aFiles(sub_0000000141477440(tFrom, String_1400357E0(g_0000000141568C30, 0)));
    Log();
    const String_1400357E0* p = aFiles.pData;
    const unsigned long long nFiles = aFiles.nSize;
    for (unsigned long long i = 0; i < nFiles; ++i)
    {
                const String_1400357E0 tOld(p[i]);
        const String_1400357E0& tNew = NewName(tOld, tFrom, tTo);
        if (sub_0000000140B4BEE0(tNew.pData))
        {
            Log();
            if (sub_0000000140B4BFA0(tOld.pData) != 0)
                Log("Failed to delete old file: %s", tOld);
        }
        else if (sub_0000000140B4C080(tOld.pData, tNew.pData) != 0)
            Log("Failed to move file: %s", tOld);

    }
    if (!sub_00000001414770B0(tFrom))
        Log();
}
