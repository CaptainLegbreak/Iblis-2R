struct Storage_140701400;
void* sub_0000000140701400(int nOp, Storage_140701400* pSrc, void* pDst);   // 0x0000000140701400
struct Storage_1407014E0;
void* sub_00000001407014E0(int nOp, Storage_1407014E0* pSrc, void* pDst);   // 0x00000001407014E0

int sub_0000000140599C10();   // 0x0000000140599C10

struct Name_1406FE570
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FE570() : pData(nullptr), nSize(0) {}
};
struct Info_1406FE570
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FE570 tName;                         // 0x08

    Info_1406FE570(int nSignature, int nType, Name_1406FE570 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1406FE570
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
// 0x00000001406FE570
void* sub_00000001406FE570(int nOp, Storage_1406FE570* pSrc, void* pDst)
{
    unsigned long long* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FE570*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const unsigned long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FE570*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FE570*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140701400 : (void*)&sub_00000001407014E0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FE570*>(pDst) = Info_1406FE570(sub_0000000140599C10(), sub_0000000140599C10(), Name_1406FE570());
        return nullptr;
    }
    }
    return nullptr;
}

