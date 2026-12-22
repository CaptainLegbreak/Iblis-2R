#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B3E8B0
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B3E8B0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B3E8B0(char* szMessage, unsigned long long nSize, const SystemError_140B3E8B0& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B3E8B0(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B3E8B0(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B3E8B0(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B3E8B0(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct String_140B3E8B0
{
    unsigned char nFlags;               // 0x00, bit 0: the text is in the object
    char pad_0001[7];
    union
    {
        const char* pText;              // 0x08
        char aText[8];
    };

    const char* Text() const { return nFlags & 1 ? aText : pText; }
};

struct Worker_140B3E8B0;
struct Buffer_140B3E8B0
{
    const void* pData;                  // 0x00
    unsigned int nSize;                 // 0x08
};

struct ConfigWriter_140B3E8B0
{
    char pad_0000[0x10];
    Worker_140B3E8B0** ppWorker;        // 0x10
    char pad_0018[0x28];
    unsigned char nState;               // 0x40
    char pad_0041[7];
    String_140B3E8B0 tPath;             // 0x48
    char pad_0058[0x40];
    void* hFile;                        // 0x98
    char pad_00A0[8];
    Buffer_140B3E8B0 tData;             // 0xA8
    void* pRequest;                     // 0xB8
};

SystemError_140B3E8B0 sub_0000000140BC7800(const char* szPath, bool bCreateParents);   // 0x0000000140BC7800
// iblis: differs its definition names its own types for the same values
unsigned char sub_0000000140B74FB0(Worker_140B3E8B0* pWorker, void** phFile, const char* szPath, unsigned char nMode);   // 0x0000000140B74FB0
// iblis: differs its definition names its own types for the same values
void* sub_0000000140B753E0(Worker_140B3E8B0* pWorker, void** phFile, const void* pData, unsigned long long nOffset, unsigned int nSize, void (*pfDone)(), void* pContext);   // 0x0000000140B753E0
struct Object_140B3EBF0
{
    void Attach();   // 0x0000000140B3EBF0
};
union Callback_140B3E8B0
{
    void (Object_140B3EBF0::*pfMember)();
    void (*pfPlain)();
};
extern const char* const g_0000000141D1C7D0[];   // 0x0000000141D1C7D0

// The folder part of a path (up to its last slash), or nothing.
inline void FolderOf_140B3E8B0(char* szOut, unsigned long long nSize, const char* szPath)
{
    const char* pSlash = nullptr;
    for (const char* p = szPath; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            pSlash = p;
    }
    if (pSlash)
    {
        const char* p = szPath;
        while (p < pSlash && *p)
            ++p;
        const unsigned long long nLength = p - szPath;
        const unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
        memcpy(szOut, szPath, nCopy);
        szOut[nCopy] = 0;
    }
    else
        szOut[0] = 0;
}

inline void CopyText_140B3E8B0(char* szOut, unsigned long long nSize, const char* szText)
{
    const unsigned long long nLength = strlen(szText);
    const unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
    memcpy(szOut, szText, nCopy);
    szOut[nCopy] = 0;
}

inline unsigned char ResultFromWorker_140B3E8B0(unsigned char nResult)
{
    switch (nResult)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 5;
    case 3:
        return 2;
    case 4:
        return 7;
    default:
        return 1;
    }
}

// Writes a config that was just downloaded to its file, on the I/O worker; the result is the library's error code.
// 0x0000000140B3E8B0
unsigned char sub_0000000140B3E8B0(ConfigWriter_140B3E8B0* pThis)
{
    char szFolder[0x30C];
    FolderOf_140B3E8B0(szFolder, sizeof(szFolder), pThis->tPath.Text());
    const SystemError_140B3E8B0 tError = sub_0000000140BC7800(szFolder, true);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B3E8B0(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to create config directory %s. Error (%u): %s", szFolder, tError.nCode, szMessage);
        return 1;
    }
    const unsigned char nOpened = sub_0000000140B74FB0(*pThis->ppWorker, &pThis->hFile, pThis->tPath.Text(), 4);
    if (nOpened != 0)
    {
        char szMessage[0x100];
        CopyText_140B3E8B0(szMessage, sizeof(szMessage), g_0000000141D1C7D0[nOpened]);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to open config for writing. Error: %s", szMessage);
        return ResultFromWorker_140B3E8B0(nOpened);
    }
    pThis->nState = 4;
    pThis->pRequest = sub_0000000140B753E0(*pThis->ppWorker, &pThis->hFile, pThis->tData.pData, 0, pThis->tData.nSize, Callback_140B3E8B0{ &Object_140B3EBF0::Attach }.pfPlain, pThis);
    if (!pThis->pRequest)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to write the config that was just downloaded.");
        return 1;
    }
    return 0;
}
