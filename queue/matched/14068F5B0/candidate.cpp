struct Storage_14068F690;
void* sub_000000014068F690(int nOp, Storage_14068F690* pSrc, void* pDst);   // 0x000000014068F690

int sub_000000014052B340();   // 0x000000014052B340

struct Name_14068F5B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068F5B0() : pData(nullptr), nSize(0) {}
};
struct Info_14068F5B0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068F5B0 tName;                          // 0x08

    Info_14068F5B0(int nSignature, int nType, Name_14068F5B0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14068F5B0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014068F5B0
void* sub_000000014068F5B0(int nOp, Storage_14068F5B0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14068F5B0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014068F5B0 : (void*)&sub_000000014068F690;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14068F5B0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<int*>(pSrc->pFunctor) == *static_cast<int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14068F5B0*>(pDst) = Info_14068F5B0(sub_000000014052B340(), sub_000000014052B340(), Name_14068F5B0());
        return nullptr;
    }
    }
    return nullptr;
}
