#include <string.h>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_1409EC200
{
    void* pfnSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* apfnSlot2[2];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_1409EC200* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* pBuffer, unsigned int nBytesToWrite, unsigned int* pBytesWritten, void* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

struct SystemError_140B4C340 { unsigned int nCode; };
__declspec(noalias) SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140B4C340
extern const int g_000000014157AB8C;   // 0x000000014157AB8C

// A file, closed at the end of its scope
struct File_1409EC200
{
    void* hFile;

    File_1409EC200() : hFile((void*)-1) {}
    ~File_1409EC200() { Close(); }
    void Close()
    {
        if (hFile != (void*)-1)
        {
            CloseHandle(hFile);
            hFile = (void*)-1;
        }
    }
    SystemError_140B4C340 Open(const char* szPath, unsigned int nMode, unsigned int nFlags) { return sub_0000000140B4C340(&hFile, szPath, nMode, nFlags); }
    SystemError_140B4C340 Write(const void* pData, unsigned int nSize, unsigned int* pWritten)
    {
        unsigned int nWritten;
        if (!WriteFile(hFile, pData, nSize, &nWritten, nullptr))
        {
            *pWritten = 0;
            const SystemError_140B4C340 tError = { GetLastError() };
            return tError;
        }
        *pWritten = nWritten;
        return *(const SystemError_140B4C340*)&g_000000014157AB8C;
    }
};

inline void* Allocate_1409EC200(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
    return pfnAllocate(pAllocator, nSize, 16);
}
inline void Free_1409EC200(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

// A block of bytes from the game's allocator
struct Bytes_1409EC200
{
    char* pData;
    unsigned long long nSize;

    explicit Bytes_1409EC200(unsigned long long n) : nSize(n)
    {
        pData = (char*)Allocate_1409EC200(n);
        memset(pData, 0, n);
    }
    Bytes_1409EC200(unsigned long long n, char c) : nSize(n)
    {
        pData = (char*)Allocate_1409EC200(n);
        for (char* p = pData, * pEnd = pData + n; p != pEnd; ++p)
            *p = c;
    }
    ~Bytes_1409EC200() { Free_1409EC200(pData); }
    char* data() { return pData; }
    unsigned long long size() const { return nSize; }
};

int sub_000000014016A0F0(char* szBuffer, const char* szFormat, ...);   // 0x000000014016A0F0
void sub_0000000140B4CC80(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140B4CC80
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00

struct sub_00000001409A2A10Strc;
void sub_00000001409EC130(sub_00000001409A2A10Strc* p, unsigned result);   // 0x00000001409EC130
struct Key_1409EC900;
struct Tree_1409EC900;
struct Context_1409EC970;
struct Context_1409ECA30;
struct Context_1409ECB30;
struct SourceName_1409ECB30;
void sub_00000001409EC900(const Key_1409EC900* pKey, void (*pfnCallback)(void* pValue, int nValue), Tree_1409EC900* pTree);   // 0x00000001409EC900
void sub_00000001409EC970(const unsigned long long* pKey, void (*pfnCallback)(const char* pData, int nSize), Context_1409EC970* pContext);   // 0x00000001409EC970
void sub_00000001409ECA30(const unsigned long long* pKey, void (*pfnCallback)(const char* pData, int nSize), Context_1409ECA30* pContext);   // 0x00000001409ECA30
void sub_00000001409ECB30(const SourceName_1409ECB30* pName, void (*pfnCallback)(const char* pData, int nSize), Context_1409ECB30* pContext);   // 0x00000001409ECB30

// The decoder asks for a shader's data by an identifier; the callback hands the data over
typedef void (*Lookup_1409EC200)(const void* pIdentifier, void* pfnSetData, void* pUserData);

struct CrashDumpInfo_1409EC200
{
    char szDriver[0x100];               // 0x000
    unsigned int nProcess;              // 0x100
    int nApi;                           // 0x104
};

// NVIDIA Aftermath's entry points
struct Aftermath_1409EC200
{
    void* ap00[12];                     // 0x00
    unsigned int (*pfnCreateDecoder)(int nVersion, const void* pDump, unsigned int nDumpSize, void** ppDecoder);   // 0x60
    unsigned int (*pfnDestroyDecoder)(void* pDecoder);   // 0x68
    unsigned int (*pfnGetBaseInfo)(void* pDecoder, CrashDumpInfo_1409EC200* pInfo);   // 0x70
    unsigned int (*pfnGetDescriptionSize)(void* pDecoder, int nDescription, unsigned int* pSize);   // 0x78
    unsigned int (*pfnGetDescription)(void* pDecoder, int nDescription, unsigned int nSize, char* pOut);   // 0x80
    unsigned int (*pfnGenerateJson)(void* pDecoder, unsigned int nDecoderFlags, unsigned int nFormatFlags, Lookup_1409EC200 pfnShaderDebugInfo, Lookup_1409EC200 pfnShader, Lookup_1409EC200 pfnShaderSource, Lookup_1409EC200 pfnShaderSourceDebug, void* pUserData, unsigned int* pSize);   // 0x88
    unsigned int (*pfnGetJson)(void* pDecoder, unsigned int nSize, char* pOut);   // 0x90
    void* ap98[5];                      // 0x98
    const char* szFolder;               // 0xC0
};

struct CrashTracker_1409EC200
{
    char unk00[0x20];
    char aErrors[0x20];                 // 0x20
    Aftermath_1409EC200* pApi;                // 0x40

    void WriteCrashDump(const void* pDump, unsigned int nDumpSize);
};

inline bool Failed_1409EC200(unsigned int nResult) { return (nResult & 0xFFF00000) == 0xBAD00000; }

extern int g_0000000141E811E0;   // 0x0000000141E811E0

#define CHECK_1409EC200(call) \
    nResult = call; \
    if (Failed_1409EC200(nResult)) \
    { \
        sub_00000001409EC130((sub_00000001409A2A10Strc*)aErrors, nResult); \
        return; \
    }

// Writes a GPU crash dump to a file named after the application, its process and a count, and the decoded dump next
// to it as JSON.
// 0x00000001409EC200
void CrashTracker_1409EC200::WriteCrashDump(const void* pDump, unsigned int nDumpSize)
{
    unsigned int nResult;
    void* pDecoder = nullptr;
    CHECK_1409EC200(pApi->pfnCreateDecoder(0x209, pDump, nDumpSize, &pDecoder))
    CrashDumpInfo_1409EC200 tInfo = {};
    CHECK_1409EC200(pApi->pfnGetBaseInfo(pDecoder, &tInfo))
    unsigned int nNameLength = 0;
    CHECK_1409EC200(pApi->pfnGetDescriptionSize(pDecoder, 1, &nNameLength))
    Bytes_1409EC200 tName(nNameLength, '\0');
    CHECK_1409EC200(pApi->pfnGetDescription(pDecoder, 1, (unsigned int)tName.size(), tName.data()))
    ++g_0000000141E811E0;
    char szBase[0x100];
    sub_000000014016A0F0(szBase, "%s-%u-%d", tName.data(), tInfo.nProcess, g_0000000141E811E0);
    char szDump[0x100];
    sub_0000000140B4CC80(szDump, sizeof(szDump), szBase, strlen(szBase), "nv-gpudmp");
    char szDumpPath[0x30C];
    sub_0000000140B4CA00(szDumpPath, sizeof(szDumpPath), pApi->szFolder, szDump);
    File_1409EC200 tDumpFile;
    if (tDumpFile.Open(szDumpPath, 4, 0).nCode == 0)
    {
        unsigned int nWritten;
        tDumpFile.Write(pDump, nDumpSize, &nWritten);
        tDumpFile.Close();
    }
    unsigned int nJsonSize = 0;
    CHECK_1409EC200(pApi->pfnGenerateJson(pDecoder, 0xFFF, 0, (Lookup_1409EC200)sub_00000001409EC900, (Lookup_1409EC200)sub_00000001409EC970, (Lookup_1409EC200)sub_00000001409ECA30, (Lookup_1409EC200)sub_00000001409ECB30, this, &nJsonSize))
    Bytes_1409EC200 tJson(nJsonSize);
    CHECK_1409EC200(pApi->pfnGetJson(pDecoder, (unsigned int)tJson.size(), tJson.data()))
    char szJson[0x100];
    sub_0000000140B4CC80(szJson, sizeof(szJson), szDump, strlen(szDump), "json");
    char szJsonPath[0x30C];
    sub_0000000140B4CA00(szJsonPath, sizeof(szJsonPath), pApi->szFolder, szJson);
    File_1409EC200 tJsonFile;
    if (tJsonFile.Open(szJsonPath, 4, 0).nCode == 0)
    {
        unsigned int nWritten;
        tJsonFile.Write(tJson.data(), (unsigned int)tJson.size(), &nWritten);
        tJsonFile.Close();
    }
    CHECK_1409EC200(pApi->pfnDestroyDecoder(pDecoder))
}
