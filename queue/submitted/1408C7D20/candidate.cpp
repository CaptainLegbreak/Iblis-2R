struct Storage_1408CA8F0;
void* sub_00000001408CA8F0(int nOp, Storage_1408CA8F0* pSrc, void* pDst);   // 0x00000001408CA8F0
struct Storage_1408CA9D0;
void* sub_00000001408CA9D0(int nOp, Storage_1408CA9D0* pSrc, void* pDst);   // 0x00000001408CA9D0

int sub_000000014053D6E0();   // 0x000000014053D6E0

struct Name_1408C7D20
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C7D20() : pData(nullptr), nSize(0) {}
};
struct Info_1408C7D20
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C7D20 tName;                   // 0x08

    Info_1408C7D20(int nSignature, int nType, Name_1408C7D20 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1408C7D20
{
    unsigned long long aData[2];            // 0x00
};
struct Storage_1408C7D20
{
    void* pfManager;                        // 0x00
    Value_1408C7D20 tValue;                 // 0x08
};
struct RefStorage_1408C7D20
{
    void* pfManager;                        // 0x00
    Value_1408C7D20* pValue;                // 0x08
};

// The manager of a 16-byte value held in place: copies it (0, 1), compares its address (3), hands out its address
// (4, 5), makes a reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x00000001408C7D20
void* sub_00000001408C7D20(int nOp, Storage_1408C7D20* pSrc, void* pDst)
{
    Value_1408C7D20* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1408C7D20*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1408C7D20*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1408C7D20*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CA8F0 : (void*)&sub_00000001408CA9D0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1408C7D20*>(pDst) = Info_1408C7D20(sub_000000014053D6E0(), sub_000000014053D6E0(), Name_1408C7D20());
        return nullptr;
    }
    }
    return nullptr;
}
