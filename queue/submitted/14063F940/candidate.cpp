int sub_0000000140638310();   // 0x0000000140638310

struct Name_14063F940
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063F940() : pData(nullptr), nSize(0) {}
};
struct Info_14063F940
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063F940 tName;                   // 0x08

    Info_14063F940(int nSignature, int nType, Name_14063F940 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14063F940
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased callable that keeps its functor pointer in place: copies or moves it (0, 1),
// compares the tag (3), hands out the functor (5), installs itself with the functor (6, 7) and describes the
// type (8). Other operations do nothing.
// 0x000000014063F940
void* sub_000000014063F940(int nOp, Storage_14063F940* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14063F940*>(pDst)->pfManager = (void*)&sub_000000014063F940;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14063F940*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<char*>(pSrc->pFunctor) == *static_cast<char*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14063F940*>(pDst) = Info_14063F940(sub_0000000140638310(), sub_0000000140638310(), Name_14063F940());
        return nullptr;
    }
    }
    return nullptr;
}
