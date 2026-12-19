struct Storage_000000014090B7E0;
struct Storage_14090B7E0;
void* sub_000000014090B7E0(int nOp, Storage_14090B7E0* pSrc, void* pDst);   // 0x000000014090B7E0

int sub_000000014090BC30();   // 0x000000014090BC30

struct Name_14090B700
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14090B700() : pData(nullptr), nSize(0) {}
};
struct Info_14090B700
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14090B700 tName;                          // 0x08

    Info_14090B700(int nSignature, int nType, Name_14090B700 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14090B700
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014090B700
void* sub_000000014090B700(int nOp, Storage_14090B700* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14090B700*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014090B700 : (void*)&sub_000000014090B7E0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14090B700*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14090B700*>(pDst) = Info_14090B700(sub_000000014090BC30(), sub_000000014090BC30(), Name_14090B700());
        return nullptr;
    }
    }
    return nullptr;
}
