struct Storage_1405D0770;
void* sub_00000001405D0770(int nOp, Storage_1405D0770* pSrc, void* pDst);   // 0x00000001405D0770
struct Storage_1405D0850;
void* sub_00000001405D0850(int nOp, Storage_1405D0850* pSrc, void* pDst);   // 0x00000001405D0850

int sub_00000001405C8B80();   // 0x00000001405C8B80

struct Name_1405CF040
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405CF040() : pData(nullptr), nSize(0) {}
};
struct Info_1405CF040
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405CF040 tName;                         // 0x08

    Info_1405CF040(int nSignature, int nType, Name_1405CF040 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1405CF040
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
// 0x00000001405CF040
void* sub_00000001405CF040(int nOp, Storage_1405CF040* pSrc, void* pDst)
{
    unsigned long long* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1405CF040*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const unsigned long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1405CF040*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1405CF040*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D0770 : (void*)&sub_00000001405D0850;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1405CF040*>(pDst) = Info_1405CF040(sub_00000001405C8B80(), sub_00000001405C8B80(), Name_1405CF040());
        return nullptr;
    }
    }
    return nullptr;
}

