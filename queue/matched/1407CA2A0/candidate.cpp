struct Storage_1407CAEE0;
void* sub_00000001407CAEE0(int nOp, Storage_1407CAEE0* pSrc, void* pDst);   // 0x00000001407CAEE0
struct Storage_1407CB010;
void* sub_00000001407CB010(int nOp, Storage_1407CB010* pSrc, void* pDst);   // 0x00000001407CB010

int sub_0000000140561FB0();   // 0x0000000140561FB0
extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4
inline int TypeIndex_1407CA2A0()
{
    static int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}

struct Name_1407CA2A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1407CA2A0() : pData(nullptr), nSize(0) {}
};
struct Info_1407CA2A0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1407CA2A0 tName;                        // 0x08

    Info_1407CA2A0(int nSignature, int nType, Name_1407CA2A0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef short Value_1407CA2A0;
struct Storage_1407CA2A0
{
    void* pfManager;                        // 0x00
    Value_1407CA2A0 tValue;                      // 0x08
};
struct RefStorage_1407CA2A0
{
    void* pfManager;                        // 0x00
    Value_1407CA2A0* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x00000001407CA2A0
void* sub_00000001407CA2A0(int nOp, Storage_1407CA2A0* pSrc, void* pDst)
{
    Value_1407CA2A0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1407CA2A0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1407CA2A0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1407CA2A0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407CAEE0 : (void*)&sub_00000001407CB010;
        return nullptr;
    case 8:
    {
        int nType = TypeIndex_1407CA2A0();
        *static_cast<Info_1407CA2A0*>(pDst) = Info_1407CA2A0(sub_0000000140561FB0(), nType, Name_1407CA2A0());
        return nullptr;
    }
    }
    return nullptr;
}
