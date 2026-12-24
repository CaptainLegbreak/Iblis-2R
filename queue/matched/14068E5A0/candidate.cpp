struct Storage_140691380;
void* sub_0000000140691380(int nOp, Storage_140691380* pSrc, void* pDst);   // 0x0000000140691380
struct Storage_140691460;
void* sub_0000000140691460(int nOp, Storage_140691460* pSrc, void* pDst);   // 0x0000000140691460

int sub_00000001404CEC60();   // 0x00000001404CEC60

struct Name_14068E5A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068E5A0() : pData(nullptr), nSize(0) {}
};
struct Info_14068E5A0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068E5A0 tName;                        // 0x08

    Info_14068E5A0(int nSignature, int nType, Name_14068E5A0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_14068E5A0 { float x, y, z; };
struct Storage_14068E5A0
{
    void* pfManager;                        // 0x00
    Value_14068E5A0 tValue;                      // 0x08
};
struct RefStorage_14068E5A0
{
    void* pfManager;                        // 0x00
    Value_14068E5A0* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x000000014068E5A0
void* sub_000000014068E5A0(int nOp, Storage_14068E5A0* pSrc, void* pDst)
{
    Value_14068E5A0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068E5A0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_14068E5A0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_14068E5A0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140691380 : (void*)&sub_0000000140691460;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14068E5A0*>(pDst) = Info_14068E5A0(sub_00000001404CEC60(), sub_00000001404CEC60(), Name_14068E5A0());
        return nullptr;
    }
    }
    return nullptr;
}
