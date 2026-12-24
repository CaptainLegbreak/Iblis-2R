struct Storage_1405CFEF0;
void* sub_00000001405CFEF0(int nOp, Storage_1405CFEF0* pSrc, void* pDst);   // 0x00000001405CFEF0
struct Storage_1405CFFD0;
void* sub_00000001405CFFD0(int nOp, Storage_1405CFFD0* pSrc, void* pDst);   // 0x00000001405CFFD0

int sub_00000001405C89A0();   // 0x00000001405C89A0

struct Name_1405CE990
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405CE990() : pData(nullptr), nSize(0) {}
};
struct Info_1405CE990
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405CE990 tName;                         // 0x08

    Info_1405CE990(int nSignature, int nType, Name_1405CE990 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1405CE990
{
    void* pfManager;                        // 0x00
    union
    {
        bool bValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased bool stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001405CE990
void* sub_00000001405CE990(int nOp, Storage_1405CE990* pSrc, void* pDst)
{
    bool* pValue = &pSrc->bValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1405CE990*>(pDst)->bValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const bool*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1405CE990*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1405CE990*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405CFEF0 : (void*)&sub_00000001405CFFD0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1405CE990*>(pDst) = Info_1405CE990(sub_00000001405C89A0(), sub_00000001405C89A0(), Name_1405CE990());
        return nullptr;
    }
    }
    return nullptr;
}

