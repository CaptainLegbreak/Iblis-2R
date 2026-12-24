struct Storage_14085A340;
void* sub_000000014085A340(int nOp, Storage_14085A340* pSrc, void* pDst);   // 0x000000014085A340

int sub_00000001408441E0();   // 0x00000001408441E0
extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4
inline int TypeIndex_14085A210()
{
    static int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}

struct Name_14085A210
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14085A210() : pData(nullptr), nSize(0) {}
};
struct Info_14085A210
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14085A210 tName;                        // 0x08

    Info_14085A210(int nSignature, int nType, Name_14085A210 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef unsigned long long Value_14085A210;
struct Storage_14085A210
{
    void* pfManager;                        // 0x00
    Value_14085A210* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x000000014085A210
void* sub_000000014085A210(int nOp, Storage_14085A210* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14085A210*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014085A210 : (void*)&sub_000000014085A340;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14085A210*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        int nType = TypeIndex_14085A210();
        *static_cast<Info_14085A210*>(pDst) = Info_14085A210(sub_00000001408441E0(), nType, Name_14085A210());
        return nullptr;
    }
    }
    return nullptr;
}
