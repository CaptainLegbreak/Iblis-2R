struct Storage_140640DB0;
void* sub_0000000140640DB0(int nOp, Storage_140640DB0* pSrc, void* pDst);   // 0x0000000140640DB0
struct Storage_140640E90;
void* sub_0000000140640E90(int nOp, Storage_140640E90* pSrc, void* pDst);   // 0x0000000140640E90

int sub_00000001406380D0();   // 0x00000001406380D0

struct Name_14063F120
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063F120() : pData(nullptr), nSize(0) {}
};
struct Info_14063F120
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063F120 tName;                         // 0x08

    Info_14063F120(int nSignature, int nType, Name_14063F120 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14063F120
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
// 0x000000014063F120
void* sub_000000014063F120(int nOp, Storage_14063F120* pSrc, void* pDst)
{
    unsigned long long* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14063F120*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const unsigned long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14063F120*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14063F120*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140640DB0 : (void*)&sub_0000000140640E90;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14063F120*>(pDst) = Info_14063F120(sub_00000001406380D0(), sub_00000001406380D0(), Name_14063F120());
        return nullptr;
    }
    }
    return nullptr;
}

