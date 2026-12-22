struct Storage_140700FB0;
void* sub_0000000140700FB0(int nOp, Storage_140700FB0* pSrc, void* pDst);   // 0x0000000140700FB0
struct Storage_140701090;
void* sub_0000000140701090(int nOp, Storage_140701090* pSrc, void* pDst);   // 0x0000000140701090

int sub_000000014053D500();   // 0x000000014053D500


struct Name_1406FE1D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FE1D0() : pData(nullptr), nSize(0) {}
};
struct Info_1406FE1D0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FE1D0 tName;                        // 0x08

    Info_1406FE1D0(int nSignature, int nType, Name_1406FE1D0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1406FE1D0 { float x, y, z; };
struct Storage_1406FE1D0
{
    void* pfManager;                        // 0x00
    Value_1406FE1D0 tValue;                      // 0x08
};
struct RefStorage_1406FE1D0
{
    void* pfManager;                        // 0x00
    Value_1406FE1D0* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x00000001406FE1D0
void* sub_00000001406FE1D0(int nOp, Storage_1406FE1D0* pSrc, void* pDst)
{
    Value_1406FE1D0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FE1D0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1406FE1D0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1406FE1D0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140700FB0 : (void*)&sub_0000000140701090;
        return nullptr;
    case 8:
    {

        *static_cast<Info_1406FE1D0*>(pDst) = Info_1406FE1D0(sub_000000014053D500(), sub_000000014053D500(), Name_1406FE1D0());
        return nullptr;
    }
    }
    return nullptr;
}
