int sub_0000000140685A50();   // 0x0000000140685A50

struct Name_140690A90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    Name_140690A90() : pData(nullptr), nSize(0) {}
};

struct Info_140690A90
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140690A90 tName;                   // 0x08
    Info_140690A90(int nSignature, int nType, Name_140690A90 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};

struct Value_140690A90 { float x, y; bool operator==(const Value_140690A90& o) const { return x == o.x && y == o.y; } };

struct Storage_140690B90
{
    void* pfManager;                        // 0x00
    const Value_140690A90* pValue;          // 0x08
};

// The manager of a value held by const reference: copies the reference (0, 1), compares the value (3), gives no
// mutable pointer (4) but the const one (5), installs itself with the reference (6, 7) and describes the type (8).
// 0x0000000140690B90
void* sub_0000000140690B90(int nOp, Storage_140690B90* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140690B90*>(pDst)->pfManager = (void*)&sub_0000000140690B90;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140690B90*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_140690A90*>(pDst) ? pDst : nullptr;
    case 4:
        return nullptr;
    case 5:
        return (void*)pSrc->pValue;
    case 8:
    {
        *static_cast<Info_140690A90*>(pDst) = Info_140690A90(sub_0000000140685A50(), sub_0000000140685A50(), Name_140690A90());
        return nullptr;
    }
    }
    return nullptr;
}
