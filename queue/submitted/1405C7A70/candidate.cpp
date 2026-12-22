struct Storage_1405D2860;
void* sub_00000001405D2860(int nOp, Storage_1405D2860* pSrc, void* pDst);   // 0x00000001405D2860
struct Storage_1405D2940;
void* sub_00000001405D2940(int nOp, Storage_1405D2940* pSrc, void* pDst);   // 0x00000001405D2940

int sub_000000014054B0B0();   // 0x000000014054B0B0

struct Name_1405C7A70
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405C7A70() : pData(nullptr), nSize(0) {}
};
struct Info_1405C7A70
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405C7A70 tName;                         // 0x08

    Info_1405C7A70(int nSignature, int nType, Name_1405C7A70 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A float wrapped in a struct (no comparison of its own).
struct FloatValue_1405C7A70
{
    float fValue;
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1405C7A70
{
    void* pfManager;                        // 0x00
    union
    {
        FloatValue_1405C7A70 tValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased FloatValue_1405C7A70 stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001405C7A70
void* sub_00000001405C7A70(int nOp, Storage_1405C7A70* pSrc, void* pDst)
{
    FloatValue_1405C7A70* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1405C7A70*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1405C7A70*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1405C7A70*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D2860 : (void*)&sub_00000001405D2940;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1405C7A70*>(pDst) = Info_1405C7A70(sub_000000014054B0B0(), sub_000000014054B0B0(), Name_1405C7A70());
        return nullptr;
    }
    }
    return nullptr;
}

