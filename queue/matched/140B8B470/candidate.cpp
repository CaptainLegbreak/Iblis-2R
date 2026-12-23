typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

// A binary blob; a copied blob keeps its bytes right after the header.
struct Blob_140B8B470
{
    void* pData;                  // 0x00
    unsigned long long nLength;   // 0x08
    unsigned int nFlags;          // 0x10
};

// The connection's primary TLS settings.
struct PrimaryTlsConfig_140B8B470
{
    int nVersion;                 // 0x00
    int nVersionMax;              // 0x04
    char* szCaPath;               // 0x08
    char* szCaFile;               // 0x10
    char* szIssuerCert;           // 0x18
    char* szClientCert;           // 0x20
    char* szCipherList;           // 0x28
    char* szCipherList13;         // 0x30
    char* szPinnedKey;            // 0x38
    char* szCurves;               // 0x40
    Blob_140B8B470* pCertBlob;    // 0x48
    char* szCaInfoBlobName;       // 0x50
    unsigned char bVerifyPeer;    // 0x58
    unsigned char bVerifyHost;    // 0x59
    unsigned char bVerifyStatus;  // 0x5A
    unsigned char bSessionId;     // 0x5B
};

#define CLONE_STRING(var)                                       \
    do                                                          \
    {                                                           \
        if (pSource->var)                                       \
        {                                                       \
            pDest->var = gpfn_0000000141997938(pSource->var);   \
            if (!pDest->var)                                    \
                return false;                                   \
        }                                                       \
        else                                                    \
            pDest->var = nullptr;                               \
    } while (0)

// Copies a blob into one allocation; false when out of memory.
static bool DuplicateBlob(Blob_140B8B470** ppDest, Blob_140B8B470* pSource)
{
    if (pSource)
    {
        Blob_140B8B470* pCopy = (Blob_140B8B470*)gpfn_0000000141998558(sizeof(Blob_140B8B470) + pSource->nLength);
        if (!pCopy)
            return false;
        pCopy->nLength = pSource->nLength;
        pCopy->pData = (char*)pCopy + sizeof(Blob_140B8B470);
        pCopy->nFlags = 1;
        memcpy(pCopy->pData, pSource->pData, pSource->nLength);
        *ppDest = pCopy;
    }
    return true;
}

// Copies the primary TLS settings, duplicating every string and the certificate blob; false when out of memory.
// 0x0000000140B8B470
bool sub_0000000140B8B470(PrimaryTlsConfig_140B8B470* pSource, PrimaryTlsConfig_140B8B470* pDest)
{
    pDest->nVersion = pSource->nVersion;
    pDest->nVersionMax = pSource->nVersionMax;
    pDest->bVerifyPeer = pSource->bVerifyPeer;
    pDest->bVerifyHost = pSource->bVerifyHost;
    pDest->bVerifyStatus = pSource->bVerifyStatus;
    pDest->bSessionId = pSource->bSessionId;

    if (!DuplicateBlob(&pDest->pCertBlob, pSource->pCertBlob))
        return false;
    CLONE_STRING(szCaPath);
    CLONE_STRING(szCaFile);
    CLONE_STRING(szIssuerCert);
    CLONE_STRING(szClientCert);
    CLONE_STRING(szCipherList);
    CLONE_STRING(szCipherList13);
    CLONE_STRING(szPinnedKey);
    CLONE_STRING(szCurves);
    CLONE_STRING(szCaInfoBlobName);
    return true;
}
