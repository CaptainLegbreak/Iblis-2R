struct Storage_1406FF4B0;
void* sub_00000001406FF4B0(int nOp, Storage_1406FF4B0* pSrc, void* pDst);   // 0x00000001406FF4B0

int sub_00000001406F5740();   // 0x00000001406F5740

struct Name_1406FF390
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FF390() : pData(nullptr), nSize(0) {}
};
struct Info_1406FF390
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FF390 tName;                        // 0x08

    Info_1406FF390(int nSignature, int nType, Name_1406FF390 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1406FF390 { float x, y, z, w; bool operator==(const Value_1406FF390& o) const { return x == o.x && y == o.y && z == o.z && w == o.w; } };
struct Storage_1406FF390
{
    void* pfManager;                        // 0x00
    Value_1406FF390* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x00000001406FF390
void* sub_00000001406FF390(int nOp, Storage_1406FF390* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1406FF390*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406FF390 : (void*)&sub_00000001406FF4B0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1406FF390*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_1406FF390*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_1406FF390*>(pDst) = Info_1406FF390(sub_00000001406F5740(), sub_00000001406F5740(), Name_1406FF390());
        return nullptr;
    }
    }
    return nullptr;
}
