int sub_00000001406859F0();   // 0x00000001406859F0

struct Name_14068CF60
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068CF60() : pData(nullptr), nSize(0) {}
};
struct Info_14068CF60
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068CF60 tName;                   // 0x08

    Info_14068CF60(int nSignature, int nType, Name_14068CF60 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14068CF60
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased callable that keeps its functor pointer in place: copies or moves it (0, 1),
// compares the tag (3), hands out the functor (5), installs itself with the functor (6, 7) and describes the
// type (8). Other operations do nothing.
// 0x000000014068CF60
void* sub_000000014068CF60(int nOp, Storage_14068CF60* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14068CF60*>(pDst)->pfManager = (void*)&sub_000000014068CF60;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14068CF60*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<int*>(pSrc->pFunctor) == *static_cast<int*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14068CF60*>(pDst) = Info_14068CF60(sub_00000001406859F0(), sub_00000001406859F0(), Name_14068CF60());
        return nullptr;
    }
    }
    return nullptr;
}
