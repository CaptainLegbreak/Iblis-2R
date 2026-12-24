struct Storage_00000001405685B0;
struct Storage_1405685B0;
void* sub_00000001405685B0(int nOp, Storage_1405685B0* pSrc, void* pDst);   // 0x00000001405685B0

int sub_000000014056B640();   // 0x000000014056B640

struct Name_14055EA80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14055EA80() : pData(nullptr), nSize(0) {}
};
struct Info_14055EA80
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14055EA80 tName;                          // 0x08

    Info_14055EA80(int nSignature, int nType, Name_14055EA80 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14055EA80
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014055EA80
void* sub_000000014055EA80(int nOp, Storage_14055EA80* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14055EA80*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014055EA80 : (void*)&sub_00000001405685B0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14055EA80*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14055EA80*>(pDst) = Info_14055EA80(sub_000000014056B640(), sub_000000014056B640(), Name_14055EA80());
        return nullptr;
    }
    }
    return nullptr;
}
