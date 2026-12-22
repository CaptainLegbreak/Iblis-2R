#include <string.h>

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B73900
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B73900(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B73900(char* szMessage, unsigned long long nSize, const SystemError_140B73900& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B73900(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B73900(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B73900(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B73900(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

// The library's result code for a system error.
inline int ResultFromError_140B73900(const SystemError_140B73900& tError)
{
    switch (tError.nCode)
    {
    case 0:
        return 0;
    case 5:
        return 20;
    case 112:
        return 7;
    default:
        return 8;
    }
}

// Owns a file handle.
struct File_140B73900
{
    void* hFile;

    File_140B73900() : hFile((void*)-1) {}
    ~File_140B73900() { Close(); }
    void Close()
    {
        if (hFile != (void*)-1)
            CloseHandle(hFile);
    }
    void Take(File_140B73900& o)
    {
        Close();
        hFile = o.hFile;
        o.hFile = (void*)-1;
    }
};

struct MappedRegion_140B73900;
unsigned long sub_0000000140BC6340(const char* szPath);   // 0x0000000140BC6340
bool sub_0000000140BC6280(const char* szPath);   // 0x0000000140BC6280
SystemError_140B73900 sub_0000000140BC66E0(void* pFile, const char* szPath, int nMode, int nFlags);   // 0x0000000140BC66E0
// iblis: differs the error type is this unit's copy of the same struct
SystemError_140B73900 sub_0000000140BC68B0(File_140B73900* pFile, unsigned long long nSize);   // 0x0000000140BC68B0
SystemError_140B73900 sub_0000000140BD02D0(MappedRegion_140B73900* pRegion, File_140B73900* pFile);   // 0x0000000140BD02D0
// iblis: differs its definition returns the error code as an int and has two more parameters that nobody sets

// Opens the control file of the shared memory, makes a new one large enough, and maps it.
// 0x0000000140B73900
int sub_0000000140B73900(const char* szPath, unsigned int nSize, MappedRegion_140B73900* pRegion, bool* pCreated)
{
    sub_0000000140BC6340(szPath);
    *pCreated = !sub_0000000140BC6280(szPath);
    File_140B73900 tFile;
    SystemError_140B73900 tError = sub_0000000140BC66E0(&tFile, szPath, 1, 0);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B73900(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to open shmem control file '%s'. Error (%u): %s", szPath, tError.nCode, szMessage);
        return ResultFromError_140B73900(tError);
    }
    if (*pCreated)
    {
        tError = sub_0000000140BC68B0(&tFile, nSize);
        if (tError.nCode != 0)
        {
            char szMessage[0x100];
            ErrorText_140B73900(szMessage, sizeof(szMessage), tError);
            sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to resize shmem control file '%s'. Error (%u): %s", szPath, tError.nCode, szMessage);
            return ResultFromError_140B73900(tError);
        }
    }
    tError = sub_0000000140BD02D0(pRegion, &tFile);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B73900(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to map shmem control file '%s'. Error (%u): %s", szPath, tError.nCode, szMessage);
        return ResultFromError_140B73900(tError);
    }
    return 0;
}
