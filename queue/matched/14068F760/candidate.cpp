struct Storage_14068F880;
void* sub_000000014068F880(int nOp, Storage_14068F880* pSrc, void* pDst);   // 0x000000014068F880

int sub_0000000140685B10();   // 0x0000000140685B10

struct Name_14068F760
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068F760() : pData(nullptr), nSize(0) {}
};
struct Info_14068F760
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068F760 tName;                        // 0x08

    Info_14068F760(int nSignature, int nType, Name_14068F760 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_14068F760 { float x, y, z, w; bool operator==(const Value_14068F760& o) const { return x == o.x && y == o.y && z == o.z && w == o.w; } };
struct Storage_14068F760
{
    void* pfManager;                        // 0x00
    Value_14068F760* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x000000014068F760
void* sub_000000014068F760(int nOp, Storage_14068F760* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14068F760*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014068F760 : (void*)&sub_000000014068F880;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14068F760*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_14068F760*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_14068F760*>(pDst) = Info_14068F760(sub_0000000140685B10(), sub_0000000140685B10(), Name_14068F760());
        return nullptr;
    }
    }
    return nullptr;
}
