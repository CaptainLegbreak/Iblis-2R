extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

void sub_00000001413B03F0(void* pSsl, int nLevel, const char* szMessage);   // 0x00000001413B03F0
// iblis: differs this unit passes its own connection object; the logger's definition names only the fields that it reads

struct SecHandle_1413AB5E0
{
    unsigned long long nLower;
    unsigned long long nUpper;
};
struct Transport_1413AB5E0
{
    char pad00[0x20];
    unsigned long long nConsumed;           // 0x20
};
// Decrypted bytes not handed out yet.
struct Plaintext_1413AB5E0
{
    bool bReady;                            // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nRead;               // 0x18
    unsigned long long nRecordSize;         // 0x20

    Plaintext_1413AB5E0() : bReady(false), pData(nullptr), nSize(0), nRead(0), nRecordSize(0) {}
};
struct Schannel_1413AB5E0
{
    char pad00[0x38];
    int nError;                             // 0x38
    char pad3C[0x50 - 0x3C];
    SecHandle_1413AB5E0 hContext;           // 0x50
    char pad60[0x78 - 0x60];
    Plaintext_1413AB5E0 tPlaintext;         // 0x78
};
bool sub_00000001413AB720(Schannel_1413AB5E0* pThis, Transport_1413AB5E0* pTransport);   // 0x00000001413AB720

// Reads decrypted bytes: decrypts the next record when none are waiting, then copies as many as fit. Returns whether
// any bytes were read or the transport moved on.
// 0x00000001413AB5E0
bool sub_00000001413AB5E0(Schannel_1413AB5E0* pThis, Transport_1413AB5E0* pTransport, void* pDest, unsigned long long* pnSize)
{
    unsigned long long nSize = *pnSize;
    *pnSize = 0;
    if (!pThis->hContext.nLower && !pThis->hContext.nUpper)
    {
        sub_00000001413B03F0(pThis, 1, "schannel context not initialized");
        return false;
    }
    if (pThis->nError != 0)
        return false;
    unsigned long long nConsumed = pTransport->nConsumed;
    if (!sub_00000001413AB720(pThis, pTransport))
        return pTransport->nConsumed != nConsumed;
    unsigned long long nLeft = pThis->tPlaintext.nSize - pThis->tPlaintext.nRead;
    nSize = nLeft < nSize ? nLeft : nSize;
    if (!nSize)
        return false;
    memcpy(pDest, pThis->tPlaintext.pData + pThis->tPlaintext.nRead, nSize);
    *pnSize = nSize;
    unsigned long long nRead = pThis->tPlaintext.nRead + nSize;
    pThis->tPlaintext.nRead = nRead;
    if (nRead >= pThis->tPlaintext.nSize)
    {
        pTransport->nConsumed += pThis->tPlaintext.nRecordSize;
        pThis->tPlaintext = Plaintext_1413AB5E0();
    }
    return true;
}
