int sub_00000001405D9710();   // 0x00000001405D9710

struct Name_1405D8B20
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405D8B20() : pData(nullptr), nSize(0) {}
};
struct Info_1405D8B20
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405D8B20 tName;                          // 0x08

    Info_1405D8B20(int nSignature, int nType, Name_1405D8B20 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1405D8B20
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001405D8B20
void* sub_00000001405D8B20(int nOp, Storage_1405D8B20* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1405D8B20*>(pDst)->pfManager = (void*)&sub_00000001405D8B20;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1405D8B20*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1405D8B20*>(pDst) = Info_1405D8B20(sub_00000001405D9710(), sub_00000001405D9710(), Name_1405D8B20());
        return nullptr;
    }
    }
    return nullptr;
}
