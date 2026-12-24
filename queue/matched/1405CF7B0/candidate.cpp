struct Storage_1405D1440;
void* sub_00000001405D1440(int nOp, Storage_1405D1440* pSrc, void* pDst);   // 0x00000001405D1440
struct Storage_1405D1520;
void* sub_00000001405D1520(int nOp, Storage_1405D1520* pSrc, void* pDst);   // 0x00000001405D1520

int sub_00000001405C8760();   // 0x00000001405C8760

struct Name_1405CF7B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405CF7B0() : pData(nullptr), nSize(0) {}
};
struct Info_1405CF7B0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405CF7B0 tName;                         // 0x08

    Info_1405CF7B0(int nSignature, int nType, Name_1405CF7B0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1405CF7B0
{
    void* pfManager;                        // 0x00
    union
    {
        unsigned long long nValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased unsigned long long stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001405CF7B0
void* sub_00000001405CF7B0(int nOp, Storage_1405CF7B0* pSrc, void* pDst)
{
    unsigned long long* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1405CF7B0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const unsigned long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1405CF7B0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1405CF7B0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D1440 : (void*)&sub_00000001405D1520;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1405CF7B0*>(pDst) = Info_1405CF7B0(sub_00000001405C8760(), sub_00000001405C8760(), Name_1405CF7B0());
        return nullptr;
    }
    }
    return nullptr;
}

