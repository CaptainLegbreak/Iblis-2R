struct Storage_1405D0AD0;
void* sub_00000001405D0AD0(int nOp, Storage_1405D0AD0* pSrc, void* pDst);   // 0x00000001405D0AD0
struct Storage_1405D0BB0;
void* sub_00000001405D0BB0(int nOp, Storage_1405D0BB0* pSrc, void* pDst);   // 0x00000001405D0BB0

int sub_00000001405C8C40();   // 0x00000001405C8C40

struct Name_1405CF220
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405CF220() : pData(nullptr), nSize(0) {}
};
struct Info_1405CF220
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405CF220 tName;                         // 0x08

    Info_1405CF220(int nSignature, int nType, Name_1405CF220 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1405CF220
{
    void* pfManager;                        // 0x00
    union
    {
        unsigned long long nValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased unsigned long long stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001405CF220
void* sub_00000001405CF220(int nOp, Storage_1405CF220* pSrc, void* pDst)
{
    unsigned long long* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1405CF220*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const unsigned long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1405CF220*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1405CF220*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D0AD0 : (void*)&sub_00000001405D0BB0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1405CF220*>(pDst) = Info_1405CF220(sub_00000001405C8C40(), sub_00000001405C8C40(), Name_1405CF220());
        return nullptr;
    }
    }
    return nullptr;
}

