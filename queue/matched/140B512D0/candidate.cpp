#include <string.h>

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* pBuffer, unsigned int nBytesToWrite, unsigned int* pBytesWritten, void* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B512D0
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B512D0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B512D0(char* szMessage, unsigned long long nSize, const SystemError_140B512D0& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B512D0(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B512D0(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B512D0(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B512D0(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

extern const int g_000000014165C98C;   // 0x000000014165C98C
// iblis: differs the error code is a small struct: only that keeps it in the image's registers

unsigned int sub_0000000140B3EDF0(char* szOut, const char* szFolder, const void* pKey);   // 0x0000000140B3EDF0
SystemError_140B512D0 sub_0000000140BC7800(const char* szPath, bool bCreateParents);   // 0x0000000140BC7800
// iblis: differs this unit's own types for the same values
__declspec(noalias) SystemError_140B512D0 sub_0000000140BC66E0(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140BC66E0
// iblis: differs this unit's own types for the same values

// An open file, closed at the end of its scope.
struct File_140B512D0
{
    void* hFile;

    File_140B512D0(void* hOpened) : hFile(hOpened) {}
    ~File_140B512D0()
    {
        if (hFile != (void*)-1)
            CloseHandle(hFile);
    }

    // Writes on from the present position. The number of bytes written comes back through pWritten.
    SystemError_140B512D0 Write(const void* pData, unsigned int nSize, unsigned int* pWritten) const
    {
        unsigned int nWritten;
        if (!WriteFile(hFile, pData, nSize, &nWritten, nullptr))
        {
            *pWritten = 0;
            const SystemError_140B512D0 tError = { GetLastError() };
            return tError;
        }
        *pWritten = nWritten;
        return (*(const SystemError_140B512D0*)&g_000000014165C98C);
    }
};

inline bool IsSlash_140B512D0(char c)
{
    return c == '/' || c == '\\';
}

// The last separator of a path, or null.
inline const char* LastSlash_140B512D0(const char* szPath)
{
    const char* pLast = nullptr;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
            pLast = szPath;
    }
    return pLast;
}

// Copies the text up to pEnd, as far as it fits, and terminates it.
template <unsigned long long N> inline void CopyRange_140B512D0(char (&szOut)[N], const char* pText, const char* pEnd)
{
    const char* p = pText;
    while (p < pEnd && *p)
        ++p;
    unsigned long long nLength = p - pText;
    nLength = nLength < N - 1 ? nLength : N - 1;
    memcpy(szOut, pText, nLength);
    szOut[nLength] = 0;
}

// The folder a path is in; empty when it has none.
template <unsigned long long N> inline void Folder_140B512D0(char (&szOut)[N], const char* szPath)
{
    const char* pLast = LastSlash_140B512D0(szPath);
    if (pLast)
        CopyRange_140B512D0(szOut, szPath, pLast);
    else
        szOut[0] = 0;
}

// Writes a CDN config file under its key's name; the result is the library's error code.
// 0x0000000140B512D0
unsigned char sub_0000000140B512D0(const char* szFolder, const void* pData, unsigned int nSize, const void* pKey)
{
    char szPath[0x30C];
    if (sub_0000000140B3EDF0(szPath, szFolder, pKey) >= sizeof(szPath))
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Path too long to write CDN config: %s", szFolder);
        return 3;
    }
    char szConfigFolder[0x30C];
    Folder_140B512D0(szConfigFolder, szPath);
    const SystemError_140B512D0 tMade = sub_0000000140BC7800(szConfigFolder, true);
    if (tMade.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B512D0(szMessage, sizeof(szMessage), tMade);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to create config dir: %s. Error (%u): %s", szConfigFolder, tMade.nCode, szMessage);
    }
    else
    {
        void* hOpened = (void*)-1;
        const SystemError_140B512D0 tOpened = sub_0000000140BC66E0(&hOpened, szPath, 4, 0);
        if (tOpened.nCode != 0)
        {
            char szMessage[0x100];
            ErrorText_140B512D0(szMessage, sizeof(szMessage), tOpened);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to open config file: %s. Error (%u): %s", szPath, tOpened.nCode, szMessage);
            if (hOpened != (void*)-1)
                CloseHandle(hOpened);
        }
        else
        {
            File_140B512D0 tFile(hOpened);
            unsigned int nWritten;
            const SystemError_140B512D0 tError = tFile.Write(pData, nSize, &nWritten);
            if (tError.nCode == 0 && nWritten == nSize)
                return 0;
            char szMessage[0x100];
            ErrorText_140B512D0(szMessage, sizeof(szMessage), tError);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to write config file: %s. Error (%u): %s", szPath, tError.nCode, szMessage);
        }
    }
    return 1;
}
