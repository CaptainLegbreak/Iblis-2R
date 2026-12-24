int sub_00000001407C3F80();   // 0x00000001407C3F80

struct Name_1407CB650
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1407CB650() : pData(nullptr), nSize(0) {}
};
struct Info_1407CB650
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1407CB650 tName;                   // 0x08

    Info_1407CB650(int nSignature, int nType, Name_1407CB650 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1407CB650
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased callable that keeps its functor pointer in place: copies or moves it (0, 1),
// compares the tag (3), hands out the functor (5), installs itself with the functor (6, 7) and describes the
// type (8). Other operations do nothing.
// 0x00000001407CB650
void* sub_00000001407CB650(int nOp, Storage_1407CB650* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1407CB650*>(pDst)->pfManager = (void*)&sub_00000001407CB650;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1407CB650*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<int*>(pSrc->pFunctor) == *static_cast<int*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1407CB650*>(pDst) = Info_1407CB650(sub_00000001407C3F80(), sub_00000001407C3F80(), Name_1407CB650());
        return nullptr;
    }
    }
    return nullptr;
}
