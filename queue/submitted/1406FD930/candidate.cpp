struct Storage_140700510;
void* sub_0000000140700510(int nOp, Storage_140700510* pSrc, void* pDst);   // 0x0000000140700510
struct Storage_1407005F0;
void* sub_00000001407005F0(int nOp, Storage_1407005F0* pSrc, void* pDst);   // 0x00000001407005F0

int sub_00000001406F59E0();   // 0x00000001406F59E0

struct Name_1406FD930
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FD930() : pData(nullptr), nSize(0) {}
};
struct Info_1406FD930
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FD930 tName;                         // 0x08

    Info_1406FD930(int nSignature, int nType, Name_1406FD930 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A float wrapped in a struct (no comparison of its own).
struct FloatValue_1406FD930
{
    float fValue;
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1406FD930
{
    void* pfManager;                        // 0x00
    union
    {
        FloatValue_1406FD930 tValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased FloatValue_1406FD930 stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001406FD930
void* sub_00000001406FD930(int nOp, Storage_1406FD930* pSrc, void* pDst)
{
    FloatValue_1406FD930* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FD930*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FD930*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FD930*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140700510 : (void*)&sub_00000001407005F0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FD930*>(pDst) = Info_1406FD930(sub_00000001406F59E0(), sub_00000001406F59E0(), Name_1406FD930());
        return nullptr;
    }
    }
    return nullptr;
}

