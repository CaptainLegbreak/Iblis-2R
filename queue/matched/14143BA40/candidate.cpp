// The import slot at 0x1415DC178 is crypt32's CertFreeCertificateContext: libcurl's schannel code calls it
// on its client certificate right before failing with "schannel: unable to allocate memory" (CURLE_OUT_OF_MEMORY).
struct _CERT_CONTEXT;
extern "C" __declspec(dllimport) int __stdcall CertFreeCertificateContext(const _CERT_CONTEXT* pCertContext);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct CertArray_14143BA40
{
    const _CERT_CONTEXT** pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Frees every certificate context in the array, then frees the storage when the array owns it.
// 0x000000014143BA40
void sub_000000014143BA40(CertArray_14143BA40* pArray)
{
    const _CERT_CONTEXT** pEnd = pArray->pData + pArray->nCount;
    for (const _CERT_CONTEXT** pCert = pArray->pData; pCert != pEnd; ++pCert)
    {
        if (*pCert)
            CertFreeCertificateContext(*pCert);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
