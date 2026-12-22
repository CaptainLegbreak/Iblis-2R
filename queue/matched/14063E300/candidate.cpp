struct Storage_14063F860;
void* sub_000000014063F860(int nOp, Storage_14063F860* pSrc, void* pDst);   // 0x000000014063F860
struct Storage_14063F940;
void* sub_000000014063F940(int nOp, Storage_14063F940* pSrc, void* pDst);   // 0x000000014063F940

int sub_0000000140638310();   // 0x0000000140638310

struct Name_14063E300
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063E300() : pData(nullptr), nSize(0) {}
};
struct Info_14063E300
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063E300 tName;                         // 0x08

    Info_14063E300(int nSignature, int nType, Name_14063E300 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14063E300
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
// 0x000000014063E300
void* sub_000000014063E300(int nOp, Storage_14063E300* pSrc, void* pDst)
{
    bool* pValue = &pSrc->bValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14063E300*>(pDst)->bValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const bool*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14063E300*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14063E300*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014063F860 : (void*)&sub_000000014063F940;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14063E300*>(pDst) = Info_14063E300(sub_0000000140638310(), sub_0000000140638310(), Name_14063E300());
        return nullptr;
    }
    }
    return nullptr;
}

