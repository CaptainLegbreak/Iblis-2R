struct Storage_1405D2040;
void* sub_00000001405D2040(int nOp, Storage_1405D2040* pSrc, void* pDst);   // 0x00000001405D2040

int sub_0000000140599DF0();   // 0x0000000140599DF0

struct Name_1405D1F30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405D1F30() : pData(nullptr), nSize(0) {}
};
struct Info_1405D1F30
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405D1F30 tName;                        // 0x08

    Info_1405D1F30(int nSignature, int nType, Name_1405D1F30 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1405D1F30 { float x, y, z; bool operator==(const Value_1405D1F30& o) const { return x == o.x && y == o.y && z == o.z; } };
struct Storage_1405D1F30
{
    void* pfManager;                        // 0x00
    Value_1405D1F30* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x00000001405D1F30
void* sub_00000001405D1F30(int nOp, Storage_1405D1F30* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1405D1F30*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D1F30 : (void*)&sub_00000001405D2040;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1405D1F30*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_1405D1F30*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_1405D1F30*>(pDst) = Info_1405D1F30(sub_0000000140599DF0(), sub_0000000140599DF0(), Name_1405D1F30());
        return nullptr;
    }
    }
    return nullptr;
}
