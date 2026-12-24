// iblis: std:c++17
#include "D2R/Allocator.h"

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" size_t strlen(const char* sz);
#pragma intrinsic(strlen)

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020

struct String_140758CE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[0x20];                     // 0x18

    String_140758CE0() : nCapacity(0x800000000000001F) { pData = aBuffer; nSize = 0; pData[0] = 0; } 
};

struct Bytes_140758CE0
{
    void* pData = nullptr;                  // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nCapacity = 0;       // 0x10
};

inline size_t Length(const char* s) { size_t n = 0; if (*s) n = strlen(s); return n; }
struct SaveFile_140758CE0
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Bytes_140758CE0 tData;                  // 0x08
    String_140758CE0 tName;                 // 0x20
    long nState;
    struct P { unsigned long long p; } pPending;

    explicit SaveFile_140758CE0(const char* szName) : nState(0), pPending()
    {
        sub_00000001400648B0(&tName, szName, szName[0] != 0 ? strlen(szName) : 0);
        InitializeSRWLock(&tLock);
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Array_1400850D0;
void sub_00000001400850D0(Array_1400850D0* pThis, unsigned long long nRequired);   // 0x00000001400850D0

struct FileList_140758CE0
{
    SaveFile_140758CE0** pData;             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    SaveFile_140758CE0*& PushBack(SaveFile_140758CE0* p)
    {
        if (nCount == nCapacity)
            sub_00000001400850D0((Array_1400850D0*)this, nCapacity + 1);
        SaveFile_140758CE0*& r = pData[nCount];
        r = p;
        ++nCount;
        return r;
    }
    SaveFile_140758CE0* Back() { return pData[nCount - 1]; }
};

struct Container_140758CE0
{
    const char* szName;                     // 0x00
    char unk008[0x360 - 8];
    FileList_140758CE0 tFiles;              // 0x360

    SaveFile_140758CE0* sub_0000000140758E30(const char* szFile);   // 0x0000000140758E30
    SaveFile_140758CE0* sub_0000000140758CE0(const char* szFile);
};

// Finds a save file by name; makes one when the container has none.
// 0x0000000140758CE0
SaveFile_140758CE0* Container_140758CE0::sub_0000000140758CE0(const char* szFile)
{
    SaveFile_140758CE0* pFile = sub_0000000140758E30(szFile);
    if (pFile)
        return pFile;
    sub_0000000140B57020("SaveSystem", 4, "<>", 0, "Created save file %s in container %s", szFile, szName);
    FileList_140758CE0& t = tFiles;
    return t.PushBack(new SaveFile_140758CE0(szFile));
}
