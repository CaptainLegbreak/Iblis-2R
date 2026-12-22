struct Storage_1408C9D40;
void* sub_00000001408C9D40(int nOp, Storage_1408C9D40* pSrc, void* pDst);   // 0x00000001408C9D40
struct Storage_1408C9E70;
void* sub_00000001408C9E70(int nOp, Storage_1408C9E70* pSrc, void* pDst);   // 0x00000001408C9E70

int sub_00000001405D0BC0();   // 0x00000001405D0BC0
extern int g_0000000141F6C978;   // 0x0000000141F6C978
inline int TypeIndex_1408C72A0()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}

struct Name_1408C72A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C72A0() : pData(nullptr), nSize(0) {}
};
struct Info_1408C72A0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C72A0 tName;                        // 0x08

    Info_1408C72A0(int nSignature, int nType, Name_1408C72A0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef char Value_1408C72A0;
struct Storage_1408C72A0
{
    void* pfManager;                        // 0x00
    Value_1408C72A0 tValue;                      // 0x08
};
struct RefStorage_1408C72A0
{
    void* pfManager;                        // 0x00
    Value_1408C72A0* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x00000001408C72A0
void* sub_00000001408C72A0(int nOp, Storage_1408C72A0* pSrc, void* pDst)
{
    Value_1408C72A0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1408C72A0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1408C72A0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1408C72A0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C9D40 : (void*)&sub_00000001408C9E70;
        return nullptr;
    case 8:
    {
        int nType = TypeIndex_1408C72A0();
        *static_cast<Info_1408C72A0*>(pDst) = Info_1408C72A0(sub_00000001405D0BC0(), nType, Name_1408C72A0());
        return nullptr;
    }
    }
    return nullptr;
}
