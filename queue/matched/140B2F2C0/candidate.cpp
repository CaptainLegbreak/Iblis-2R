#include <string.h>

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pSize);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned int nBytesToRead, unsigned int* pBytesRead, void* pOverlapped);

extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned int nFlags, const char* szFrom, int nFromSize, wchar_t* wszTo, int nToSize);
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* wszPath, unsigned int nAccess, unsigned int nShare, void* pSecurity, unsigned int nDisposition, unsigned int nFlags, void* hTemplate);
extern "C" __declspec(dllimport) unsigned int __stdcall SetFilePointer(void* hFile, int nDistance, int* pDistanceHigh, unsigned int nMethod);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

// An operating-system error code.
struct SystemError_140B2F2C0
{
    unsigned int nCode;
};
extern const int g_000000014165C98C;   // 0x000000014165C98C
// iblis: differs the error code is a small struct: only that keeps it in the image's registers

// The kinds of a CreateFileW argument and the UTF-16 path. Being structs decides which registers they get.
struct FileAccess_140B2F2C0 { unsigned int nValue; };
struct Disposition_140B2F2C0 { unsigned int nValue; };
struct WidePath_140B2F2C0 { wchar_t* wszText; };

inline void AddOpenFlags_140B2F2C0(unsigned int nFlags, unsigned int& nAttributes)
{
    if (nFlags & 2)
        nAttributes |= 0x20000000;      // no buffering
    if (nFlags & 4)
        nAttributes |= 0x10000000;      // random access
    else if (nFlags & 8)
        nAttributes |= 0x08000000;      // sequential scan
}

inline void* OpenWide_140B2F2C0(const wchar_t* wszPath, unsigned int nAccess, unsigned int nAttributes, unsigned int nDisposition)
{
    return CreateFileW(wszPath, nAccess, 7, nullptr, nDisposition, nAttributes, nullptr);
}

// Opens a file by its UTF-8 path. nMode: 0 and 6 write, 1 and 7 read and write (made when missing), 2 read, 3 read and
// write (must exist), 4 write, 5 read and write (always made afresh); 6 and 7 append.
// 0x0000000140BC66E0
static __declspec(noinline) SystemError_140B2F2C0 sub_0000000140BC66E0(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags)
{
    Disposition_140B2F2C0 tDisposition;
    unsigned int nAttributes = 0x80;
    FileAccess_140B2F2C0 tAccess;
    switch (nMode)
    {
    case 0:
    case 6:
        tAccess.nValue = 0x40000000;
        tDisposition.nValue = 4;
        break;
    case 2:
        tAccess.nValue = 0x80000000;
        tDisposition.nValue = 3;
        break;
    case 3:
        tAccess.nValue = 0xC0000000;
        tDisposition.nValue = 3;
        break;
    case 4:
        tAccess.nValue = 0x40000000;
        tDisposition.nValue = 2;
        break;
    case 5:
        tAccess.nValue = 0xC0000000;
        tDisposition.nValue = 2;
        break;
    case 1:
    case 7:
        tAccess.nValue = 0xC0000000;
        tDisposition.nValue = 4;
        break;
    default:
        return { 87 };
    }
    AddOpenFlags_140B2F2C0(nFlags, nAttributes);
    const WidePath_140B2F2C0 tPath = { (wchar_t*)_alloca((strlen(szPath) + 1) * sizeof(wchar_t)) };
    MultiByteToWideChar(65001, 0, szPath, -1, tPath.wszText, 0x3FFFFFFF);
    void* const hFile = OpenWide_140B2F2C0(tPath.wszText, tAccess.nValue, nAttributes, tDisposition.nValue);
    *phFile = hFile;
    if (hFile == (void*)-1)
    {
        const SystemError_140B2F2C0 tError = { GetLastError() };
        return tError;
    }
    if (nMode == 6 || nMode == 7)
        SetFilePointer(hFile, 0, nullptr, 2);
    return (*(const SystemError_140B2F2C0*)&g_000000014165C98C);
}

// A text on an allocator.
struct Text_140B2F2C0
{
    void* pOwner;                       // 0x00
    char* pData;                        // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14
};
void sub_00000001400E4020(Text_140B2F2C0* pText, unsigned int nSize);   // 0x00000001400E4020
// iblis: differs this unit's own type for the same text buffer

// An open file, closed at the end of its scope.
struct File_140B2F2C0
{
    void* hFile;

    File_140B2F2C0() : hFile((void*)-1) {}
    ~File_140B2F2C0()
    {
        if (hFile != (void*)-1)
            CloseHandle(hFile);
    }

    SystemError_140B2F2C0 Open(const char* szPath, int nMode)
    {
        void* hOpened = (void*)-1;
        const SystemError_140B2F2C0 tError = sub_0000000140BC66E0(&hOpened, szPath, nMode, 0);
        hFile = hOpened;
        return tError;
    }

    bool Size(unsigned long long* pSize) const
    {
        long long nSize;
        if (!GetFileSizeEx(hFile, &nSize))
            return false;
        *pSize = nSize;
        return true;
    }

    // Reads on from the present position; a closed pipe isn't an error. The number of bytes read comes back through pRead.
    SystemError_140B2F2C0 Read(void* pData, unsigned int nSize, unsigned int* pRead) const
    {
        unsigned int nRead;
        if (!ReadFile(hFile, pData, nSize, &nRead, nullptr))
        {
            *pRead = 0;
            const SystemError_140B2F2C0 tError = { GetLastError() };
            return tError.nCode == 109 ? (*(const SystemError_140B2F2C0*)&g_000000014165C98C) : tError;
        }
        *pRead = nRead;
        return (*(const SystemError_140B2F2C0*)&g_000000014165C98C);
    }
};

// Reads a whole file into the text.
// 0x0000000140B2F2C0
SystemError_140B2F2C0 sub_0000000140B2F2C0(const char* szPath, Text_140B2F2C0* pText)
{
    File_140B2F2C0 tFile;
    SystemError_140B2F2C0 tError = tFile.Open(szPath, 2);
    if (tError.nCode != 0)
        return tError;
    unsigned long long nSize;
    if (!tFile.Size(&nSize) || nSize == 0)
        return { 87 };
    if (nSize > 0xFFFFFFFF)
        return { 122 };
    sub_00000001400E4020(pText, (unsigned int)nSize);
    unsigned int nRead;
    tError = tFile.Read(pText->pData, pText->nSize, &nRead);
    if (tError.nCode != 0)
        return tError;
    if (nRead != pText->nSize)
        return { 122 };
    return (*(const SystemError_140B2F2C0*)&g_000000014165C98C);
}
