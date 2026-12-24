struct Storage_1408593F0;
void* sub_00000001408593F0(int nOp, Storage_1408593F0* pSrc, void* pDst);   // 0x00000001408593F0
struct Storage_1408594D0;
void* sub_00000001408594D0(int nOp, Storage_1408594D0* pSrc, void* pDst);   // 0x00000001408594D0

int sub_00000001404CEE40();   // 0x00000001404CEE40

struct Name_140856820
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140856820() : pData(nullptr), nSize(0) {}
};
struct Info_140856820
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140856820 tName;                   // 0x08

    Info_140856820(int nSignature, int nType, Name_140856820 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140856820
{
    unsigned long long aData[2];            // 0x00
};
struct Storage_140856820
{
    void* pfManager;                        // 0x00
    Value_140856820 tValue;                 // 0x08
};
struct RefStorage_140856820
{
    void* pfManager;                        // 0x00
    Value_140856820* pValue;                // 0x08
};

// The manager of a 16-byte value held in place: copies it (0, 1), compares its address (3), hands out its address
// (4, 5), makes a reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x0000000140856820
void* sub_0000000140856820(int nOp, Storage_140856820* pSrc, void* pDst)
{
    Value_140856820* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_140856820*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_140856820*>(pDst)->pValue = pValue;
        static_cast<RefStorage_140856820*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408593F0 : (void*)&sub_00000001408594D0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_140856820*>(pDst) = Info_140856820(sub_00000001404CEE40(), sub_00000001404CEE40(), Name_140856820());
        return nullptr;
    }
    }
    return nullptr;
}
