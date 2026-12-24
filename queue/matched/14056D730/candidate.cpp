int sub_0000000140570E90();   // 0x0000000140570E90

struct Name_14056D730
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14056D730() : pData(nullptr), nSize(0) {}
};
struct Info_14056D730
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14056D730 tName;                          // 0x08

    Info_14056D730(int nSignature, int nType, Name_14056D730 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14056D730
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014056D730
void* sub_000000014056D730(int nOp, Storage_14056D730* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14056D730*>(pDst)->pfManager = (void*)&sub_000000014056D730;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14056D730*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14056D730*>(pDst) = Info_14056D730(sub_0000000140570E90(), sub_0000000140570E90(), Name_14056D730());
        return nullptr;
    }
    }
    return nullptr;
}
