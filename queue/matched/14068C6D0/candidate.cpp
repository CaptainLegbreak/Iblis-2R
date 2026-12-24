struct Storage_14068CE80;
void* sub_000000014068CE80(int nOp, Storage_14068CE80* pSrc, void* pDst);   // 0x000000014068CE80
struct Storage_14068CF60;
void* sub_000000014068CF60(int nOp, Storage_14068CF60* pSrc, void* pDst);   // 0x000000014068CF60

int sub_00000001406859F0();   // 0x00000001406859F0

struct Name_14068C6D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068C6D0() : pData(nullptr), nSize(0) {}
};
struct Info_14068C6D0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068C6D0 tName;                         // 0x08

    Info_14068C6D0(int nSignature, int nType, Name_14068C6D0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14068C6D0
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
// 0x000000014068C6D0
void* sub_000000014068C6D0(int nOp, Storage_14068C6D0* pSrc, void* pDst)
{
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068C6D0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14068C6D0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14068C6D0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014068CE80 : (void*)&sub_000000014068CF60;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14068C6D0*>(pDst) = Info_14068C6D0(sub_00000001406859F0(), sub_00000001406859F0(), Name_14068C6D0());
        return nullptr;
    }
    }
    return nullptr;
}

