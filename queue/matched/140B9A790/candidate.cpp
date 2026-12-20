#include <stdio.h>
#include <string.h>

struct DynBuf_140B80660
{
    char* pBuffer;
    unsigned long long nLength;
    unsigned long long nAllocated;
    unsigned long long nTooBig;
};

struct CurlMulti
{
    char pad0[0x18A];
    bool bInCallback;
};

struct CurlHandler
{
    char pad0[0x84];
    unsigned int nFlags;
};

struct CurlEasy;

typedef long long(*CurlSendFunc)(CurlEasy* pData, int nSocket, const void* pBuffer, unsigned long long nLength, int* pError);

struct CurlConnection
{
    char pad0[0x144];
    int nProxyType;
    char pad148[0x1B8 - 0x148];
    int nHttpVersion;
    char pad1BC[0x1F0 - 0x1BC];
    unsigned long long hSockets[2];
    char pad200[0x228 - 0x200];
    CurlSendFunc pfnSend[2];
    char pad238[0x3E8 - 0x238];
    CurlHandler* pHandler;
};

typedef unsigned long long(*CurlReadFunc)(char* pBuffer, unsigned long long nSize, unsigned long long nCount, void* pUser);
typedef int(*CurlDebugFunc)(CurlEasy* pData, int nType, char* pText, unsigned long long nSize, void* pUser);

struct CurlHttp
{
    char pad0[0x8];
    long long nPostSize;
    const char* pPostData;
    char pad18[0x1E0 - 0x18];
    CurlReadFunc pfnBackupRead;
    void* pBackupReadUser;
    const char* pBackupPostData;
    long long nBackupPostSize;
    int nSending;
    char pad204[0x208 - 0x204];
    DynBuf_140B80660 tSendBuffer;
};

struct CurlEasy
{
    char pad0[0x18];
    CurlConnection* pConnection;
    char pad20[0xD8 - 0x20];
    CurlMulti* pMulti;
    CurlMulti* pMultiEasy;
    char padE8[0x108 - 0xE8];
    long long nWriteByteCount;
    char pad110[0x120 - 0x110];
    unsigned long long nPendingHeader;
    char pad128[0x1B8 - 0x128];
    CurlHttp* pHttp;
    char pad1C0[0x1D8 - 0x1C0];
    FILE* pErrorFile;
    void* pDebugUser;
    char pad1E8[0x288 - 0x1E8];
    CurlDebugFunc pfnDebug;
    char pad290[0x708 - 0x290];
    long long nUploadBufferSize;
    char pad710[0xAE1 - 0x710];
    bool bVerbose;
    char padAE2[0xB58 - 0xAE2];
    long long nUploaded;
    char padB60[0xD10 - 0xB60];
    char* pUploadBuffer;
    char padD18[0x1180 - 0xD18];
    CurlReadFunc pfnRead;
    void* pReadUser;
};

typedef void* (*CurlMallocFunc)(unsigned long long nSize);
typedef void(*CurlFreeFunc)(void* pMemory);

extern CurlMallocFunc gpfn_0000000141998558;   // 0x0000000141998558
extern CurlFreeFunc gpfn_0000000141997548;   // 0x0000000141997548

unsigned long long sub_0000000140B9A690(char* pBuffer, unsigned long long nSize, unsigned long long nCount, void* pUser);   // 0x0000000140B9A690

static __forceinline void CURL_SetInCallback(CurlEasy* pData, bool bValue)
{
    if (pData->pMultiEasy)
        pData->pMultiEasy->bInCallback = bValue;
    else if (pData->pMulti)
        pData->pMulti->bInCallback = bValue;
}

static __forceinline void CURL_Debug(CurlEasy* pData, int nType, char* pText, unsigned long long nSize)
{
    if (pData->bVerbose)
    {
        if (pData->pfnDebug)
        {
            CURL_SetInCallback(pData, true);
            pData->pfnDebug(pData, nType, pText, nSize, pData->pDebugUser);
            CURL_SetInCallback(pData, false);
        }
        else if (nType == 2)
        {
            fwrite("> ", 2, 1, pData->pErrorFile);
            fwrite(pText, nSize, 1, pData->pErrorFile);
        }
    }
}

