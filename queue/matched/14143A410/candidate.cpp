extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

void sub_000000014143F280(void* pSsl, int nLevel, const char* szMessage);   // 0x000000014143F280
// iblis: differs this unit passes its own connection object; the logger's definition names only the fields that it reads

struct SecHandle_14143A410
{
    unsigned long long nLower;
    unsigned long long nUpper;
};
struct Transport_14143A410
{
    char pad00[0x20];
    unsigned long long nConsumed;           // 0x20
};
// Decrypted bytes not handed out yet.
struct Plaintext_14143A410
{
    bool bReady;                            // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nRead;               // 0x18
    unsigned long long nRecordSize;         // 0x20

    Plaintext_14143A410() : bReady(false), pData(nullptr), nSize(0), nRead(0), nRecordSize(0) {}
};
struct Schannel_14143A410
{
    char pad00[0x38];
    int nError;                             // 0x38
    char pad3C[0x50 - 0x3C];
    SecHandle_14143A410 hContext;           // 0x50
    char pad60[0x78 - 0x60];
    Plaintext_14143A410 tPlaintext;         // 0x78
};
bool sub_000000014143A550(Schannel_14143A410* pThis, Transport_14143A410* pTransport);   // 0x000000014143A550

// Reads decrypted bytes: decrypts the next record when none are waiting, then copies as many as fit. Returns whether
// any bytes were read or the transport moved on.
// 0x000000014143A410
bool sub_000000014143A410(Schannel_14143A410* pThis, Transport_14143A410* pTransport, void* pDest, unsigned long long* pnSize)
{
    unsigned long long nSize = *pnSize;
    *pnSize = 0;
    if (!pThis->hContext.nLower && !pThis->hContext.nUpper)
    {
        sub_000000014143F280(pThis, 1, "schannel context not initialized");
        return false;
    }
    if (pThis->nError != 0)
        return false;
    unsigned long long nConsumed = pTransport->nConsumed;
    if (!sub_000000014143A550(pThis, pTransport))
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
        pThis->tPlaintext = Plaintext_14143A410();
    }
    return true;
}
