struct Storage_0000000140711BE0;
struct Storage_140711BE0;
void* sub_0000000140711BE0(int nOp, Storage_140711BE0* pSrc, void* pDst);   // 0x0000000140711BE0

int sub_000000014070FE80();   // 0x000000014070FE80

struct Name_140711550
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140711550() : pData(nullptr), nSize(0) {}
};
struct Info_140711550
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140711550 tName;                          // 0x08

    Info_140711550(int nSignature, int nType, Name_140711550 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140711550
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140711550
void* sub_0000000140711550(int nOp, Storage_140711550* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140711550*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140711550 : (void*)&sub_0000000140711BE0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140711550*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140711550*>(pDst) = Info_140711550(sub_000000014070FE80(), sub_000000014070FE80(), Name_140711550());
        return nullptr;
    }
    }
    return nullptr;
}
