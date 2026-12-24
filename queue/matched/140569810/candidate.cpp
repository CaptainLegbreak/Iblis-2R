int sub_000000014056AE60();   // 0x000000014056AE60

struct Name_140569810
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140569810() : pData(nullptr), nSize(0) {}
};
struct Info_140569810
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140569810 tName;                          // 0x08

    Info_140569810(int nSignature, int nType, Name_140569810 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140569810
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140569810
void* sub_0000000140569810(int nOp, Storage_140569810* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140569810*>(pDst)->pfManager = (void*)&sub_0000000140569810;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140569810*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140569810*>(pDst) = Info_140569810(sub_000000014056AE60(), sub_000000014056AE60(), Name_140569810());
        return nullptr;
    }
    }
    return nullptr;
}
