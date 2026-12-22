struct Storage_1408C9E70;
void* sub_00000001408C9E70(int nOp, Storage_1408C9E70* pSrc, void* pDst);   // 0x00000001408C9E70

int sub_00000001405D0BC0();   // 0x00000001405D0BC0
extern int g_0000000141F6C978;   // 0x0000000141F6C978
inline int TypeIndex_1408C9D40()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}

struct Name_1408C9D40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C9D40() : pData(nullptr), nSize(0) {}
};
struct Info_1408C9D40
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C9D40 tName;                        // 0x08

    Info_1408C9D40(int nSignature, int nType, Name_1408C9D40 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef unsigned long long Value_1408C9D40;
struct Storage_1408C9D40
{
    void* pfManager;                        // 0x00
    Value_1408C9D40* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x00000001408C9D40
void* sub_00000001408C9D40(int nOp, Storage_1408C9D40* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1408C9D40*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C9D40 : (void*)&sub_00000001408C9E70;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1408C9D40*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        int nType = TypeIndex_1408C9D40();
        *static_cast<Info_1408C9D40*>(pDst) = Info_1408C9D40(sub_00000001405D0BC0(), nType, Name_1408C9D40());
        return nullptr;
    }
    }
    return nullptr;
}
