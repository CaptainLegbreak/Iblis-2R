#include <string.h>

extern "C" __declspec(dllimport) int __stdcall ioctlsocket(unsigned long long nSocket, long nCommand, unsigned long* pArgument);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B44310
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B44310(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B44310(char* szMessage, unsigned long long nSize, const SystemError_140B44310& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B44310(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B44310(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B44310(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B44310(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct AllocatorHooks_140B44310
{
    void* pVtbl;                        // 0x00
    void* (*pfAlloc)(void* pContext, void* pUnknown, unsigned long long nSize, unsigned long long nAlignment, bool bThrow, const char* szFile, int nLine);   // 0x08
    void* pContext;                     // 0x10
};
AllocatorHooks_140B44310* sub_0000000140B2F040();   // 0x0000000140B2F040
// iblis: differs the definition names its own type for the same three fields

// What is known of one socket curl uses.
struct CurlSocket_140B44310
{
    unsigned long long nSocket;         // 0x00
    void* pEasy;                        // 0x08
    int nWhat;                          // 0x10
};

struct SocketArray_140B44310
{
    void* pAllocator;                   // 0x00
    CurlSocket_140B44310** ppData;      // 0x08
    unsigned int nCount;                // 0x10
    unsigned int nCapacity;             // 0x14

    void Push(CurlSocket_140B44310* p);
};
void sub_0000000140B1BA90(SocketArray_140B44310* pArray, unsigned int nMinCapacity);   // 0x0000000140B1BA90
// iblis: differs the definition names its own type for the same array

inline void SocketArray_140B44310::Push(CurlSocket_140B44310* p)
{
    if (nCount == nCapacity)
        sub_0000000140B1BA90(this, nCount + 1);
    ppData[nCount] = p;
    ++nCount;
}

struct SocketHash_140B44310
{
    void* a00[5];
};
struct SocketEntry_140B44310
{
    char pad_0000[0x38];
    void* pAssigned;                    // 0x38
};
SocketEntry_140B44310* sub_0000000140B764E0(SocketHash_140B44310* pTable, long long nKey);   // 0x0000000140B764E0
// iblis: differs the definition names its own types for the table and returns a void pointer
const char* sub_0000000140B7AD60(int nCode);   // 0x0000000140B7AD60

struct CurlMulti_140B44310
{
    char pad_0000[0xB8];
    SocketHash_140B44310 tSockets;      // 0xB8
    char pad_00E0[0xAA];
    bool bInCallback;                   // 0x18A
};

// Attaches our record to the socket inside curl.
inline int MultiAssign_140B44310(CurlMulti_140B44310* pMulti, unsigned long long nSocket, void* pAssigned)
{
    if (pMulti->bInCallback)
        return 8;
    SocketEntry_140B44310* pEntry = sub_0000000140B764E0(&pMulti->tSockets, nSocket);
    if (!pEntry)
        return 5;
    pEntry->pAssigned = pAssigned;
    return 0;
}

struct Downloader_140B44310
{
    char pad_0000[0x10];
    CurlMulti_140B44310* pMulti;        // 0x10
    char pad_0018[8];
    SocketArray_140B44310 tActive;      // 0x20
    SocketArray_140B44310 tFree;        // 0x38
};

inline CurlSocket_140B44310* NewSocket_140B44310(Downloader_140B44310* pThis)
{
    CurlSocket_140B44310* pSocket;
    if (pThis->tFree.nCount != 0)
    {
        pSocket = pThis->tFree.ppData[pThis->tFree.nCount - 1];
        --pThis->tFree.nCount;
    }
    else
    {
        AllocatorHooks_140B44310* pHooks = sub_0000000140B2F040();
        pSocket = (CurlSocket_140B44310*)pHooks->pfAlloc(pHooks->pContext, nullptr, sizeof(CurlSocket_140B44310), 8, false, "", 0);
        *(unsigned long long*)&pSocket->nWhat = 0;
        pSocket->nSocket = (unsigned long long)-1;
        pSocket->pEasy = nullptr;
    }
    pThis->tActive.Push(pSocket);
    return pSocket;
}

inline void FreeSocket_140B44310(Downloader_140B44310* pThis, CurlSocket_140B44310* pSocket)
{
    for (unsigned int i = 0; i < pThis->tActive.nCount; ++i)
    {
        if (pThis->tActive.ppData[i] == pSocket)
        {
            if (i < pThis->tActive.nCount - 1)
                pThis->tActive.ppData[i] = *(pThis->tActive.ppData + pThis->tActive.nCount - 1);
            --pThis->tActive.nCount;
            break;
        }
    }
    pSocket->nSocket = (unsigned long long)-1;
    pThis->tFree.Push(pSocket);
}

// curl's socket callback: remembers what curl waits for on each socket.
// 0x0000000140B44310
int sub_0000000140B44310(void* pEasy, unsigned long long nSocket, int nWhat, Downloader_140B44310* pThis, CurlSocket_140B44310* pSocket)
{
    if (nWhat == 4 && pSocket)
    {
        FreeSocket_140B44310(pThis, pSocket);
        return 0;
    }
    if (!pSocket)
        pSocket = NewSocket_140B44310(pThis);
    if (pSocket->nSocket == (unsigned long long)-1)
    {
        pSocket->nSocket = nSocket;
        unsigned long nNonBlocking = 1;
        if (ioctlsocket(nSocket, 0x8004667E, &nNonBlocking) == -1)
        {
            const SystemError_140B44310 tError = { (unsigned int)WSAGetLastError() };
            char szMessage[0x100];
            ErrorText_140B44310(szMessage, sizeof(szMessage), tError);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to set socket non-blocking mode. Error(%d): %s", tError.nCode, szMessage);
        }
        const int nCode = MultiAssign_140B44310(pThis->pMulti, nSocket, pSocket);
        if (nCode != 0)
            sub_0000000140BD1C10("tact", 4, "<>", 0, "curl_multi_socket_action failed to update socket. Error(%d): %s", nCode, sub_0000000140B7AD60(nCode));
    }
    pSocket->pEasy = pEasy;
    pSocket->nWhat = nWhat;
    return 0;
}
