#include <string.h>

extern "C" __declspec(dllimport) int __stdcall closesocket(unsigned long long nSocket);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B5A440
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B5A440(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B5A440(char* szMessage, unsigned long long nSize, const SystemError_140B5A440& tError)
{
    if (tError.nCode == 0)
        CopyLiteral_140B5A440(szMessage, "Success");
    else if (tError.nCode == 122)
        CopyLiteral_140B5A440(szMessage, "Result too large");
    else if (tError.nCode == 87)
        CopyLiteral_140B5A440(szMessage, "Invalid argument");
    else if (tError.nCode == 1)
        CopyLiteral_140B5A440(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct CloseSocketGuard_140B5A440
{
    int* pResult;                       // 0x00
    unsigned long long* pSocket;        // 0x08
    bool bActive;                       // 0x10
};

// Closes the loopback socket when the guard is still active.
// 0x0000000140B5A440
void sub_0000000140B5A440(CloseSocketGuard_140B5A440* pThis)
{
    if (pThis->bActive)
    {
        *pThis->pResult = closesocket(*pThis->pSocket);
        if (*pThis->pResult != 0)
        {
            const SystemError_140B5A440 tError = { (unsigned int)WSAGetLastError() };
            char szMessage[0x100];
            ErrorText_140B5A440(szMessage, sizeof(szMessage), tError);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to close loopback socket. Error(%d): %s", tError.nCode, szMessage);
        }
    }
}
