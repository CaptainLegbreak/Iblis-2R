int sub_0000000140570B90();   // 0x0000000140570B90

struct Name_14056DDB0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14056DDB0() : pData(nullptr), nSize(0) {}
};
struct Info_14056DDB0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14056DDB0 tName;                          // 0x08

    Info_14056DDB0(int nSignature, int nType, Name_14056DDB0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14056DDB0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014056DDB0
void* sub_000000014056DDB0(int nOp, Storage_14056DDB0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14056DDB0*>(pDst)->pfManager = (void*)&sub_000000014056DDB0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14056DDB0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14056DDB0*>(pDst) = Info_14056DDB0(sub_0000000140570B90(), sub_0000000140570B90(), Name_14056DDB0());
        return nullptr;
    }
    }
    return nullptr;
}
