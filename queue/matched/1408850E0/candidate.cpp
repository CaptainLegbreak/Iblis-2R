struct Storage_1408858A0;
void* sub_00000001408858A0(int nOp, Storage_1408858A0* pSrc, void* pDst);   // 0x00000001408858A0
struct Storage_140885980;
void* sub_0000000140885980(int nOp, Storage_140885980* pSrc, void* pDst);   // 0x0000000140885980

int sub_0000000140883040();   // 0x0000000140883040

struct Name_1408850E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408850E0() : pData(nullptr), nSize(0) {}
};
struct Info_1408850E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408850E0 tName;                   // 0x08

    Info_1408850E0(int nSignature, int nType, Name_1408850E0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1408850E0
{
    unsigned long long aData[2];            // 0x00
};
struct Storage_1408850E0
{
    void* pfManager;                        // 0x00
    Value_1408850E0 tValue;                 // 0x08
};
struct RefStorage_1408850E0
{
    void* pfManager;                        // 0x00
    Value_1408850E0* pValue;                // 0x08
};

// The manager of a 16-byte value held in place: copies it (0, 1), compares its address (3), hands out its address
// (4, 5), makes a reference to it with one of the two reference managers (6, 7) and describes the type (8).
struct MetaAny_1404D9D30;

// 0x00000001408850E0
void* sub_00000001408850E0(int nOp, const MetaAny_1404D9D30* pAny, void* pDst)
{
    Storage_1408850E0* pSrc = (Storage_1408850E0*)pAny;
    Value_1408850E0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1408850E0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1408850E0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1408850E0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408858A0 : (void*)&sub_0000000140885980;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1408850E0*>(pDst) = Info_1408850E0(sub_0000000140883040(), sub_0000000140883040(), Name_1408850E0());
        return nullptr;
    }
    }
    return nullptr;
}
