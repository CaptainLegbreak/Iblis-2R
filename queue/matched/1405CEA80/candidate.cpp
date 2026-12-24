struct Storage_1405D00A0;
void* sub_00000001405D00A0(int nOp, Storage_1405D00A0* pSrc, void* pDst);   // 0x00000001405D00A0
struct Storage_1405D0180;
void* sub_00000001405D0180(int nOp, Storage_1405D0180* pSrc, void* pDst);   // 0x00000001405D0180

int sub_00000001405C8A60();   // 0x00000001405C8A60

struct Name_1405CEA80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405CEA80() : pData(nullptr), nSize(0) {}
};
struct Info_1405CEA80
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405CEA80 tName;                         // 0x08

    Info_1405CEA80(int nSignature, int nType, Name_1405CEA80 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1405CEA80
{
    void* pfManager;                        // 0x00
    union
    {
        bool bValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased bool stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
struct MetaAny_1404D9D30;

// 0x00000001405CEA80
void* sub_00000001405CEA80(int nOp, const MetaAny_1404D9D30* pAny, void* pDst)
{
    Storage_1405CEA80* pSrc = (Storage_1405CEA80*)pAny;
    bool* pValue = &pSrc->bValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1405CEA80*>(pDst)->bValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const bool*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1405CEA80*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1405CEA80*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D00A0 : (void*)&sub_00000001405D0180;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1405CEA80*>(pDst) = Info_1405CEA80(sub_00000001405C8A60(), sub_00000001405C8A60(), Name_1405CEA80());
        return nullptr;
    }
    }
    return nullptr;
}

