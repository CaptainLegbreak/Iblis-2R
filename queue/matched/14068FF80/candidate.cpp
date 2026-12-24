struct Storage_140690060;
void* sub_0000000140690060(int nOp, Storage_140690060* pSrc, void* pDst);   // 0x0000000140690060

int sub_0000000140685990();   // 0x0000000140685990

struct Name_14068FF80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068FF80() : pData(nullptr), nSize(0) {}
};
struct Info_14068FF80
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068FF80 tName;                          // 0x08

    Info_14068FF80(int nSignature, int nType, Name_14068FF80 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14068FF80
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014068FF80
void* sub_000000014068FF80(int nOp, Storage_14068FF80* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14068FF80*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014068FF80 : (void*)&sub_0000000140690060;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14068FF80*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14068FF80*>(pDst) = Info_14068FF80(sub_0000000140685990(), sub_0000000140685990(), Name_14068FF80());
        return nullptr;
    }
    }
    return nullptr;
}
