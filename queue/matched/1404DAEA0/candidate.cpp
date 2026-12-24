
int sub_00000001404D9AB0();   // 0x00000001404D9AB0

struct Name_1404DAEA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1404DAEA0() : pData(nullptr), nSize(0) {}
};
struct Info_1404DAEA0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1404DAEA0 tName;                        // 0x08

    Info_1404DAEA0(int nSignature, int nType, Name_1404DAEA0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1404DAEA0 { float x; bool operator==(const Value_1404DAEA0& o) const { return x == o.x; } };
struct Storage_1404DAEA0
{
    void* pfManager;                        // 0x00
    Value_1404DAEA0* pValue;                     // 0x08
};

// The manager of a value held by const reference: copies the reference (0, 1), compares the value (3), hands out the
// const pointer (5 only), installs itself with the reference (6, 7) and describes the type (8).
// 0x00000001404DAEA0
void* sub_00000001404DAEA0(int nOp, Storage_1404DAEA0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1404DAEA0*>(pDst)->pfManager = (void*)&sub_00000001404DAEA0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1404DAEA0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_1404DAEA0*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_1404DAEA0*>(pDst) = Info_1404DAEA0(sub_00000001404D9AB0(), sub_00000001404D9AB0(), Name_1404DAEA0());
        return nullptr;
    }
    }
    return nullptr;
}
