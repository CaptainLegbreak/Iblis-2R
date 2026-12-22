struct Storage_1408F6810;
void* sub_00000001408F6810(int nOp, Storage_1408F6810* pSrc, void* pDst);   // 0x00000001408F6810
struct Storage_1408F68F0;
void* sub_00000001408F68F0(int nOp, Storage_1408F68F0* pSrc, void* pDst);   // 0x00000001408F68F0

int sub_00000001408F43B0();   // 0x00000001408F43B0

struct Name_1408F5FF0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408F5FF0() : pData(nullptr), nSize(0) {}
};
struct Info_1408F5FF0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408F5FF0 tName;                        // 0x08

    Info_1408F5FF0(int nSignature, int nType, Name_1408F5FF0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef int Value_1408F5FF0;
struct Storage_1408F5FF0
{
    void* pfManager;                        // 0x00
    Value_1408F5FF0 tValue;                      // 0x08
};
struct RefStorage_1408F5FF0
{
    void* pfManager;                        // 0x00
    Value_1408F5FF0* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x00000001408F5FF0
void* sub_00000001408F5FF0(int nOp, Storage_1408F5FF0* pSrc, void* pDst)
{
    Value_1408F5FF0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1408F5FF0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<Value_1408F5FF0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1408F5FF0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1408F5FF0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408F6810 : (void*)&sub_00000001408F68F0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1408F5FF0*>(pDst) = Info_1408F5FF0(sub_00000001408F43B0(), sub_00000001408F43B0(), Name_1408F5FF0());
        return nullptr;
    }
    }
    return nullptr;
}
