struct Storage_1407CB570;
void* sub_00000001407CB570(int nOp, Storage_1407CB570* pSrc, void* pDst);   // 0x00000001407CB570
struct Storage_1407CB650;
void* sub_00000001407CB650(int nOp, Storage_1407CB650* pSrc, void* pDst);   // 0x00000001407CB650

int sub_00000001407C3F80();   // 0x00000001407C3F80

struct Name_1407CA880
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1407CA880() : pData(nullptr), nSize(0) {}
};
struct Info_1407CA880
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1407CA880 tName;                        // 0x08

    Info_1407CA880(int nSignature, int nType, Name_1407CA880 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef int Value_1407CA880;
struct Storage_1407CA880
{
    void* pfManager;                        // 0x00
    Value_1407CA880 tValue;                      // 0x08
};
struct RefStorage_1407CA880
{
    void* pfManager;                        // 0x00
    Value_1407CA880* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x00000001407CA880
void* sub_00000001407CA880(int nOp, Storage_1407CA880* pSrc, void* pDst)
{
    Value_1407CA880* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1407CA880*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1407CA880*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1407CA880*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407CB570 : (void*)&sub_00000001407CB650;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1407CA880*>(pDst) = Info_1407CA880(sub_00000001407C3F80(), sub_00000001407C3F80(), Name_1407CA880());
        return nullptr;
    }
    }
    return nullptr;
}
