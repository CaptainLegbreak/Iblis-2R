int sub_0000000140835000();   // 0x0000000140835000

struct Name_14083B390
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083B390() : pData(nullptr), nSize(0) {}
};
struct Info_14083B390
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083B390 tName;                   // 0x08

    Info_14083B390(int nSignature, int nType, Name_14083B390 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14083B390
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased callable that keeps its functor pointer in place: copies or moves it (0, 1),
// compares the tag (3), hands out the functor (5), installs itself with the functor (6, 7) and describes the
// type (8). Other operations do nothing.
// 0x000000014083B390
void* sub_000000014083B390(int nOp, Storage_14083B390* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14083B390*>(pDst)->pfManager = (void*)&sub_000000014083B390;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14083B390*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<char*>(pSrc->pFunctor) == *static_cast<char*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14083B390*>(pDst) = Info_14083B390(sub_0000000140835000(), sub_0000000140835000(), Name_14083B390());
        return nullptr;
    }
    }
    return nullptr;
}
