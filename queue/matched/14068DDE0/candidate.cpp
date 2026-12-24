struct Storage_140690A90;
void* sub_0000000140690A90(int nOp, Storage_140690A90* pSrc, void* pDst);   // 0x0000000140690A90
struct Storage_140690B90;
void* sub_0000000140690B90(int nOp, Storage_140690B90* pSrc, void* pDst);   // 0x0000000140690B90

int sub_0000000140685A50();   // 0x0000000140685A50


struct Name_14068DDE0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068DDE0() : pData(nullptr), nSize(0) {}
};
struct Info_14068DDE0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068DDE0 tName;                        // 0x08

    Info_14068DDE0(int nSignature, int nType, Name_14068DDE0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_14068DDE0
{
    float x, y;
    bool operator==(const Value_14068DDE0& o) const { return x == o.x && y == o.y; }
};
struct Storage_14068DDE0
{
    void* pfManager;                        // 0x00
    Value_14068DDE0 tValue;                      // 0x08
};
struct RefStorage_14068DDE0
{
    void* pfManager;                        // 0x00
    Value_14068DDE0* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
struct MetaAny_1404D9D30;

// 0x000000014068DDE0
void* sub_000000014068DDE0(int nOp, const MetaAny_1404D9D30* pAny, void* pDst)
{
    Storage_14068DDE0* pSrc = (Storage_14068DDE0*)pAny;
    Value_14068DDE0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068DDE0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<Value_14068DDE0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_14068DDE0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_14068DDE0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140690A90 : (void*)&sub_0000000140690B90;
        return nullptr;
    case 8:
    {

        *static_cast<Info_14068DDE0*>(pDst) = Info_14068DDE0(sub_0000000140685A50(), sub_0000000140685A50(), Name_14068DDE0());
        return nullptr;
    }
    }
    return nullptr;
}
