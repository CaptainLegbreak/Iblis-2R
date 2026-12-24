struct Storage_14068FC20;
void* sub_000000014068FC20(int nOp, Storage_14068FC20* pSrc, void* pDst);   // 0x000000014068FC20
struct Storage_14068FD00;
void* sub_000000014068FD00(int nOp, Storage_14068FD00* pSrc, void* pDst);   // 0x000000014068FD00

int sub_0000000140685C90();   // 0x0000000140685C90

struct Name_14068D3C0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068D3C0() : pData(nullptr), nSize(0) {}
};
struct Info_14068D3C0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068D3C0 tName;                         // 0x08

    Info_14068D3C0(int nSignature, int nType, Name_14068D3C0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14068D3C0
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

// 0x000000014068D3C0
void* sub_000000014068D3C0(int nOp, const MetaAny_1404D9D30* pAny, void* pDst)
{
    Storage_14068D3C0* pSrc = (Storage_14068D3C0*)pAny;
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068D3C0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14068D3C0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14068D3C0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014068FC20 : (void*)&sub_000000014068FD00;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14068D3C0*>(pDst) = Info_14068D3C0(sub_0000000140685C90(), sub_0000000140685C90(), Name_14068D3C0());
        return nullptr;
    }
    }
    return nullptr;
}

