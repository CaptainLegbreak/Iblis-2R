struct Storage_1408CAEE0;
void* sub_00000001408CAEE0(int nOp, Storage_1408CAEE0* pSrc, void* pDst);   // 0x00000001408CAEE0
struct Storage_1408CB000;
void* sub_00000001408CB000(int nOp, Storage_1408CB000* pSrc, void* pDst);   // 0x00000001408CB000

int sub_00000001406F57A0();   // 0x00000001406F57A0


struct Name_1408C8260
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C8260() : pData(nullptr), nSize(0) {}
};
struct Info_1408C8260
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C8260 tName;                        // 0x08

    Info_1408C8260(int nSignature, int nType, Name_1408C8260 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1408C8260
{
    float x, y, z, w;
    bool operator==(const Value_1408C8260& o) const { return x == o.x && y == o.y && z == o.z && w == o.w; }
};
struct Storage_1408C8260
{
    void* pfManager;                        // 0x00
    Value_1408C8260 tValue;                      // 0x08
};
struct RefStorage_1408C8260
{
    void* pfManager;                        // 0x00
    Value_1408C8260* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
struct MetaAny_140548580;

// 0x00000001408C8260
void* sub_00000001408C8260(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_1408C8260* pSrc = (Storage_1408C8260*)pAny;
    Value_1408C8260* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1408C8260*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<Value_1408C8260*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1408C8260*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1408C8260*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CAEE0 : (void*)&sub_00000001408CB000;
        return nullptr;
    case 8:
    {

        *static_cast<Info_1408C8260*>(pDst) = Info_1408C8260(sub_00000001406F57A0(), sub_00000001406F57A0(), Name_1408C8260());
        return nullptr;
    }
    }
    return nullptr;
}
