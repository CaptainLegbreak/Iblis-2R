#include <cstring>
#include <algorithm>
// Encrypts as much of a text as fits into the free part of the output buffer, and says how much that was. Returns
// false, with a count of 0, when nothing fits or the connection can't encrypt.

struct SecBuffer_1413AB450
{
    unsigned int nSize;                     // 0x00
    int nType;                              // 0x04
    void* pData;                            // 0x08
};

struct SecBufferDesc_1413AB450
{
    unsigned int nVersion;                  // 0x00
    unsigned int nBuffers;                  // 0x04
    SecBuffer_1413AB450* pBuffers;          // 0x08
};

struct SecHandle_1413AB450
{
    unsigned long long nLower;              // 0x00
    unsigned long long nUpper;              // 0x08
};

struct SecurityApi_1413AB450
{
    void* _apfn0x00[25];
    long (*pfnEncryptMessage)(SecHandle_1413AB450* pContext, unsigned int nQuality, SecBufferDesc_1413AB450* pMessage, unsigned int nSequence);   // 0xC8
};

struct Library_1413AE050
{
    void* hModule;                          // 0x00
    SecurityApi_1413AB450* pTable;            // 0x08
};

struct Filter_1413B03F0
{
    char _unk0x00[0x38];
    int nState;                             // 0x38
    char _unk0x3C[0x14];
    SecHandle_1413AB450 tContext;           // 0x50
    unsigned int nHeaderSize;               // 0x60
    unsigned int nTrailerSize;              // 0x64
    unsigned int nMaximumMessage;           // 0x68
};

struct Buffer_1413AB450
{
    char _unk0x00[0x10];
    char* pData;                            // 0x10
    unsigned long long nCapacity;           // 0x18
    char _unk0x20[0x8];
    unsigned long long nUsed;               // 0x28
};

Library_1413AE050* sub_00000001413AE050();   // 0x00000001413AE050
void sub_00000001413B03F0(Filter_1413B03F0* pThis, int nLevel, const char* szText);   // 0x00000001413B03F0

inline bool HasContext(const Filter_1413B03F0* pFilter)
{
    return pFilter->tContext.nLower || pFilter->tContext.nUpper;
}

inline unsigned long long GetMessageRoom(const Filter_1413B03F0* pFilter, unsigned long long nFree)
{
    const unsigned long long nOverhead = pFilter->nHeaderSize + pFilter->nTrailerSize;
    if (nFree <= nOverhead)
        return 0;
    return std::min<unsigned long long>(nFree - nOverhead, pFilter->nMaximumMessage);
}

inline bool Encrypt(Filter_1413B03F0* pFilter, const void* pText, unsigned long long nSize, char* pOut, unsigned long long* pUsed)
{
    char* pHeader = pOut + *pUsed;
    char* pMessage = pHeader + pFilter->nHeaderSize;
    memcpy(pMessage, pText, nSize);
    SecBuffer_1413AB450 aBuffers[4];
    aBuffers[0].pData = pHeader;
    aBuffers[0].nSize = pFilter->nHeaderSize;
    aBuffers[0].nType = 7;
    aBuffers[1].pData = pMessage;
    aBuffers[1].nSize = (unsigned int)nSize;
    aBuffers[1].nType = 1;
    aBuffers[2].pData = pMessage + nSize;
    aBuffers[2].nSize = pFilter->nTrailerSize;
    aBuffers[2].nType = 6;
    aBuffers[3].nType = 0;
    SecBufferDesc_1413AB450 tMessage;
    tMessage.nVersion = 0;
    tMessage.nBuffers = 4;
    tMessage.pBuffers = aBuffers;
    if (sub_00000001413AE050()->pTable->pfnEncryptMessage(&pFilter->tContext, 0, &tMessage, 0) < 0)
    {
        sub_00000001413B03F0(pFilter, 1, "schannel encrypt message failed");
        return false;
    }
    *pUsed += aBuffers[0].nSize + aBuffers[1].nSize + aBuffers[2].nSize;
    return true;
}

// 0x00000001413AB450
bool sub_00000001413AB450(Filter_1413B03F0* pFilter, Buffer_1413AB450* pOut, const void* pText, unsigned long long* pSize)
{
    const unsigned long long nSize = std::min<unsigned long long>(*pSize, GetMessageRoom(pFilter, pOut->nCapacity - pOut->nUsed));
    *pSize = 0;
    if (!HasContext(pFilter))
    {
        sub_00000001413B03F0(pFilter, 1, "schannel context not initialized");
        return false;
    }
    if (pFilter->nState != 0)
        return false;
    if (!nSize)
        return false;
    if (!Encrypt(pFilter, pText, nSize, pOut->pData, &pOut->nUsed))
        return false;
    *pSize = nSize;
    return true;
}
