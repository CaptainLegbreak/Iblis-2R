struct Storage_1405D2860;
void* sub_00000001405D2860(int nOp, Storage_1405D2860* pSrc, void* pDst);   // 0x00000001405D2860
struct Storage_1405D2940;
void* sub_00000001405D2940(int nOp, Storage_1405D2940* pSrc, void* pDst);   // 0x00000001405D2940

int sub_000000014054B0B0();   // 0x000000014054B0B0

struct Name_14053FD00
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14053FD00() : pData(nullptr), nSize(0) {}
};
struct Info_14053FD00
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14053FD00 tName;                          // 0x08

    Info_14053FD00(int nSignature, int nType, Name_14053FD00 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};

// A type-erased value: its manager and a float stored in place.
struct Storage_1405C7A70
{
    void* pfManager;                        // 0x00
    float fValue;                           // 0x08
};

// A type-erased reference: its manager and the referenced value.
struct RefStorage_1405C7A70
{
    void* pfManager;                        // 0x00
    float* pValue;                          // 0x08
};

// The manager of a type-erased float stored in place: copies the value (0, 1), compares addresses (3), hands out
// the value's address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001405C7A70
void* sub_00000001405C7A70(int nOp, Storage_1405C7A70* pSrc, void* pDst)
{
    float* pValue = &pSrc->fValue;
    switch (nOp)
    {
    case 0:
    case 1:
        {
        const float fCopy = *pValue;
        static_cast<Storage_1405C7A70*>(pDst)->fValue = fCopy;
    }
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1405C7A70*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1405C7A70*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D2860 : (void*)&sub_00000001405D2940;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14053FD00*>(pDst) = Info_14053FD00(sub_000000014054B0B0(), sub_000000014054B0B0(), Name_14053FD00());
        return nullptr;
    }
    }
    return nullptr;
}
