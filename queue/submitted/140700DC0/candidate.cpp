struct Storage_140700EC0;
void* sub_0000000140700EC0(int nOp, Storage_140700EC0* pSrc, void* pDst);   // 0x0000000140700EC0

int sub_00000001406F56E0();   // 0x00000001406F56E0

struct Name_140700DC0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140700DC0() : pData(nullptr), nSize(0) {}
};
struct Info_140700DC0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140700DC0 tName;                        // 0x08

    Info_140700DC0(int nSignature, int nType, Name_140700DC0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140700DC0 { int a, b; bool operator==(const Value_140700DC0& o) const { return a == o.a && b == o.b; } };
struct Storage_140700DC0
{
    void* pfManager;                        // 0x00
    Value_140700DC0* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x0000000140700DC0
void* sub_0000000140700DC0(int nOp, Storage_140700DC0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140700DC0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140700DC0 : (void*)&sub_0000000140700EC0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140700DC0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_140700DC0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_140700DC0*>(pDst) = Info_140700DC0(sub_00000001406F56E0(), sub_00000001406F56E0(), Name_140700DC0());
        return nullptr;
    }
    }
    return nullptr;
}
