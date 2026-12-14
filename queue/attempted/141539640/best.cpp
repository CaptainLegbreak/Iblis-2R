// 0x0000000141539640  reads the signing time (szOID_RSA_signingTime) from a signer's authenticated attributes
// into a FILETIME; returns FALSE when the attribute is absent or does not decode.

struct _CRYPTOAPI_BLOB_141539640
{
    unsigned long cbData;           // 0x00
    unsigned char* pbData;          // 0x08
};

struct _CRYPT_ATTRIBUTE_141539640
{
    char* pszObjId;                             // 0x00
    unsigned long cValue;                       // 0x08
    _CRYPTOAPI_BLOB_141539640* rgValue;         // 0x10
};

struct _CMSG_SIGNER_INFO_141539640
{
    char unk0x00[0x68];
    unsigned long cAuthAttr;                    // 0x68  AuthAttrs.cAttr
    _CRYPT_ATTRIBUTE_141539640* rgAuthAttr;     // 0x70  AuthAttrs.rgAttr
};

struct _FILETIME;

extern "C" __declspec(dllimport) int __stdcall lstrcmpA(const char* lpString1, const char* lpString2);

typedef int (*CryptDecodeObjectEx_141539640)(unsigned long dwCertEncodingType, const char* lpszStructType,
    const unsigned char* pbEncoded, unsigned long cbEncoded, unsigned long dwFlags, void* pDecodePara,
    void* pvStructInfo, unsigned long* pcbStructInfo);
extern CryptDecodeObjectEx_141539640 g_0000000141D3ACE8;   // 0x0000000141D3ACE8

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

// 0x0000000141539640
int sub_0000000141539640(_CMSG_SIGNER_INFO_141539640* pSignerInfo, _FILETIME* pTime)
{
    unsigned long cbTime = 8;
    unsigned long n;
    for (n = 0; n < pSignerInfo->cAuthAttr; n++)
    {
        if (lstrcmpA(pSignerInfo->rgAuthAttr[n].pszObjId, "1.2.840.113549.1.9.5") == 0)
            break;
    }
    if (n >= pSignerInfo->cAuthAttr)
        return 0;
    _CRYPTOAPI_BLOB_141539640* pValue = pSignerInfo->rgAuthAttr[n].rgValue;
    CryptDecodeObjectEx_141539640 pfnDecode = g_0000000141D3ACE8;
    g_00000001415DD258((void*)pfnDecode);
    return pfnDecode(0x10001, "1.2.840.113549.1.9.5", pValue->pbData, pValue->cbData, 0, 0, pTime, &cbTime);
}
