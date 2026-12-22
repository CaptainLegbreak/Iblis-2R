struct Storage_14083C1D0;
void* sub_000000014083C1D0(int nOp, Storage_14083C1D0* pSrc, void* pDst);   // 0x000000014083C1D0

int sub_00000001405D0B60();   // 0x00000001405D0B60
extern int g_0000000141F6C978;   // 0x0000000141F6C978
inline int TypeIndex_14083C0A0()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}

struct Name_14083C0A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083C0A0() : pData(nullptr), nSize(0) {}
};
struct Info_14083C0A0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083C0A0 tName;                        // 0x08

    Info_14083C0A0(int nSignature, int nType, Name_14083C0A0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef unsigned long long Value_14083C0A0;
struct Storage_14083C0A0
{
    void* pfManager;                        // 0x00
    Value_14083C0A0* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x000000014083C0A0
void* sub_000000014083C0A0(int nOp, Storage_14083C0A0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14083C0A0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014083C0A0 : (void*)&sub_000000014083C1D0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14083C0A0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        int nType = TypeIndex_14083C0A0();
        *static_cast<Info_14083C0A0*>(pDst) = Info_14083C0A0(sub_00000001405D0B60(), nType, Name_14083C0A0());
        return nullptr;
    }
    }
    return nullptr;
}
