int sub_000000014085B520();   // 0x000000014085B520

struct Name_14085AF90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14085AF90() : pData(nullptr), nSize(0) {}
};
struct Info_14085AF90
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14085AF90 tName;                          // 0x08

    Info_14085AF90(int nSignature, int nType, Name_14085AF90 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14085AF90
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014085AF90
void* sub_000000014085AF90(int nOp, Storage_14085AF90* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14085AF90*>(pDst)->pfManager = (void*)&sub_000000014085AF90;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14085AF90*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14085AF90*>(pDst) = Info_14085AF90(sub_000000014085B520(), sub_000000014085B520(), Name_14085AF90());
        return nullptr;
    }
    }
    return nullptr;
}
