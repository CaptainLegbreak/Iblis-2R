struct Storage_1406908E0;
void* sub_00000001406908E0(int nOp, Storage_1406908E0* pSrc, void* pDst);   // 0x00000001406908E0
struct Storage_1406909C0;
void* sub_00000001406909C0(int nOp, Storage_1406909C0* pSrc, void* pDst);   // 0x00000001406909C0

int sub_0000000140685DB0();   // 0x0000000140685DB0

struct Name_14068DD00
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068DD00() : pData(nullptr), nSize(0) {}
};
struct Info_14068DD00
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068DD00 tName;                         // 0x08

    Info_14068DD00(int nSignature, int nType, Name_14068DD00 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A float wrapped in a struct (no comparison of its own).
struct FloatValue_14068DD00
{
    float fValue;
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14068DD00
{
    void* pfManager;                        // 0x00
    union
    {
        FloatValue_14068DD00 tValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased FloatValue_14068DD00 stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x000000014068DD00
void* sub_000000014068DD00(int nOp, Storage_14068DD00* pSrc, void* pDst)
{
    FloatValue_14068DD00* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068DD00*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14068DD00*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14068DD00*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406908E0 : (void*)&sub_00000001406909C0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14068DD00*>(pDst) = Info_14068DD00(sub_0000000140685DB0(), sub_0000000140685DB0(), Name_14068DD00());
        return nullptr;
    }
    }
    return nullptr;
}

