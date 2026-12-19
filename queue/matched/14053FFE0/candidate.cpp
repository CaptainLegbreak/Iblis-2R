struct Storage_0000000140540EE0;
void* sub_0000000140540EE0(int nOp, Storage_0000000140540EE0* pSrc, void* pDst);   // 0x0000000140540EE0

int sub_0000000140541440();   // 0x0000000140541440

struct Name_14053FFE0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14053FFE0() : pData(nullptr), nSize(0) {}
};
struct Info_14053FFE0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14053FFE0 tName;                          // 0x08

    Info_14053FFE0(int nSignature, int nType, Name_14053FFE0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14053FFE0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014053FFE0
void* sub_000000014053FFE0(int nOp, Storage_14053FFE0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14053FFE0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014053FFE0 : (void*)&sub_0000000140540EE0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14053FFE0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14053FFE0*>(pDst) = Info_14053FFE0(sub_0000000140541440(), sub_0000000140541440(), Name_14053FFE0());
        return nullptr;
    }
    }
    return nullptr;
}