static __forceinline void CURL_FreeDynBuf(DynBuf_140B80660* pBuffer)
{
    gpfn_0000000141997548(pBuffer->pBuffer);
    pBuffer->pBuffer = nullptr;
    pBuffer->nAllocated = 0;
    pBuffer->nLength = 0;
}

static __forceinline int CURL_GetUploadBuffer(CurlEasy* pData)
{
    if (!pData->pUploadBuffer)
    {
        pData->pUploadBuffer = (char*)gpfn_0000000141998558(pData->nUploadBufferSize);
        if (!pData->pUploadBuffer)
            return 0x1B;
    }
    return 0;
}

static __forceinline int CURL_Write(CurlEasy* pData, unsigned long long hSocket, const void* pBuffer, unsigned long long nLength, long long* pWritten, int& nResult)
{
    nResult = 0;
    CurlConnection* pConnection = pData->pConnection;
    int nSocket = (hSocket == pConnection->hSockets[1]);
    long long nWritten = pConnection->pfnSend[nSocket](pData, nSocket, pBuffer, nLength, &nResult);
    *pWritten = nWritten;
    if (nWritten >= 0)
        return 0;

    switch (nResult)
    {
    case 0:
        return 0x37;
    case 0x51:
        *pWritten = 0;
        return 0;
    default:
        return nResult;
    }
}

// The socket index is always 0 here, so its argument slot holds the write result.
// 0x0000000140B9A790
int sub_0000000140B9A790(DynBuf_140B80660* pIn, CurlEasy* pData, long long* pBytesWritten, long long nIncludedBodyBytes, int nSocketIndex)
{
    long long nAmount;
    CurlConnection* pConnection = pData->pConnection;
    CurlHttp* pHttp = pData->pHttp;
    unsigned long long hSocket = pConnection->hSockets[0];
    char* pBuffer = pIn->pBuffer;
    unsigned long long nSize = pIn->nLength;
    unsigned long long nHeaderSize = nSize - nIncludedBodyBytes;
    unsigned long long nSendSize;

    if (((pConnection->pHandler->nFlags & 1) || pConnection->nProxyType == 2) && pConnection->nHttpVersion != 20)
    {
        nSendSize = nSize < 0x4000 ? nSize : 0x4000;
        int nResult = CURL_GetUploadBuffer(pData);
        if (nResult)
        {
            CURL_FreeDynBuf(pIn);
            return nResult;
        }
        memcpy(pData->pUploadBuffer, pBuffer, nSendSize);
        pBuffer = pData->pUploadBuffer;
    }
    else
    {
        nSendSize = nSize;
    }

    int nResult = CURL_Write(pData, hSocket, pBuffer, nSendSize, &nAmount, nSocketIndex);
    if (!nResult)
    {
        unsigned long long nHeadLength = (unsigned long long)nAmount > nHeaderSize ? nHeaderSize : (unsigned long long)nAmount;
        unsigned long long nBodyLength = nAmount - nHeadLength;

        CURL_Debug(pData, 2, pBuffer, nHeadLength);
        if (nBodyLength)
            CURL_Debug(pData, 4, pBuffer + nHeadLength, nBodyLength);

        *pBytesWritten += (long)nAmount;

        if (pHttp)
        {
            pData->nWriteByteCount += nBodyLength;
            pData->nUploaded = pData->nWriteByteCount;

            if ((unsigned long long)nAmount != nSize)
            {
                nSize -= nAmount;
                pBuffer = pIn->pBuffer + nAmount;
                pHttp->pfnBackupRead = pData->pfnRead;
                pHttp->pBackupReadUser = pData->pReadUser;
                pHttp->pBackupPostData = pHttp->pPostData;
                pHttp->nBackupPostSize = pHttp->nPostSize;
                pData->pfnRead = sub_0000000140B9A690;
                pData->pReadUser = pData;
                pHttp->pPostData = pBuffer;
                pHttp->nPostSize = nSize;
                pData->nPendingHeader = nHeaderSize - nHeadLength;
                pHttp->tSendBuffer = *pIn;
                pHttp->nSending = 1;
                return 0;
            }
            pHttp->nSending = 2;
        }
        else if ((unsigned long long)nAmount != nSize)
        {
            return 0x37;
        }
    }

    CURL_FreeDynBuf(pIn);
    pData->nPendingHeader = 0;
    return nResult;
}
