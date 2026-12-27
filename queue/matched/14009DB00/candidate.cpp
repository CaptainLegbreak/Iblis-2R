#include <string.h>
struct SystemError_140B4C340
{
    unsigned int nCode;                     // 0x00
};
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* pBuffer, unsigned int nBytesToWrite, unsigned int* pBytesWritten, void* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned int nFlags, const char* szFrom, int nFromSize, wchar_t* wszTo, int nToSize);
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* wszPath, unsigned int nAccess, unsigned int nShare, void* pSecurity, unsigned int nDisposition, unsigned int nFlags, void* hTemplate);
extern "C" __declspec(dllimport) unsigned int __stdcall SetFilePointer(void* hFile, int nDistance, int* pDistanceHigh, unsigned int nMethod);

extern const int g_000000014157AB8C;   // 0x000000014157AB8C

// The kinds of a CreateFileW argument and the UTF-16 path. Being structs decides which registers they get.
struct FileAccess_140B4C340 { unsigned int nValue; };
struct Disposition_140B4C340 { unsigned int nValue; };
struct WidePath_140B4C340 { wchar_t* wszText; };

inline void AddOpenFlags_140B4C340(unsigned int nFlags, unsigned int& nAttributes)
{
    if (nFlags & 2)
        nAttributes |= 0x20000000;      // no buffering
    if (nFlags & 4)
        nAttributes |= 0x10000000;      // random access
    else if (nFlags & 8)
        nAttributes |= 0x08000000;      // sequential scan
}

inline void* OpenWide_140B4C340(const wchar_t* wszPath, unsigned int nAccess, unsigned int nAttributes, unsigned int nDisposition)
{
    return CreateFileW(wszPath, nAccess, 7, nullptr, nDisposition, nAttributes, nullptr);
}

// Opens a file by its UTF-8 path. nMode: 0 and 6 write, 1 and 7 read and write (made when missing), 2 read, 3 read and
// write (must exist), 4 write, 5 read and write (always made afresh); 6 and 7 append.
// 0x0000000140B4C340
static __declspec(noinline) SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags)
{
    Disposition_140B4C340 tDisposition;
    unsigned int nAttributes = 0x80;
    FileAccess_140B4C340 tAccess;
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
    AddOpenFlags_140B4C340(nFlags, nAttributes);
    const WidePath_140B4C340 tPath = { (wchar_t*)_alloca((strlen(szPath) + 1) * sizeof(wchar_t)) };
    MultiByteToWideChar(65001, 0, szPath, -1, tPath.wszText, 0x3FFFFFFF);
    void* const hFile = OpenWide_140B4C340(tPath.wszText, tAccess.nValue, nAttributes, tDisposition.nValue);
    *phFile = hFile;
    if (hFile == (void*)-1)
    {
        const SystemError_140B4C340 tError = { GetLastError() };
        return tError;
    }
    if (nMode == 6 || nMode == 7)
        SetFilePointer(hFile, 0, nullptr, 2);
    return (*(const SystemError_140B4C340*)&g_000000014157AB8C);
}


struct Settings_077F30
{
    char pad00[0x14];
    int nTick;                              // 0x14
};
struct Holder_1401F80B0
{
    char pad00[0x14];
    int n14;                                // 0x14
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
extern int g_0000000141DDF13C;   // 0x0000000141DDF13C

// A block of 500 recorded entries of 32 bytes.
struct Record_14009DB00
{
    char aData[0x20];
};
struct Block_14009DB00
{
    Record_14009DB00 aRecords[500];         // 0x0000
    int nRecords;                           // 0x3E80
    Block_14009DB00* pNext;                 // 0x3E88
};
extern Block_14009DB00 g_0000000141C792C0;   // 0x0000000141C792C0

// What the file starts with, after its size.
struct Header_14009DB00
{
    int nVersion;                           // 0x00
    int nBlocks;                            // 0x04
    int nRecords;                           // 0x08
    int nTick;                              // 0x0C
    int nPlayer;                            // 0x10
};
__forceinline int GetPlayer(const Holder_1401F80B0* p) { if (!p) return 0; return p->n14; }
// A Windows file handle in its own struct, as the opened file is handed over.
struct FileHandle_14009DB00 { void* hValue; };
// The file; it closes when the object goes.
struct File_14009DB00
{
    void* hFile;                            // 0x00

    __forceinline File_14009DB00(void* hOther) : hFile(hOther) {}
    __forceinline ~File_14009DB00()
    {
        if (hFile != (void*)-1)
            CloseHandle(hFile);
    }
    // Opens the file afresh for writing.
    __forceinline SystemError_140B4C340 Create(const char* szPath)
    {
        FileHandle_14009DB00 tOpened = { (void*)-1 };
        const SystemError_140B4C340 tError = sub_0000000140B4C340(&tOpened.hValue, szPath, 4, 0);
        hFile = tOpened.hValue;
        return tError;
    }
    __forceinline void Write(const void* pData, unsigned int nSize)
    {
        unsigned int nWritten;
        if (!WriteFile(hFile, pData, nSize, &nWritten, nullptr))
            GetLastError();
    }
};
// Writes the recorded input to Record.dr1: the size of the header, the header and every block's records.
// 0x000000014009DB00
void sub_000000014009DB00()
{
    g_0000000141DDF13C = 0;
    File_14009DB00 tFile((void*)-1);
    if (tFile.Create("Record.dr1").nCode != 0)
        return;
    Header_14009DB00 tHeader;
    tHeader.nVersion = 1;
    tHeader.nBlocks = 1;
    const Block_14009DB00* pBlock = &g_0000000141C792C0;
    if (pBlock->pNext)
    {
        do
        {
            ++tHeader.nBlocks;
            pBlock = pBlock->pNext;
        } while (pBlock->pNext);
    }
    tHeader.nRecords = tHeader.nBlocks * 500 + pBlock->nRecords - 500;
    tHeader.nTick = g_0000000141D22448->nTick;
    tHeader.nPlayer = GetPlayer(g_0000000141C790A8);
    int nSize = sizeof(tHeader);
    tFile.Write(&nSize, sizeof(nSize));
    tFile.Write(&tHeader, sizeof(tHeader));
    for (pBlock = &g_0000000141C792C0; pBlock; pBlock = pBlock->pNext)
        tFile.Write(pBlock, pBlock->nRecords * sizeof(Record_14009DB00));
}
