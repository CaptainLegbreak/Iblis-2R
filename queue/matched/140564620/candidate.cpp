struct Storage_000000014056C550;
struct Storage_14056C550;
void* sub_000000014056C550(int nOp, Storage_14056C550* pSrc, void* pDst);   // 0x000000014056C550

int sub_00000001405716D0();   // 0x00000001405716D0

struct Name_140564620
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140564620() : pData(nullptr), nSize(0) {}
};
struct Info_140564620
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140564620 tName;                          // 0x08

    Info_140564620(int nSignature, int nType, Name_140564620 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140564620
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140564620
void* sub_0000000140564620(int nOp, Storage_140564620* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140564620*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140564620 : (void*)&sub_000000014056C550;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140564620*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140564620*>(pDst) = Info_140564620(sub_00000001405716D0(), sub_00000001405716D0(), Name_140564620());
        return nullptr;
    }
    }
    return nullptr;
}
