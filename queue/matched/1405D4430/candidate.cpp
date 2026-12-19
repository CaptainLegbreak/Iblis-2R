struct Storage_00000001405DC210;
struct Storage_1405DC210;
void* sub_00000001405DC210(int nOp, Storage_1405DC210* pSrc, void* pDst);   // 0x00000001405DC210

int sub_00000001405DFAA0();   // 0x00000001405DFAA0

struct Name_1405D4430
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405D4430() : pData(nullptr), nSize(0) {}
};
struct Info_1405D4430
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405D4430 tName;                          // 0x08

    Info_1405D4430(int nSignature, int nType, Name_1405D4430 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1405D4430
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001405D4430
void* sub_00000001405D4430(int nOp, Storage_1405D4430* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1405D4430*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D4430 : (void*)&sub_00000001405DC210;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1405D4430*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1405D4430*>(pDst) = Info_1405D4430(sub_00000001405DFAA0(), sub_00000001405DFAA0(), Name_1405D4430());
        return nullptr;
    }
    }
    return nullptr;
}
