struct Storage_140691190;
void* sub_0000000140691190(int nOp, Storage_140691190* pSrc, void* pDst);   // 0x0000000140691190
struct Storage_140691290;
void* sub_0000000140691290(int nOp, Storage_140691290* pSrc, void* pDst);   // 0x0000000140691290

int sub_0000000140685AB0();   // 0x0000000140685AB0

struct Name_14068E4A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068E4A0() : pData(nullptr), nSize(0) {}
};
struct Info_14068E4A0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068E4A0 tName;                         // 0x08

    Info_14068E4A0(int nSignature, int nType, Name_14068E4A0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A pair of ints, equal when both are.
struct IntPair_14068E4A0
{
    int nFirst;
    int nSecond;

    bool operator==(const IntPair_14068E4A0& tOther) const { return nFirst == tOther.nFirst && nSecond == tOther.nSecond; }
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14068E4A0
{
    void* pfManager;                        // 0x00
    union
    {
        IntPair_14068E4A0 tValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased pair of ints stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x000000014068E4A0
void* sub_000000014068E4A0(int nOp, Storage_14068E4A0* pSrc, void* pDst)
{
    IntPair_14068E4A0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068E4A0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const IntPair_14068E4A0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14068E4A0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14068E4A0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140691190 : (void*)&sub_0000000140691290;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14068E4A0*>(pDst) = Info_14068E4A0(sub_0000000140685AB0(), sub_0000000140685AB0(), Name_14068E4A0());
        return nullptr;
    }
    }
    return nullptr;
}

