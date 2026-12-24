struct Storage_1405D0F10;
void* sub_00000001405D0F10(int nOp, Storage_1405D0F10* pSrc, void* pDst);   // 0x00000001405D0F10

int sub_00000001405C8D00();   // 0x00000001405C8D00

struct Name_1405D0E30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405D0E30() : pData(nullptr), nSize(0) {}
};
struct Info_1405D0E30
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405D0E30 tName;                          // 0x08

    Info_1405D0E30(int nSignature, int nType, Name_1405D0E30 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1405D0E30
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001405D0E30
void* sub_00000001405D0E30(int nOp, Storage_1405D0E30* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1405D0E30*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D0E30 : (void*)&sub_00000001405D0F10;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1405D0E30*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1405D0E30*>(pDst) = Info_1405D0E30(sub_00000001405C8D00(), sub_00000001405C8D00(), Name_1405D0E30());
        return nullptr;
    }
    }
    return nullptr;
}
