struct Storage_14063FA10;
void* sub_000000014063FA10(int nOp, Storage_14063FA10* pSrc, void* pDst);   // 0x000000014063FA10
struct Storage_14063FAF0;
void* sub_000000014063FAF0(int nOp, Storage_14063FAF0* pSrc, void* pDst);   // 0x000000014063FAF0

int sub_00000001406383D0();   // 0x00000001406383D0

struct Name_14063E3F0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063E3F0() : pData(nullptr), nSize(0) {}
};
struct Info_14063E3F0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063E3F0 tName;                         // 0x08

    Info_14063E3F0(int nSignature, int nType, Name_14063E3F0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14063E3F0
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
struct MetaAny_140548580;

// 0x000000014063E3F0
void* sub_000000014063E3F0(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_14063E3F0* pSrc = (Storage_14063E3F0*)pAny;
    bool* pValue = &pSrc->bValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14063E3F0*>(pDst)->bValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const bool*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14063E3F0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14063E3F0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014063FA10 : (void*)&sub_000000014063FAF0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14063E3F0*>(pDst) = Info_14063E3F0(sub_00000001406383D0(), sub_00000001406383D0(), Name_14063E3F0());
        return nullptr;
    }
    }
    return nullptr;
}

