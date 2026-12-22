// Sends application data on the TLS stream: as much of it as fits in the output buffer (header, data and trailer
// within the maximum record size) is copied in, sealed in place by the security package, and appended.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct SecHandle_14143A750
{
    unsigned long long nLower;
    unsigned long long nUpper;
};
struct SecBuffer_14143A750
{
    unsigned long nSize;                    // 0x00
    unsigned long nType;                    // 0x04
    void* pData;                            // 0x08
};
struct SecBufferDesc_14143A750
{
    unsigned long nVersion;                 // 0x00
    unsigned long nBuffers;                 // 0x04
    SecBuffer_14143A750* pBuffers;                  // 0x08
};
struct SecurityFunctionTable_14143A280
{
    char aPad00[0xC8];
    long (*pfnSealMessage)(SecHandle_14143A750* phContext, unsigned long nQop, SecBufferDesc_14143A750* pMessage, unsigned long nSequence);   // 0xC8
};
struct SchannelApi_14143A280
{
    void* p00;
    SecurityFunctionTable_14143A280* pTable;        // 0x08
};
SchannelApi_14143A280* sub_000000014143CEE0();   // 0x000000014143CEE0
// iblis: differs its own function names only the fields that it fills
void sub_000000014143F280(void* pSsl, int nLevel, const char* szMessage);   // 0x000000014143F280
// iblis: differs its own function knows the object only by what it reads

struct Buffers_14143A750
{
    char pad00[0x10];
    char* pOut;                             // 0x10
    unsigned long long nOutCapacity;        // 0x18
    void* p20;                              // 0x20
    unsigned long long nOut;                // 0x28
};
struct Context_14143A750
{
    char pad00[0x38];
    int nState;                             // 0x38
    bool bSentHello;                        // 0x3C
    SecHandle_14143A750 hCredential;                // 0x40
    SecHandle_14143A750 hContext;                   // 0x50
    unsigned long aStreamSizes[5];          // 0x60  header, trailer, maximum message, buffers, block size

    bool sub_000000014143A280(Buffers_14143A750& tBuffers, const void* pData, unsigned long long* pnSize);
};

// 0x000000014143A280
bool Context_14143A750::sub_000000014143A280(Buffers_14143A750& tBuffers, const void* pData, unsigned long long* pnSize)
{
    unsigned long long nFree = tBuffers.nOutCapacity - tBuffers.nOut;
    unsigned long long nOverhead = aStreamSizes[1] + aStreamSizes[0];
    unsigned long long nRoom;
    if (nFree <= nOverhead)
        nRoom = 0;
    else
    {
        nRoom = nFree - nOverhead;
        if (aStreamSizes[2] < nRoom)
            nRoom = aStreamSizes[2];
    }
    unsigned long long nSize = *pnSize;
    *pnSize = 0;
    nSize = nRoom < nSize ? nRoom : nSize;
    if (!hContext.nLower && !hContext.nUpper)
    {
        sub_000000014143F280(this, 1, "schannel context not initialized");
        return false;
    }
    if (nState || !nSize)
        return false;
    char* pRecord = tBuffers.pOut + tBuffers.nOut;
    char* pText = pRecord + aStreamSizes[0];
    memcpy(pText, pData, nSize);
    SecBuffer_14143A750 aBuffers[4];
    aBuffers[0].nSize = aStreamSizes[0];
    aBuffers[2].pData = pText + nSize;
    aBuffers[2].nSize = aStreamSizes[1];
    SecBufferDesc_14143A750 tDesc;
    tDesc.pBuffers = aBuffers;
    aBuffers[0].pData = pRecord;
    aBuffers[0].nType = 7;
    aBuffers[1].pData = pText;
    aBuffers[1].nSize = (unsigned long)nSize;
    aBuffers[1].nType = 1;
    aBuffers[2].nType = 6;
    aBuffers[3].nType = 0;
    tDesc.nVersion = 0;
    tDesc.nBuffers = 4;
    if (sub_000000014143CEE0()->pTable->pfnSealMessage(&hContext, 0, &tDesc, 0) < 0)
    {
        sub_000000014143F280(this, 1, "schannel \x65ncrypt message failed");
        return false;
    }
    tBuffers.nOut += aBuffers[2].nSize + aBuffers[1].nSize + aBuffers[0].nSize;
    *pnSize = nSize;
    return true;
}
