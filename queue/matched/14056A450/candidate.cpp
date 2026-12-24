int sub_000000014056A920();   // 0x000000014056A920

struct Name_14056A450
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14056A450() : pData(nullptr), nSize(0) {}
};
struct Info_14056A450
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14056A450 tName;                          // 0x08

    Info_14056A450(int nSignature, int nType, Name_14056A450 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14056A450
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014056A450
void* sub_000000014056A450(int nOp, Storage_14056A450* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14056A450*>(pDst)->pfManager = (void*)&sub_000000014056A450;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14056A450*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14056A450*>(pDst) = Info_14056A450(sub_000000014056A920(), sub_000000014056A920(), Name_14056A450());
        return nullptr;
    }
    }
    return nullptr;
}
