int sub_00000001405C8760();   // 0x00000001405C8760

struct Name_1405D16D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405D16D0() : pData(nullptr), nSize(0) {}
};
struct Info_1405D16D0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405D16D0 tName;                   // 0x08

    Info_1405D16D0(int nSignature, int nType, Name_1405D16D0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1405D16D0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased callable that keeps its functor pointer in place: copies or moves it (0, 1),
// compares the tag (3), hands out the functor (5), installs itself with the functor (6, 7) and describes the
// type (8). Other operations do nothing.
// 0x00000001405D16D0
void* sub_00000001405D16D0(int nOp, Storage_1405D16D0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1405D16D0*>(pDst)->pfManager = (void*)&sub_00000001405D16D0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1405D16D0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1405D16D0*>(pDst) = Info_1405D16D0(sub_00000001405C8760(), sub_00000001405C8760(), Name_1405D16D0());
        return nullptr;
    }
    }
    return nullptr;
}
