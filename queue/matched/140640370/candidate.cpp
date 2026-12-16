int sub_0000000140638550();   // 0x0000000140638550

struct Name_140640370
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140640370() : pData(nullptr), nSize(0) {}
};
struct Info_140640370
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140640370 tName;                   // 0x08

    Info_140640370(int nSignature, int nType, Name_140640370 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140640370
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased callable that keeps its functor pointer in place: copies or moves it (0, 1),
// compares the tag (3), hands out the functor (5), installs itself with the functor (6, 7) and describes the
// type (8). Other operations do nothing.
// 0x0000000140640370
void* sub_0000000140640370(int nOp, Storage_140640370* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140640370*>(pDst)->pfManager = (void*)&sub_0000000140640370;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140640370*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140640370*>(pDst) = Info_140640370(sub_0000000140638550(), sub_0000000140638550(), Name_140640370());
        return nullptr;
    }
    }
    return nullptr;
}
