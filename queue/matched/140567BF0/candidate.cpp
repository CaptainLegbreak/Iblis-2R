int sub_000000014056BAC0();   // 0x000000014056BAC0

struct Name_140567BF0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140567BF0() : pData(nullptr), nSize(0) {}
};
struct Info_140567BF0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140567BF0 tName;                          // 0x08

    Info_140567BF0(int nSignature, int nType, Name_140567BF0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140567BF0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140567BF0
void* sub_0000000140567BF0(int nOp, Storage_140567BF0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140567BF0*>(pDst)->pfManager = (void*)&sub_0000000140567BF0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140567BF0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140567BF0*>(pDst) = Info_140567BF0(sub_000000014056BAC0(), sub_000000014056BAC0(), Name_140567BF0());
        return nullptr;
    }
    }
    return nullptr;
}
