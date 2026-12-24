// The manager of a type-erased value kept in place (a 4-byte value): copies it (0, 1), compares the storage with
// the target (3), hands out its address (4, 5), installs a pointer manager aimed at it (6, 7) and describes the type (8).
struct Storage_140690650;
void* sub_0000000140690650(int nOp, Storage_140690650* pSrc, void* pDst);   // 0x0000000140690650
struct Storage_140690730;
void* sub_0000000140690730(int nOp, Storage_140690730* pSrc, void* pDst);   // 0x0000000140690730

int sub_0000000140685D50();   // 0x0000000140685D50

struct Name_14068DB70
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068DB70() : pData(nullptr), nSize(0) {}
};
struct Info_14068DB70
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068DB70 tName;                   // 0x08

    Info_14068DB70(int nSignature, int nType, Name_14068DB70 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14068DB70
{
    void* pfManager;                        // 0x00
    union
    {
        int nValue;                         // 0x08
        void* pFunctor;
    };
};

// 0x000000014068DB70
void* sub_000000014068DB70(int nOp, Storage_14068DB70* pSrc, void* pDst)
{
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068DB70*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14068DB70*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14068DB70*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140690650 : (void*)&sub_0000000140690730;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14068DB70*>(pDst) = Info_14068DB70(sub_0000000140685D50(), sub_0000000140685D50(), Name_14068DB70());
        return nullptr;
    }
    }
    return nullptr;
}
