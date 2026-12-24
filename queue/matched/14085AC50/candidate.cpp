int sub_000000014085B6A0();   // 0x000000014085B6A0

struct Name_14085AC50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14085AC50() : pData(nullptr), nSize(0) {}
};
struct Info_14085AC50
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14085AC50 tName;                          // 0x08

    Info_14085AC50(int nSignature, int nType, Name_14085AC50 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14085AC50
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014085AC50
void* sub_000000014085AC50(int nOp, Storage_14085AC50* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14085AC50*>(pDst)->pfManager = (void*)&sub_000000014085AC50;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14085AC50*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14085AC50*>(pDst) = Info_14085AC50(sub_000000014085B6A0(), sub_000000014085B6A0(), Name_14085AC50());
        return nullptr;
    }
    }
    return nullptr;
}
