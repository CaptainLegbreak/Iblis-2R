struct Storage_000000014061F900;
struct Storage_14061F900;
void* sub_000000014061F900(int nOp, Storage_14061F900* pSrc, void* pDst);   // 0x000000014061F900

int sub_000000014061F9D0();   // 0x000000014061F9D0

struct Name_14061F660
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14061F660() : pData(nullptr), nSize(0) {}
};
struct Info_14061F660
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14061F660 tName;                          // 0x08

    Info_14061F660(int nSignature, int nType, Name_14061F660 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14061F660
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014061F660
void* sub_000000014061F660(int nOp, Storage_14061F660* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14061F660*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014061F660 : (void*)&sub_000000014061F900;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14061F660*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14061F660*>(pDst) = Info_14061F660(sub_000000014061F9D0(), sub_000000014061F9D0(), Name_14061F660());
        return nullptr;
    }
    }
    return nullptr;
}
