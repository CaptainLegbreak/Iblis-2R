struct Storage_00000001407CBF80;
struct Storage_1407CBF80;
void* sub_00000001407CBF80(int nOp, Storage_1407CBF80* pSrc, void* pDst);   // 0x00000001407CBF80

int sub_00000001407CC210();   // 0x00000001407CC210

struct Name_1407CACA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1407CACA0() : pData(nullptr), nSize(0) {}
};
struct Info_1407CACA0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1407CACA0 tName;                          // 0x08

    Info_1407CACA0(int nSignature, int nType, Name_1407CACA0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1407CACA0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001407CACA0
void* sub_00000001407CACA0(int nOp, Storage_1407CACA0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1407CACA0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407CACA0 : (void*)&sub_00000001407CBF80;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1407CACA0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1407CACA0*>(pDst) = Info_1407CACA0(sub_00000001407CC210(), sub_00000001407CC210(), Name_1407CACA0());
        return nullptr;
    }
    }
    return nullptr;
}
