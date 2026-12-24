struct Storage_140690E30;
void* sub_0000000140690E30(int nOp, Storage_140690E30* pSrc, void* pDst);   // 0x0000000140690E30
struct Storage_140690F10;
void* sub_0000000140690F10(int nOp, Storage_140690F10* pSrc, void* pDst);   // 0x0000000140690F10

int sub_000000014052C700();   // 0x000000014052C700


struct Name_14068E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068E2D0() : pData(nullptr), nSize(0) {}
};
struct Info_14068E2D0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068E2D0 tName;                        // 0x08

    Info_14068E2D0(int nSignature, int nType, Name_14068E2D0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_14068E2D0 { float x, y, z; };
struct Storage_14068E2D0
{
    void* pfManager;                        // 0x00
    Value_14068E2D0 tValue;                      // 0x08
};
struct RefStorage_14068E2D0
{
    void* pfManager;                        // 0x00
    Value_14068E2D0* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x000000014068E2D0
void* sub_000000014068E2D0(int nOp, Storage_14068E2D0* pSrc, void* pDst)
{
    Value_14068E2D0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068E2D0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_14068E2D0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_14068E2D0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140690E30 : (void*)&sub_0000000140690F10;
        return nullptr;
    case 8:
    {

        *static_cast<Info_14068E2D0*>(pDst) = Info_14068E2D0(sub_000000014052C700(), sub_000000014052C700(), Name_14068E2D0());
        return nullptr;
    }
    }
    return nullptr;
}
