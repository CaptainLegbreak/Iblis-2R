
int sub_0000000140685B70();   // 0x0000000140685B70

struct Name_140859B00
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140859B00() : pData(nullptr), nSize(0) {}
};
struct Info_140859B00
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140859B00 tName;                        // 0x08

    Info_140859B00(int nSignature, int nType, Name_140859B00 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140859B00 { float x, y, z, w; bool operator==(const Value_140859B00& o) const { return x == o.x && y == o.y && z == o.z && w == o.w; } };
struct Storage_140859B00
{
    void* pfManager;                        // 0x00
    Value_140859B00* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x0000000140859B00
void* sub_0000000140859B00(int nOp, Storage_140859B00* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140859B00*>(pDst)->pfManager = (void*)&sub_0000000140859B00;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140859B00*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_140859B00*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_140859B00*>(pDst) = Info_140859B00(sub_0000000140685B70(), sub_0000000140685B70(), Name_140859B00());
        return nullptr;
    }
    }
    return nullptr;
}
