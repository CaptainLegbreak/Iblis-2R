struct _CERT_CONTEXT;
extern "C" __declspec(dllimport) int __stdcall CertFreeCertificateContext(const _CERT_CONTEXT* pCertContext);
struct CertArray_1413ACC10
{
    const _CERT_CONTEXT** pData;            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};
void sub_00000001413ACC10(CertArray_1413ACC10* pArray);   // 0x00000001413ACC10
void sub_00000001413ACC80(CertArray_1413ACC10* pTo, CertArray_1413ACC10* pFrom);   // 0x00000001413ACC80

struct Certs_1413ABEA0 : CertArray_1413ACC10
{
    Certs_1413ABEA0()
    {
        pData = nullptr;
        nCount = 0;
        nCapacity = 0;
    }
    ~Certs_1413ABEA0() { sub_00000001413ACC10(this); }
};

inline CertArray_1413ACC10* Move_1413ABEA0(Certs_1413ABEA0&& tCerts) { return &tCerts; }

struct SchannelContext_1413ABDD0
{
    char aPad00[0x18];
    void* pStore;                           // 0x18
};
void* sub_00000001413ABDD0(SchannelContext_1413ABDD0* pSsl);   // 0x00000001413ABDD0
Certs_1413ABEA0 sub_00000001413AADA0(void* pSource, void* pStore);   // 0x00000001413AADA0
bool sub_00000001413AF370(SchannelContext_1413ABDD0* pSsl, void* pCert, void* pHost, const CertArray_1413ACC10* pCerts);   // 0x00000001413AF370
bool sub_00000001413AF630(SchannelContext_1413ABDD0* pSsl, void* pCert, void* pHost);   // 0x00000001413AF630

// Checks the server's certificate: against the certificates of the given source when it holds any, then, if that
// fails and it is allowed, against the system's.
// 0x00000001413ABEA0
bool sub_00000001413ABEA0(SchannelContext_1413ABDD0* pSsl, void* pHost, void* pSource, bool bSystem)
{
    Certs_1413ABEA0 tCerts;
    if (pSource)
        sub_00000001413ACC80(&tCerts, Move_1413ABEA0(sub_00000001413AADA0(pSource, pSsl->pStore)));
    else
        sub_00000001413ACC80(&tCerts, Move_1413ABEA0(Certs_1413ABEA0()));
    void* pCert = sub_00000001413ABDD0(pSsl);
    bool bResult = false;
    if (pCert)
    {
        if (tCerts.nCount)
            bResult = sub_00000001413AF370(pSsl, pCert, pHost, &tCerts);
        if (!bResult && bSystem)
            bResult = sub_00000001413AF630(pSsl, pCert, pHost);
        CertFreeCertificateContext((const _CERT_CONTEXT*)pCert);
    }
    return bResult;
}
