struct Storage_000000014061FA30;
struct Storage_14061FA30;
void* sub_000000014061FA30(int nOp, Storage_14061FA30* pSrc, void* pDst);   // 0x000000014061FA30

int sub_000000014061FC30();   // 0x000000014061FC30

struct Name_14061F740
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14061F740() : pData(nullptr), nSize(0) {}
};
struct Info_14061F740
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14061F740 tName;                          // 0x08

    Info_14061F740(int nSignature, int nType, Name_14061F740 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14061F740
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014061F740
void* sub_000000014061F740(int nOp, Storage_14061F740* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14061F740*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014061F740 : (void*)&sub_000000014061FA30;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14061F740*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14061F740*>(pDst) = Info_14061F740(sub_000000014061FC30(), sub_000000014061FC30(), Name_14061F740());
        return nullptr;
    }
    }
    return nullptr;
}
