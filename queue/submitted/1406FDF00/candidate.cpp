struct Storage_140700A60;
void* sub_0000000140700A60(int nOp, Storage_140700A60* pSrc, void* pDst);   // 0x0000000140700A60
struct Storage_140700B40;
void* sub_0000000140700B40(int nOp, Storage_140700B40* pSrc, void* pDst);   // 0x0000000140700B40

int sub_000000014059B030();   // 0x000000014059B030

struct Name_1406FDF00
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FDF00() : pData(nullptr), nSize(0) {}
};
struct Info_1406FDF00
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FDF00 tName;                        // 0x08

    Info_1406FDF00(int nSignature, int nType, Name_1406FDF00 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1406FDF00 { float x, y, z; };
struct Storage_1406FDF00
{
    void* pfManager;                        // 0x00
    Value_1406FDF00 tValue;                      // 0x08
};
struct RefStorage_1406FDF00
{
    void* pfManager;                        // 0x00
    Value_1406FDF00* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x00000001406FDF00
void* sub_00000001406FDF00(int nOp, Storage_1406FDF00* pSrc, void* pDst)
{
    Value_1406FDF00* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FDF00*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1406FDF00*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1406FDF00*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140700A60 : (void*)&sub_0000000140700B40;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FDF00*>(pDst) = Info_1406FDF00(sub_000000014059B030(), sub_000000014059B030(), Name_1406FDF00());
        return nullptr;
    }
    }
    return nullptr;
}
