struct Storage_1407006C0;
void* sub_00000001407006C0(int nOp, Storage_1407006C0* pSrc, void* pDst);   // 0x00000001407006C0
struct Storage_1407007C0;
void* sub_00000001407007C0(int nOp, Storage_1407007C0* pSrc, void* pDst);   // 0x00000001407007C0

int sub_00000001406F5680();   // 0x00000001406F5680


struct Name_1406FDA10
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FDA10() : pData(nullptr), nSize(0) {}
};
struct Info_1406FDA10
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FDA10 tName;                        // 0x08

    Info_1406FDA10(int nSignature, int nType, Name_1406FDA10 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_1406FDA10
{
    float x, y;
    bool operator==(const Value_1406FDA10& o) const { return x == o.x && y == o.y; }
};
struct Storage_1406FDA10
{
    void* pfManager;                        // 0x00
    Value_1406FDA10 tValue;                      // 0x08
};
struct RefStorage_1406FDA10
{
    void* pfManager;                        // 0x00
    Value_1406FDA10* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
struct MetaAny_140548580;

// 0x00000001406FDA10
void* sub_00000001406FDA10(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_1406FDA10* pSrc = (Storage_1406FDA10*)pAny;
    Value_1406FDA10* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FDA10*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<Value_1406FDA10*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1406FDA10*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1406FDA10*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407006C0 : (void*)&sub_00000001407007C0;
        return nullptr;
    case 8:
    {

        *static_cast<Info_1406FDA10*>(pDst) = Info_1406FDA10(sub_00000001406F5680(), sub_00000001406F5680(), Name_1406FDA10());
        return nullptr;
    }
    }
    return nullptr;
}
