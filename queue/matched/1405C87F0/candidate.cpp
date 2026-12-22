struct Storage_1405D2CA0;
void* sub_00000001405D2CA0(int nOp, Storage_1405D2CA0* pSrc, void* pDst);   // 0x00000001405D2CA0
struct Storage_1405D2D80;
void* sub_00000001405D2D80(int nOp, Storage_1405D2D80* pSrc, void* pDst);   // 0x00000001405D2D80

int sub_000000014059B8F0();   // 0x000000014059B8F0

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

// A 16-byte value.
struct Value_1405C87F0
{
    unsigned long long aWords[2];
};

// A type-erased value: its manager and a 16-byte value stored in place.
struct Storage_1405C87F0
{
    void* pfManager;                        // 0x00
    Value_1405C87F0 tValue;                 // 0x08
};

// A type-erased reference: its manager and the referenced value.
struct RefStorage_1405C87F0
{
    void* pfManager;                        // 0x00
    Value_1405C87F0* pValue;                          // 0x08
};

// The manager of a type-erased 16-byte value stored in place: copies the value (0, 1), compares addresses (3), hands out
// the value's address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001405C87F0
void* sub_00000001405C87F0(int nOp, Storage_1405C87F0* pSrc, void* pDst)
{
    Value_1405C87F0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        {
        const Value_1405C87F0 tCopy = *pValue;
        static_cast<Storage_1405C87F0*>(pDst)->tValue = tCopy;
    }
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1405C87F0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1405C87F0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D2CA0 : (void*)&sub_00000001405D2D80;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14053FD00*>(pDst) = Info_14053FD00(sub_000000014059B8F0(), sub_000000014059B8F0(), Name_14053FD00());
        return nullptr;
    }
    }
    return nullptr;
}
