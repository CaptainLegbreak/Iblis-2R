struct Storage_1406FF850;
void* sub_00000001406FF850(int nOp, Storage_1406FF850* pSrc, void* pDst);   // 0x00000001406FF850
struct Storage_1406FF930;
void* sub_00000001406FF930(int nOp, Storage_1406FF930* pSrc, void* pDst);   // 0x00000001406FF930

int sub_00000001406F58C0();   // 0x00000001406F58C0

struct Name_1406FCFF0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FCFF0() : pData(nullptr), nSize(0) {}
};
struct Info_1406FCFF0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FCFF0 tName;                         // 0x08

    Info_1406FCFF0(int nSignature, int nType, Name_1406FCFF0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1406FCFF0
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

// 0x00000001406FCFF0
void* sub_00000001406FCFF0(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_1406FCFF0* pSrc = (Storage_1406FCFF0*)pAny;
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FCFF0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FCFF0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FCFF0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406FF850 : (void*)&sub_00000001406FF930;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FCFF0*>(pDst) = Info_1406FCFF0(sub_00000001406F58C0(), sub_00000001406F58C0(), Name_1406FCFF0());
        return nullptr;
    }
    }
    return nullptr;
}

