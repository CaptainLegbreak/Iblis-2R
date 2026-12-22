struct Storage_1407007C0;
void* sub_00000001407007C0(int nOp, Storage_1407007C0* pSrc, void* pDst);   // 0x00000001407007C0

int sub_00000001406F5680();   // 0x00000001406F5680

struct Name_1407006C0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1407006C0() : pData(nullptr), nSize(0) {}
};
struct Info_1407006C0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1407006C0 tName;                        // 0x08

    Info_1407006C0(int nSignature, int nType, Name_1407006C0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1407006C0 { float x, y; bool operator==(const Value_1407006C0& o) const { return x == o.x && y == o.y; } };
struct Storage_1407006C0
{
    void* pfManager;                        // 0x00
    Value_1407006C0* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x00000001407006C0
void* sub_00000001407006C0(int nOp, Storage_1407006C0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1407006C0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407006C0 : (void*)&sub_00000001407007C0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1407006C0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_1407006C0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_1407006C0*>(pDst) = Info_1407006C0(sub_00000001406F5680(), sub_00000001406F5680(), Name_1407006C0());
        return nullptr;
    }
    }
    return nullptr;
}
