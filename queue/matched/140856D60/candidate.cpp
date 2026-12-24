struct Storage_1408599E0;
void* sub_00000001408599E0(int nOp, Storage_1408599E0* pSrc, void* pDst);   // 0x00000001408599E0
struct Storage_140859B00;
void* sub_0000000140859B00(int nOp, Storage_140859B00* pSrc, void* pDst);   // 0x0000000140859B00

int sub_0000000140685B70();   // 0x0000000140685B70


struct Name_140856D60
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140856D60() : pData(nullptr), nSize(0) {}
};
struct Info_140856D60
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140856D60 tName;                        // 0x08

    Info_140856D60(int nSignature, int nType, Name_140856D60 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140856D60
{
    float x, y, z, w;
    bool operator==(const Value_140856D60& o) const { return x == o.x && y == o.y && z == o.z && w == o.w; }
};
struct Storage_140856D60
{
    void* pfManager;                        // 0x00
    Value_140856D60 tValue;                      // 0x08
};
struct RefStorage_140856D60
{
    void* pfManager;                        // 0x00
    Value_140856D60* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
struct MetaAny_1404D9D30;

// 0x0000000140856D60
void* sub_0000000140856D60(int nOp, const MetaAny_1404D9D30* pAny, void* pDst)
{
    Storage_140856D60* pSrc = (Storage_140856D60*)pAny;
    Value_140856D60* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_140856D60*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<Value_140856D60*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_140856D60*>(pDst)->pValue = pValue;
        static_cast<RefStorage_140856D60*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408599E0 : (void*)&sub_0000000140859B00;
        return nullptr;
    case 8:
    {

        *static_cast<Info_140856D60*>(pDst) = Info_140856D60(sub_0000000140685B70(), sub_0000000140685B70(), Name_140856D60());
        return nullptr;
    }
    }
    return nullptr;
}
