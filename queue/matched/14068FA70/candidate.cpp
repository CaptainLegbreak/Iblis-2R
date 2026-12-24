struct Storage_000000014068FB50;
struct Storage_14068FB50;
void* sub_000000014068FB50(int nOp, Storage_14068FB50* pSrc, void* pDst);   // 0x000000014068FB50

int sub_0000000140685BD0();   // 0x0000000140685BD0

struct Name_14068FA70
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068FA70() : pData(nullptr), nSize(0) {}
};
struct Info_14068FA70
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068FA70 tName;                          // 0x08

    Info_14068FA70(int nSignature, int nType, Name_14068FA70 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14068FA70
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014068FA70
void* sub_000000014068FA70(int nOp, Storage_14068FA70* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14068FA70*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014068FA70 : (void*)&sub_000000014068FB50;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14068FA70*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14068FA70*>(pDst) = Info_14068FA70(sub_0000000140685BD0(), sub_0000000140685BD0(), Name_14068FA70());
        return nullptr;
    }
    }
    return nullptr;
}
