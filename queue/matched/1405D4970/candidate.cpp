struct Storage_00000001405DC6F0;
struct Storage_1405DC6F0;
void* sub_00000001405DC6F0(int nOp, Storage_1405DC6F0* pSrc, void* pDst);   // 0x00000001405DC6F0

int sub_00000001405DF860();   // 0x00000001405DF860

struct Name_1405D4970
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405D4970() : pData(nullptr), nSize(0) {}
};
struct Info_1405D4970
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405D4970 tName;                          // 0x08

    Info_1405D4970(int nSignature, int nType, Name_1405D4970 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1405D4970
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001405D4970
void* sub_00000001405D4970(int nOp, Storage_1405D4970* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1405D4970*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D4970 : (void*)&sub_00000001405DC6F0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1405D4970*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1405D4970*>(pDst) = Info_1405D4970(sub_00000001405DF860(), sub_00000001405DF860(), Name_1405D4970());
        return nullptr;
    }
    }
    return nullptr;
}
