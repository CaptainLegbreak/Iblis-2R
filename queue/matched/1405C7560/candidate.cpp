struct Storage_1405D2500;
void* sub_00000001405D2500(int nOp, Storage_1405D2500* pSrc, void* pDst);   // 0x00000001405D2500
struct Storage_1405D25E0;
void* sub_00000001405D25E0(int nOp, Storage_1405D25E0* pSrc, void* pDst);   // 0x00000001405D25E0

int sub_0000000140599EB0();   // 0x0000000140599EB0

struct Name_1405C7560
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405C7560() : pData(nullptr), nSize(0) {}
};
struct Info_1405C7560
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405C7560 tName;                         // 0x08

    Info_1405C7560(int nSignature, int nType, Name_1405C7560 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1405C7560
{
    void* pfManager;                        // 0x00
    union
    {
        int nValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased int stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
struct MetaAny_140548580;

// 0x00000001405C7560
void* sub_00000001405C7560(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_1405C7560* pSrc = (Storage_1405C7560*)pAny;
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1405C7560*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1405C7560*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1405C7560*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D2500 : (void*)&sub_00000001405D25E0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1405C7560*>(pDst) = Info_1405C7560(sub_0000000140599EB0(), sub_0000000140599EB0(), Name_1405C7560());
        return nullptr;
    }
    }
    return nullptr;
}

