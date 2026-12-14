int sub_0000000140638670();   // 0x0000000140638670

struct Name_140640880
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140640880() : pData(nullptr), nSize(0) {}
};
struct Info_140640880
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140640880 tName;                   // 0x08

    Info_140640880(int nSignature, int nType, Name_140640880 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140640880
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased callable that keeps its functor pointer in place: copies or moves it (0, 1),
// compares the tag (3), hands out the functor (5), installs itself with the functor (6, 7) and describes the
// type (8). Other operations do nothing.
// 0x0000000140640880
void* sub_0000000140640880(int nOp, Storage_140640880* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140640880*>(pDst)->pfManager = (void*)&sub_0000000140640880;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140640880*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140640880*>(pDst) = Info_140640880(sub_0000000140638670(), sub_0000000140638670(), Name_140640880());
        return nullptr;
    }
    }
    return nullptr;
}
