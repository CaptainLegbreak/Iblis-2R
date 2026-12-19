struct Storage_0000000140640880;
void* sub_0000000140640880(int nOp, Storage_0000000140640880* pSrc, void* pDst);   // 0x0000000140640880

int sub_0000000140638670();   // 0x0000000140638670

struct Name_1406407A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406407A0() : pData(nullptr), nSize(0) {}
};
struct Info_1406407A0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406407A0 tName;                          // 0x08

    Info_1406407A0(int nSignature, int nType, Name_1406407A0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1406407A0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001406407A0
void* sub_00000001406407A0(int nOp, Storage_1406407A0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1406407A0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406407A0 : (void*)&sub_0000000140640880;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1406407A0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1406407A0*>(pDst) = Info_1406407A0(sub_0000000140638670(), sub_0000000140638670(), Name_1406407A0());
        return nullptr;
    }
    }
    return nullptr;
}
