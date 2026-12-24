struct Storage_14085A8A0;
void* sub_000000014085A8A0(int nOp, Storage_14085A8A0* pSrc, void* pDst);   // 0x000000014085A8A0
struct Storage_14085A980;
void* sub_000000014085A980(int nOp, Storage_14085A980* pSrc, void* pDst);   // 0x000000014085A980

int sub_00000001404CEDE0();   // 0x00000001404CEDE0

struct Name_140857BF0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140857BF0() : pData(nullptr), nSize(0) {}
};
struct Info_140857BF0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140857BF0 tName;                        // 0x08

    Info_140857BF0(int nSignature, int nType, Name_140857BF0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140857BF0 { float x, y, z; };
struct Storage_140857BF0
{
    void* pfManager;                        // 0x00
    Value_140857BF0 tValue;                      // 0x08
};
struct RefStorage_140857BF0
{
    void* pfManager;                        // 0x00
    Value_140857BF0* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x0000000140857BF0
void* sub_0000000140857BF0(int nOp, Storage_140857BF0* pSrc, void* pDst)
{
    Value_140857BF0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_140857BF0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_140857BF0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_140857BF0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014085A8A0 : (void*)&sub_000000014085A980;
        return nullptr;
    case 8:
    {
        *static_cast<Info_140857BF0*>(pDst) = Info_140857BF0(sub_00000001404CEDE0(), sub_00000001404CEDE0(), Name_140857BF0());
        return nullptr;
    }
    }
    return nullptr;
}
