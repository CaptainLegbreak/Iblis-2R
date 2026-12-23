struct Storage_1408F6CE0;
void* sub_00000001408F6CE0(int nOp, Storage_1408F6CE0* pSrc, void* pDst);   // 0x00000001408F6CE0
struct Storage_1408F6DC0;
void* sub_00000001408F6DC0(int nOp, Storage_1408F6DC0* pSrc, void* pDst);   // 0x00000001408F6DC0

int sub_00000001408F4470();   // 0x00000001408F4470

struct Name_1408F6520
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408F6520() : pData(nullptr), nSize(0) {}
};
struct Info_1408F6520
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408F6520 tName;                   // 0x08

    Info_1408F6520(int nSignature, int nType, Name_1408F6520 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1408F6520
{
    unsigned long long aData[2];            // 0x00
};
struct Storage_1408F6520
{
    void* pfManager;                        // 0x00
    Value_1408F6520 tValue;                 // 0x08
};
struct RefStorage_1408F6520
{
    void* pfManager;                        // 0x00
    Value_1408F6520* pValue;                // 0x08
};

// The manager of a 16-byte value held in place: copies it (0, 1), compares its address (3), hands out its address
// (4, 5), makes a reference to it with one of the two reference managers (6, 7) and describes the type (8).
struct MetaAny_140548580;

// 0x00000001408F6520
void* sub_00000001408F6520(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_1408F6520* pSrc = (Storage_1408F6520*)pAny;
    Value_1408F6520* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1408F6520*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1408F6520*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1408F6520*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408F6CE0 : (void*)&sub_00000001408F6DC0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1408F6520*>(pDst) = Info_1408F6520(sub_00000001408F4470(), sub_00000001408F4470(), Name_1408F6520());
        return nullptr;
    }
    }
    return nullptr;
}
