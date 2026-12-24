struct Storage_00000001406A1930;
struct Storage_1406A1930;
void* sub_00000001406A1930(int nOp, Storage_1406A1930* pSrc, void* pDst);   // 0x00000001406A1930

int sub_0000000140685C30();   // 0x0000000140685C30

struct Name_1406A1230
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406A1230() : pData(nullptr), nSize(0) {}
};
struct Info_1406A1230
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406A1230 tName;                          // 0x08

    Info_1406A1230(int nSignature, int nType, Name_1406A1230 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1406A1230
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001406A1230
void* sub_00000001406A1230(int nOp, Storage_1406A1230* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1406A1230*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406A1230 : (void*)&sub_00000001406A1930;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1406A1230*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1406A1230*>(pDst) = Info_1406A1230(sub_0000000140685C30(), sub_0000000140685C30(), Name_1406A1230());
        return nullptr;
    }
    }
    return nullptr;
}
