struct Storage_0000000140691E00;
struct Storage_140691E00;
void* sub_0000000140691E00(int nOp, Storage_140691E00* pSrc, void* pDst);   // 0x0000000140691E00

int sub_0000000140692260();   // 0x0000000140692260

struct Name_140690800
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140690800() : pData(nullptr), nSize(0) {}
};
struct Info_140690800
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140690800 tName;                          // 0x08

    Info_140690800(int nSignature, int nType, Name_140690800 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140690800
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140690800
void* sub_0000000140690800(int nOp, Storage_140690800* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140690800*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140690800 : (void*)&sub_0000000140691E00;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140690800*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140690800*>(pDst) = Info_140690800(sub_0000000140692260(), sub_0000000140692260(), Name_140690800());
        return nullptr;
    }
    }
    return nullptr;
}
