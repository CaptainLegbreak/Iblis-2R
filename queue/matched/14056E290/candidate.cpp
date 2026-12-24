int sub_0000000140570950();   // 0x0000000140570950

struct Name_14056E290
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14056E290() : pData(nullptr), nSize(0) {}
};
struct Info_14056E290
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14056E290 tName;                          // 0x08

    Info_14056E290(int nSignature, int nType, Name_14056E290 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14056E290
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014056E290
void* sub_000000014056E290(int nOp, Storage_14056E290* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14056E290*>(pDst)->pfManager = (void*)&sub_000000014056E290;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14056E290*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14056E290*>(pDst) = Info_14056E290(sub_0000000140570950(), sub_0000000140570950(), Name_14056E290());
        return nullptr;
    }
    }
    return nullptr;
}
