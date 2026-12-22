struct _CERT_CONTEXT;
extern "C" __declspec(dllimport) int __stdcall CertFreeCertificateContext(const _CERT_CONTEXT* pCertContext);
struct CertArray_14143BA40
{
    const _CERT_CONTEXT** pData;            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};
void sub_000000014143BA40(CertArray_14143BA40* pArray);   // 0x000000014143BA40
void sub_000000014143BAB0(CertArray_14143BA40* pTo, CertArray_14143BA40* pFrom);   // 0x000000014143BAB0

struct Certs_14143ACD0 : CertArray_14143BA40
{
    Certs_14143ACD0()
    {
        pData = nullptr;
        nCount = 0;
        nCapacity = 0;
    }
    ~Certs_14143ACD0() { sub_000000014143BA40(this); }
};

inline CertArray_14143BA40* Move_14143ACD0(Certs_14143ACD0&& tCerts) { return &tCerts; }

struct SchannelContext_14143AC00
{
    char aPad00[0x18];
    void* pStore;                           // 0x18
};
void* sub_000000014143AC00(SchannelContext_14143AC00* pSsl);   // 0x000000014143AC00
Certs_14143ACD0 sub_0000000141439BD0(void* pSource, void* pStore);   // 0x0000000141439BD0
bool sub_000000014143E200(SchannelContext_14143AC00* pSsl, void* pCert, void* pHost, const CertArray_14143BA40* pCerts);   // 0x000000014143E200
bool sub_000000014143E4C0(SchannelContext_14143AC00* pSsl, void* pCert, void* pHost);   // 0x000000014143E4C0

// Checks the server's certificate: against the certificates of the given source when it holds any, then, if that
// fails and it is allowed, against the system's.
// 0x000000014143ACD0
bool sub_000000014143ACD0(SchannelContext_14143AC00* pSsl, void* pHost, void* pSource, bool bSystem)
{
    Certs_14143ACD0 tCerts;
    if (pSource)
        sub_000000014143BAB0(&tCerts, Move_14143ACD0(sub_0000000141439BD0(pSource, pSsl->pStore)));
    else
        sub_000000014143BAB0(&tCerts, Move_14143ACD0(Certs_14143ACD0()));
    void* pCert = sub_000000014143AC00(pSsl);
    bool bResult = false;
    if (pCert)
    {
        if (tCerts.nCount)
            bResult = sub_000000014143E200(pSsl, pCert, pHost, &tCerts);
        if (!bResult && bSystem)
            bResult = sub_000000014143E4C0(pSsl, pCert, pHost);
        CertFreeCertificateContext((const _CERT_CONTEXT*)pCert);
    }
    return bResult;
}
