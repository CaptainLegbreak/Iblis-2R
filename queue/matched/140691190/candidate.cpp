struct Storage_140691290;
void* sub_0000000140691290(int nOp, Storage_140691290* pSrc, void* pDst);   // 0x0000000140691290

int sub_0000000140685AB0();   // 0x0000000140685AB0

struct Name_140691190
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140691190() : pData(nullptr), nSize(0) {}
};
struct Info_140691190
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140691190 tName;                        // 0x08

    Info_140691190(int nSignature, int nType, Name_140691190 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140691190 { int a, b; bool operator==(const Value_140691190& o) const { return a == o.a && b == o.b; } };
struct Storage_140691190
{
    void* pfManager;                        // 0x00
    Value_140691190* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x0000000140691190
void* sub_0000000140691190(int nOp, Storage_140691190* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140691190*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140691190 : (void*)&sub_0000000140691290;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140691190*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_140691190*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_140691190*>(pDst) = Info_140691190(sub_0000000140685AB0(), sub_0000000140685AB0(), Name_140691190());
        return nullptr;
    }
    }
    return nullptr;
}
