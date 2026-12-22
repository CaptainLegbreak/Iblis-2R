struct Storage_1408CB000;
void* sub_00000001408CB000(int nOp, Storage_1408CB000* pSrc, void* pDst);   // 0x00000001408CB000

int sub_00000001406F57A0();   // 0x00000001406F57A0

struct Name_1408CAEE0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408CAEE0() : pData(nullptr), nSize(0) {}
};
struct Info_1408CAEE0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408CAEE0 tName;                        // 0x08

    Info_1408CAEE0(int nSignature, int nType, Name_1408CAEE0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1408CAEE0 { float x, y, z, w; bool operator==(const Value_1408CAEE0& o) const { return x == o.x && y == o.y && z == o.z && w == o.w; } };
struct Storage_1408CAEE0
{
    void* pfManager;                        // 0x00
    Value_1408CAEE0* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x00000001408CAEE0
void* sub_00000001408CAEE0(int nOp, Storage_1408CAEE0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1408CAEE0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CAEE0 : (void*)&sub_00000001408CB000;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1408CAEE0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_1408CAEE0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_1408CAEE0*>(pDst) = Info_1408CAEE0(sub_00000001406F57A0(), sub_00000001406F57A0(), Name_1408CAEE0());
        return nullptr;
    }
    }
    return nullptr;
}
