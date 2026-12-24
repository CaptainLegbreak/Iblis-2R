struct Storage_1405D0D60;
void* sub_00000001405D0D60(int nOp, Storage_1405D0D60* pSrc, void* pDst);   // 0x00000001405D0D60

int sub_00000001405C8CA0();   // 0x00000001405C8CA0

struct Name_1405D0C80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405D0C80() : pData(nullptr), nSize(0) {}
};
struct Info_1405D0C80
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405D0C80 tName;                          // 0x08

    Info_1405D0C80(int nSignature, int nType, Name_1405D0C80 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1405D0C80
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001405D0C80
void* sub_00000001405D0C80(int nOp, Storage_1405D0C80* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1405D0C80*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D0C80 : (void*)&sub_00000001405D0D60;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1405D0C80*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1405D0C80*>(pDst) = Info_1405D0C80(sub_00000001405C8CA0(), sub_00000001405C8CA0(), Name_1405D0C80());
        return nullptr;
    }
    }
    return nullptr;
}
