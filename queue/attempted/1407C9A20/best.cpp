// iblis: std:c++17
#include "D2R/Allocator.h"

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" size_t strlen(const char* sz);
#pragma intrinsic(strlen)

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
void sub_0000000140BD1C10(const char*, int, const char*, int, const char*, ...);   // 0x0000000140BD1C10

struct String_1407C9A20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[0x20];                     // 0x18

    String_1407C9A20() : nCapacity(0x800000000000001F) { pData = aBuffer; nSize = 0; pData[0] = 0; } 
};

struct Bytes_1407C9A20
{
    void* pData = nullptr;                  // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nCapacity = 0;       // 0x10
};

inline size_t Length(const char* s) { size_t n = 0; if (*s) n = strlen(s); return n; }
struct SaveFile_1407C9A20
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Bytes_1407C9A20 tData;                  // 0x08
    String_1407C9A20 tName;                 // 0x20
    long nState;
    struct P { unsigned long long p; } pPending;

    explicit SaveFile_1407C9A20(const char* szName) : nState(0), pPending()
    {
        sub_0000000140069E00(&tName, szName, szName[0] != 0 ? strlen(szName) : 0);
        InitializeSRWLock(&tLock);
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Array_1400959F0;
void sub_00000001400959F0(Array_1400959F0* pThis, unsigned long long nRequired);   // 0x00000001400959F0

struct FileList_1407C9A20
{
    SaveFile_1407C9A20** pData;             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    SaveFile_1407C9A20*& PushBack(SaveFile_1407C9A20* p)
    {
        if (nCount == nCapacity)
            sub_00000001400959F0((Array_1400959F0*)this, nCapacity + 1);
        SaveFile_1407C9A20*& r = pData[nCount];
        r = p;
        ++nCount;
        return r;
    }
    SaveFile_1407C9A20* Back() { return pData[nCount - 1]; }
};

struct Container_1407C9A20
{
    const char* szName;                     // 0x00
    char unk008[0x360 - 8];
    FileList_1407C9A20 tFiles;              // 0x360

    SaveFile_1407C9A20* sub_00000001407C9B70(const char* szFile);   // 0x00000001407C9B70
    SaveFile_1407C9A20* sub_00000001407C9A20(const char* szFile);
};

// Finds a save file by name; makes one when the container has none.
// 0x00000001407C9A20
SaveFile_1407C9A20* Container_1407C9A20::sub_00000001407C9A20(const char* szFile)
{
    SaveFile_1407C9A20* pFile = sub_00000001407C9B70(szFile);
    if (pFile)
        return pFile;
    sub_0000000140BD1C10("SaveSystem", 4, "<>", 0, "Created save file %s in container %s", szFile, szName);
    FileList_1407C9A20& t = tFiles;
    return t.PushBack(new SaveFile_1407C9A20(szFile));
}
