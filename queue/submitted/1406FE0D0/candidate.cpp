struct Storage_140700DC0;
void* sub_0000000140700DC0(int nOp, Storage_140700DC0* pSrc, void* pDst);   // 0x0000000140700DC0
struct Storage_140700EC0;
void* sub_0000000140700EC0(int nOp, Storage_140700EC0* pSrc, void* pDst);   // 0x0000000140700EC0

int sub_00000001406F56E0();   // 0x00000001406F56E0

struct Name_1406FE0D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FE0D0() : pData(nullptr), nSize(0) {}
};
struct Info_1406FE0D0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FE0D0 tName;                         // 0x08

    Info_1406FE0D0(int nSignature, int nType, Name_1406FE0D0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A pair of ints, equal when both are.
struct IntPair_1406FE0D0
{
    int nFirst;
    int nSecond;

    bool operator==(const IntPair_1406FE0D0& tOther) const { return nFirst == tOther.nFirst && nSecond == tOther.nSecond; }
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1406FE0D0
{
    void* pfManager;                        // 0x00
    union
    {
        IntPair_1406FE0D0 tValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased pair of ints stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001406FE0D0
void* sub_00000001406FE0D0(int nOp, Storage_1406FE0D0* pSrc, void* pDst)
{
    IntPair_1406FE0D0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FE0D0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const IntPair_1406FE0D0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FE0D0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FE0D0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140700DC0 : (void*)&sub_0000000140700EC0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FE0D0*>(pDst) = Info_1406FE0D0(sub_00000001406F56E0(), sub_00000001406F56E0(), Name_1406FE0D0());
        return nullptr;
    }
    }
    return nullptr;
}

