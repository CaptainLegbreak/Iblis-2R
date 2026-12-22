struct Storage_140640290;
void* sub_0000000140640290(int nOp, Storage_140640290* pSrc, void* pDst);   // 0x0000000140640290
struct Storage_140640370;
void* sub_0000000140640370(int nOp, Storage_140640370* pSrc, void* pDst);   // 0x0000000140640370

int sub_0000000140638550();   // 0x0000000140638550

struct Name_14063EAA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063EAA0() : pData(nullptr), nSize(0) {}
};
struct Info_14063EAA0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063EAA0 tName;                         // 0x08

    Info_14063EAA0(int nSignature, int nType, Name_14063EAA0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14063EAA0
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
// 0x000000014063EAA0
void* sub_000000014063EAA0(int nOp, Storage_14063EAA0* pSrc, void* pDst)
{
    unsigned long long* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14063EAA0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const unsigned long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14063EAA0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14063EAA0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140640290 : (void*)&sub_0000000140640370;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14063EAA0*>(pDst) = Info_14063EAA0(sub_0000000140638550(), sub_0000000140638550(), Name_14063EAA0());
        return nullptr;
    }
    }
    return nullptr;
}

