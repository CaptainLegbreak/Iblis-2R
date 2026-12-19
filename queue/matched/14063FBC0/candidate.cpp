struct Storage_0000000140641400;
struct Storage_140641400;
void* sub_0000000140641400(int nOp, Storage_140641400* pSrc, void* pDst);   // 0x0000000140641400

int sub_0000000140641D90();   // 0x0000000140641D90

struct Name_14063FBC0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063FBC0() : pData(nullptr), nSize(0) {}
};
struct Info_14063FBC0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063FBC0 tName;                          // 0x08

    Info_14063FBC0(int nSignature, int nType, Name_14063FBC0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14063FBC0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014063FBC0
void* sub_000000014063FBC0(int nOp, Storage_14063FBC0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14063FBC0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014063FBC0 : (void*)&sub_0000000140641400;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14063FBC0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14063FBC0*>(pDst) = Info_14063FBC0(sub_0000000140641D90(), sub_0000000140641D90(), Name_14063FBC0());
        return nullptr;
    }
    }
    return nullptr;
}
