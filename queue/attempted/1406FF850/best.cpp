struct Storage_00000001406FF930;
void* sub_00000001406FF930(int nOp, Storage_00000001406FF930* pSrc, void* pDst);   // 0x00000001406FF930

int sub_00000001406F58C0();   // 0x00000001406F58C0

struct Name_1406FF850
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FF850() : pData(nullptr), nSize(0) {}
};
struct Info_1406FF850
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FF850 tName;                          // 0x08

    Info_1406FF850(int nSignature, int nType, Name_1406FF850 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1406FF850
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001406FF850
void* sub_00000001406FF850(int nOp, Storage_1406FF850* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1406FF850*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406FF850 : (void*)&sub_00000001406FF930;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1406FF850*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<int*>(pSrc->pFunctor) == *static_cast<int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1406FF850*>(pDst) = Info_1406FF850(sub_00000001406F58C0(), sub_00000001406F58C0(), Name_1406FF850());
        return nullptr;
    }
    }
    return nullptr;
}
