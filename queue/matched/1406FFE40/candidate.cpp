int sub_0000000140599F70();   // 0x0000000140599F70

struct Name_1406FFE40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FFE40() : pData(nullptr), nSize(0) {}
};
struct Info_1406FFE40
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FFE40 tName;                          // 0x08

    Info_1406FFE40(int nSignature, int nType, Name_1406FFE40 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1406FFE40
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001406FFE40
void* sub_00000001406FFE40(int nOp, Storage_1406FFE40* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1406FFE40*>(pDst)->pfManager = (void*)&sub_00000001406FFE40;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1406FFE40*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1406FFE40*>(pDst) = Info_1406FFE40(sub_0000000140599F70(), sub_0000000140599F70(), Name_1406FFE40());
        return nullptr;
    }
    }
    return nullptr;
}
