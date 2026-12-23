struct Storage_14063F6B0;
void* sub_000000014063F6B0(int nOp, Storage_14063F6B0* pSrc, void* pDst);   // 0x000000014063F6B0
struct Storage_14063F790;
void* sub_000000014063F790(int nOp, Storage_14063F790* pSrc, void* pDst);   // 0x000000014063F790

int sub_00000001406382B0();   // 0x00000001406382B0

struct Name_14063E210
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063E210() : pData(nullptr), nSize(0) {}
};
struct Info_14063E210
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063E210 tName;                         // 0x08

    Info_14063E210(int nSignature, int nType, Name_14063E210 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14063E210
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

// 0x000000014063E210
void* sub_000000014063E210(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_14063E210* pSrc = (Storage_14063E210*)pAny;
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14063E210*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14063E210*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14063E210*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014063F6B0 : (void*)&sub_000000014063F790;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14063E210*>(pDst) = Info_14063E210(sub_00000001406382B0(), sub_00000001406382B0(), Name_14063E210());
        return nullptr;
    }
    }
    return nullptr;
}

