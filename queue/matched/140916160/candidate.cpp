int sub_00000001409142B0();   // 0x00000001409142B0

struct Name_140916160
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140916160() : pData(nullptr), nSize(0) {}
};
struct Info_140916160
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140916160 tName;                          // 0x08

    Info_140916160(int nSignature, int nType, Name_140916160 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140916160
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140916160
void* sub_0000000140916160(int nOp, Storage_140916160* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140916160*>(pDst)->pfManager = (void*)&sub_0000000140916160;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140916160*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140916160*>(pDst) = Info_140916160(sub_00000001409142B0(), sub_00000001409142B0(), Name_140916160());
        return nullptr;
    }
    }
    return nullptr;
}
