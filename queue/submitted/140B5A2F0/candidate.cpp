#include <string.h>

extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pData, int nSize, int nFlags);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B5A2F0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// An operating-system error code.
struct SystemError_140B5A2F0
{
    int nCode;
};

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B5A2F0(char* szMessage, unsigned long long nSize, const SystemError_140B5A2F0& tError)
{
    if (tError.nCode == 0)
        CopyLiteral_140B5A2F0(szMessage, "Success");
    else if (tError.nCode == 122)
        CopyLiteral_140B5A2F0(szMessage, "Result too large");
    else if (tError.nCode == 87)
        CopyLiteral_140B5A2F0(szMessage, "Invalid argument");
    else if (tError.nCode == 1)
        CopyLiteral_140B5A2F0(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct Worker_140B5A2F0
{
    char pad_0000[0xE8];
    unsigned long long nWakeSocket;     // 0xE8
};

// Wakes the worker thread early by sending one byte to its socket.
// 0x0000000140B5A2F0
void sub_0000000140B5A2F0(Worker_140B5A2F0* pWorker)
{
    char nByte = 1;
    if (send(pWorker->nWakeSocket, &nByte, 1, 0) == -1)
    {
        const SystemError_140B5A2F0 tError = { WSAGetLastError() };
        char szMessage[0x100];
        ErrorText_140B5A2F0(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to preemptively wake worker thread.. Error(%d): %s", tError.nCode, szMessage);
    }
}
