// iblis: std:c++17
#include <string.h>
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
    __forceinline unsigned long long size() const { return nSize; }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
// An operating-system error code.
struct SystemError_140AF1EF0
{
    unsigned int nCode;
};
extern "C" __declspec(dllimport) int __stdcall FindNextFileW(void* hFind, void* pFindData);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* hFind);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned int nFlags, const wchar_t* wszFrom, int nFromSize, char* szTo, int nToSize, const char* szDefault, int* pUsedDefault);

struct FindData_140AF1EF0
{
    unsigned int nAttributes;           // 0x000
    char pad_004[0x28];
    wchar_t wszName[260];               // 0x02C
    char pad_234[0x1C];
};

struct FoundFile_140AF1EF0
{
    const char* szName;                 // 0x00
    bool bDirectory;                    // 0x08
};

// Lists the entries of a folder, with their names in UTF-8.
struct FileFinder_140AF1EF0
{
    FindData_140AF1EF0 tData;           // 0x000
    void* hFind;                        // 0x250
    char szName[260];                   // 0x258

    FileFinder_140AF1EF0();
    __forceinline ~FileFinder_140AF1EF0()
    {
        if (hFind != (void*)-1)
            FindClose(hFind);
    }
    __forceinline void Close()
    {
        if (hFind != (void*)-1)
        {
            FindClose(hFind);
            hFind = (void*)-1;
        }
    }
    bool Next(FoundFile_140AF1EF0* pFile);
};
SystemError_140AF1EF0 sub_0000000140B4D750(FileFinder_140AF1EF0* pFinder, const char* szFolder);   // 0x0000000140B4D750
// iblis: differs its definition names a partial type for the same object and returns the error code as an int

__forceinline FileFinder_140AF1EF0::FileFinder_140AF1EF0()
{
    memset(&tData, 0, sizeof(tData));
    hFind = (void*)-1;
    memset(szName, 0, sizeof(szName));
}

__forceinline bool FileFinder_140AF1EF0::Next(FoundFile_140AF1EF0* pFile)
{
    for (;;)
    {
        if (szName[0] != 0)
        {
            if (!FindNextFileW(hFind, &tData))
            {
                GetLastError();
                return false;
            }
        }
        if (!WideCharToMultiByte(65001, 0, tData.wszName, -1, szName, sizeof(szName), nullptr, nullptr))
            return false;
        if (szName[0] == '.' && (szName[1] == 0 || (szName[1] == '.' && szName[2] == 0)))
            continue;
        pFile->szName = szName;
        pFile->bDirectory = (tData.nAttributes >> 4) & 1;
        return true;
    }
}

__forceinline int CompareN(const char* a, const char* b, unsigned long long n) { return n ? memcmp(a, b, n) : 0; }
__forceinline unsigned long long Min(unsigned long long a, unsigned long long b) { if (a < b) return a; return b; }
__forceinline const unsigned long long& MinR(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
__forceinline int Compare(const char* a, unsigned long long nA, const char* b, unsigned long long nB)
{
    unsigned long long n = nA;
    if (nB < n)
        n = nB;
    const int r = CompareN(a, b, n);
    return r != 0 ? r : (int)nA - (int)nB;
}
__forceinline int Compare(const String_1400357E0& a, const char* sz) { return Compare(a.pData, a.nSize, sz, Length(sz)); }
__forceinline String_1400357E0 Name(const FoundFile_140AF1EF0& t) { return String_1400357E0(t.szName); }
unsigned long sub_0000000140B4D690(const char* szPath);   // 0x0000000140B4D690
bool sub_00000001414770B0(const String_1400357E0& tFolder, bool);   // 0x00000001414770B0
__forceinline String_1400357E0 operator+(const String_1400357E0& a, const String_1400357E0& b) { return String_1400357E0(a).append(b.pData, b.nSize); }
// Removes a folder when there are no files in it or in the folders in it; whether it did.
// The second argument is never read; its only known value is the one the function hands to itself.
// 0x00000001414770B0
bool sub_00000001414770B0(const String_1400357E0& tFolder, bool)
{
    bool bEmpty = true;
    if (tFolder.nSize == 0)
        return bEmpty;
    FileFinder_140AF1EF0 tFinder;
    FOG_GetAllocator();
    if (sub_0000000140B4D750(&tFinder, tFolder.pData).nCode == 0)
    {
        FoundFile_140AF1EF0 tFile;
        while (tFinder.Next(&tFile))
        {
            const String_1400357E0 tName(tFile.szName);
            if (tFile.bDirectory)
            {
                if (Compare(tName, ".") == 0 || Compare(tName, "..") == 0)
                    continue;
                if (!sub_00000001414770B0(tFolder + tName, true))
                    bEmpty = false;
            }
            else
                bEmpty = false;
        }
        tFinder.Close();
    }
    if (bEmpty)
        sub_0000000140B4D690(tFolder.pData);
    return bEmpty;
}
