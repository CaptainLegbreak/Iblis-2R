struct Storage_14083C0A0;
void* sub_000000014083C0A0(int nOp, Storage_14083C0A0* pSrc, void* pDst);   // 0x000000014083C0A0
struct Storage_14083C1D0;
void* sub_000000014083C1D0(int nOp, Storage_14083C1D0* pSrc, void* pDst);   // 0x000000014083C1D0

int sub_00000001405D0B60();   // 0x00000001405D0B60
extern int g_0000000141F6C978;   // 0x0000000141F6C978
inline int TypeIndex_14083B460()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}

struct Name_14083B460
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083B460() : pData(nullptr), nSize(0) {}
};
struct Info_14083B460
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083B460 tName;                        // 0x08

    Info_14083B460(int nSignature, int nType, Name_14083B460 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef short Value_14083B460;
struct Storage_14083B460
{
    void* pfManager;                        // 0x00
    Value_14083B460 tValue;                      // 0x08
};
struct RefStorage_14083B460
{
    void* pfManager;                        // 0x00
    Value_14083B460* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x000000014083B460
void* sub_000000014083B460(int nOp, Storage_14083B460* pSrc, void* pDst)
{
    Value_14083B460* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14083B460*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_14083B460*>(pDst)->pValue = pValue;
        static_cast<RefStorage_14083B460*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014083C0A0 : (void*)&sub_000000014083C1D0;
        return nullptr;
    case 8:
    {
        int nType = TypeIndex_14083B460();
        *static_cast<Info_14083B460*>(pDst) = Info_14083B460(sub_00000001405D0B60(), nType, Name_14083B460());
        return nullptr;
    }
    }
    return nullptr;
}
