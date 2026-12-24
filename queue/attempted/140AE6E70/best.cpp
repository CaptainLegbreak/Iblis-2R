// iblis: std:c++17
#include <atomic>
#include <string.h>

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140B543B0

// An operating-system error code.
struct SystemError_140AE6E70
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140AE6E70(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140AE6E70(char* szMessage, unsigned long long nSize, const SystemError_140AE6E70& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140AE6E70(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140AE6E70(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140AE6E70(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140AE6E70(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140B543B0(szMessage, nSize, tError.nCode);
}

struct Overlapped_140AE6E70
{
    unsigned long long nInternal;
    unsigned long long nInternalHigh;
    unsigned int nOffset;
    unsigned int nOffsetHigh;
    void* hEvent;
};
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned int nBytesToRead, unsigned int* pBytesRead, Overlapped_140AE6E70* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

extern const SystemError_140AE6E70 g_000000014157AB8C;   // 0x000000014157AB8C
// iblis: differs the error code is a small struct: only that keeps it in ebx beside the bytes read

struct File_140AE6E70
{
    void* hFile;

    // Reads at an offset; reading past the end isn't an error. The number of bytes read comes back through pRead.
    SystemError_140AE6E70 ReadAt(unsigned long long nOffset, void* pData, unsigned int nSize, unsigned int* pRead) const
    {
        unsigned int nRead;
        Overlapped_140AE6E70 tOverlapped = {};
        tOverlapped.nOffset = (unsigned int)nOffset;
        tOverlapped.nOffsetHigh = (unsigned int)(nOffset >> 32);
        if (!ReadFile(hFile, pData, nSize, &nRead, &tOverlapped) && GetLastError() != 38)
        {
            *pRead = 0;
            const SystemError_140AE6E70 tError = { GetLastError() };
            return tError;
        }
        *pRead = nRead;
        return g_000000014157AB8C;
    }
};

struct Container_140AE6E70
{
    virtual void Slot0();
    virtual void Delete();
    std::atomic<int> nRefs;             // 0x08
    char pad_000C[0x24];
    File_140AE6E70 tFile;               // 0x30
};

// A counted reference to a container.
struct ContainerRef_140AE6E70
{
    Container_140AE6E70* p;

    ContainerRef_140AE6E70(const ContainerRef_140AE6E70& o) : p(o.p)
    {
        if (p)
            ++p->nRefs;
    }
    ~ContainerRef_140AE6E70()
    {
        if (p && p->nRefs-- == 1)
            p->Delete();
    }
};

struct DirectReader_140AE6E70
{
    char pad_0000[0x0C];
    unsigned int nAlignment;            // 0x0C
    char pad_0010[0x20];
    std::atomic<bool> bFailed;          // 0x30
};

struct Storage_140AE6E70
{
    char pad_0000[0x30];
    DirectReader_140AE6E70* pDirect;    // 0x30
};

bool sub_0000000140AE9270(Storage_140AE6E70* pThis, ContainerRef_140AE6E70 tContainer, void* pBuffer, unsigned long long nOffset, unsigned int nSize, bool* pUseFile, unsigned int* pRead);   // 0x0000000140AE9270

inline bool IsAligned_140AE6E70(const DirectReader_140AE6E70* pDirect, unsigned long long nOffset, unsigned int nSize)
{
    const unsigned int nAlignment = pDirect->nAlignment;
    return (nOffset & ~((unsigned long long)nAlignment - 1)) == nOffset && (nSize & (0 - nAlignment)) == nSize;
}

// Reads a piece of a container archive: through the direct reader when there is one and the piece isn't aligned already, else
// straight from the file.
// 0x0000000140AE6E70
int sub_0000000140AE6E70(Storage_140AE6E70* pThis, ContainerRef_140AE6E70 tContainer, unsigned long long nOffset, unsigned int nSize, void* pBuffer, unsigned int* pRead)
{
    if (pThis->pDirect && !pThis->pDirect->bFailed && !IsAligned_140AE6E70(pThis->pDirect, nOffset, nSize))
    {
        bool bUseFile;
        const bool bRead = sub_0000000140AE9270(pThis, tContainer, pBuffer, nOffset, nSize, &bUseFile, pRead);
        if (!bUseFile)
            return bRead ? 0 : 8;
    }
    const SystemError_140AE6E70 tError = tContainer.p->tFile.ReadAt(nOffset, pBuffer, nSize, pRead);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140AE6E70(szMessage, sizeof(szMessage), tError);
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to read %u bytes from container archive at offset %llu. Error (%u): %s", nSize, nOffset, tError.nCode, szMessage);
        return 8;
    }
    return 0;
}
