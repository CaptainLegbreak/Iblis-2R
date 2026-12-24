
int sub_0000000140685B10();   // 0x0000000140685B10

struct Name_14068F880
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068F880() : pData(nullptr), nSize(0) {}
};
struct Info_14068F880
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068F880 tName;                        // 0x08

    Info_14068F880(int nSignature, int nType, Name_14068F880 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_14068F880 { float x, y, z, w; bool operator==(const Value_14068F880& o) const { return x == o.x && y == o.y && z == o.z && w == o.w; } };
struct Storage_14068F880
{
    void* pfManager;                        // 0x00
    Value_14068F880* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x000000014068F880
void* sub_000000014068F880(int nOp, Storage_14068F880* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14068F880*>(pDst)->pfManager = (void*)&sub_000000014068F880;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14068F880*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_14068F880*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_14068F880*>(pDst) = Info_14068F880(sub_0000000140685B10(), sub_0000000140685B10(), Name_14068F880());
        return nullptr;
    }
    }
    return nullptr;
}
