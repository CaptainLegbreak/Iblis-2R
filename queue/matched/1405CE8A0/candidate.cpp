struct Storage_1405CFD40;
void* sub_00000001405CFD40(int nOp, Storage_1405CFD40* pSrc, void* pDst);   // 0x00000001405CFD40
struct Storage_1405CFE20;
void* sub_00000001405CFE20(int nOp, Storage_1405CFE20* pSrc, void* pDst);   // 0x00000001405CFE20

int sub_00000001405C8940();   // 0x00000001405C8940

struct Name_1405CE8A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405CE8A0() : pData(nullptr), nSize(0) {}
};
struct Info_1405CE8A0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405CE8A0 tName;                         // 0x08

    Info_1405CE8A0(int nSignature, int nType, Name_1405CE8A0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1405CE8A0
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
struct MetaAny_1404D9D30;

// 0x00000001405CE8A0
void* sub_00000001405CE8A0(int nOp, const MetaAny_1404D9D30* pAny, void* pDst)
{
    Storage_1405CE8A0* pSrc = (Storage_1405CE8A0*)pAny;
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1405CE8A0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1405CE8A0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1405CE8A0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405CFD40 : (void*)&sub_00000001405CFE20;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1405CE8A0*>(pDst) = Info_1405CE8A0(sub_00000001405C8940(), sub_00000001405C8940(), Name_1405CE8A0());
        return nullptr;
    }
    }
    return nullptr;
}

