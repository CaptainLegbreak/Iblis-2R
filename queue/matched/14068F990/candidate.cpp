struct Storage_0000000140691B90;
struct Storage_140691B90;
void* sub_0000000140691B90(int nOp, Storage_140691B90* pSrc, void* pDst);   // 0x0000000140691B90

int sub_0000000140692380();   // 0x0000000140692380

struct Name_14068F990
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068F990() : pData(nullptr), nSize(0) {}
};
struct Info_14068F990
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068F990 tName;                          // 0x08

    Info_14068F990(int nSignature, int nType, Name_14068F990 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14068F990
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014068F990
void* sub_000000014068F990(int nOp, Storage_14068F990* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14068F990*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014068F990 : (void*)&sub_0000000140691B90;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14068F990*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14068F990*>(pDst) = Info_14068F990(sub_0000000140692380(), sub_0000000140692380(), Name_14068F990());
        return nullptr;
    }
    }
    return nullptr;
}
