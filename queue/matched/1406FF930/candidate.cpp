int sub_00000001406F58C0();   // 0x00000001406F58C0

struct Name_1406FF930
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FF930() : pData(nullptr), nSize(0) {}
};
struct Info_1406FF930
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FF930 tName;                   // 0x08

    Info_1406FF930(int nSignature, int nType, Name_1406FF930 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1406FF930
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased callable that keeps its functor pointer in place: copies or moves it (0, 1),
// compares the tag (3), hands out the functor (5), installs itself with the functor (6, 7) and describes the
// type (8). Other operations do nothing.
// 0x00000001406FF930
void* sub_00000001406FF930(int nOp, Storage_1406FF930* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1406FF930*>(pDst)->pfManager = (void*)&sub_00000001406FF930;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1406FF930*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<int*>(pSrc->pFunctor) == *static_cast<int*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1406FF930*>(pDst) = Info_1406FF930(sub_00000001406F58C0(), sub_00000001406F58C0(), Name_1406FF930());
        return nullptr;
    }
    }
    return nullptr;
}
