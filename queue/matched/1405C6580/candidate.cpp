struct Storage_00000001405D19E0;
struct Storage_1405D19E0;
void* sub_00000001405D19E0(int nOp, Storage_1405D19E0* pSrc, void* pDst);   // 0x00000001405D19E0

int sub_00000001405DAA90();   // 0x00000001405DAA90

struct Name_1405C6580
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405C6580() : pData(nullptr), nSize(0) {}
};
struct Info_1405C6580
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405C6580 tName;                          // 0x08

    Info_1405C6580(int nSignature, int nType, Name_1405C6580 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1405C6580
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001405C6580
void* sub_00000001405C6580(int nOp, Storage_1405C6580* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1405C6580*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405C6580 : (void*)&sub_00000001405D19E0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1405C6580*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1405C6580*>(pDst) = Info_1405C6580(sub_00000001405DAA90(), sub_00000001405DAA90(), Name_1405C6580());
        return nullptr;
    }
    }
    return nullptr;
}
