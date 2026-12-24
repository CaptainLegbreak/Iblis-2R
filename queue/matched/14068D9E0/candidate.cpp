// The manager of a type-erased value kept in place (a 4-byte value): copies it (0, 1), compares the storage with
// the target (3), hands out its address (4, 5), installs a pointer manager aimed at it (6, 7) and describes the type (8).
struct Storage_1406903C0;
void* sub_00000001406903C0(int nOp, Storage_1406903C0* pSrc, void* pDst);   // 0x00000001406903C0
struct Storage_1406904A0;
void* sub_00000001406904A0(int nOp, Storage_1406904A0* pSrc, void* pDst);   // 0x00000001406904A0

int sub_0000000140685CF0();   // 0x0000000140685CF0

struct Name_14068D9E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068D9E0() : pData(nullptr), nSize(0) {}
};
struct Info_14068D9E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068D9E0 tName;                   // 0x08

    Info_14068D9E0(int nSignature, int nType, Name_14068D9E0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14068D9E0
{
    void* pfManager;                        // 0x00
    union
    {
        int nValue;                         // 0x08
        void* pFunctor;
    };
};

// 0x000000014068D9E0
void* sub_000000014068D9E0(int nOp, Storage_14068D9E0* pSrc, void* pDst)
{
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068D9E0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14068D9E0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14068D9E0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406903C0 : (void*)&sub_00000001406904A0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14068D9E0*>(pDst) = Info_14068D9E0(sub_0000000140685CF0(), sub_0000000140685CF0(), Name_14068D9E0());
        return nullptr;
    }
    }
    return nullptr;
}
