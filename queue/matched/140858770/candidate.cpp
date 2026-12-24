int sub_000000014054BA00();   // 0x000000014054BA00

struct Name_140858770
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140858770() : pData(nullptr), nSize(0) {}
};
struct Info_140858770
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140858770 tName;                          // 0x08

    Info_140858770(int nSignature, int nType, Name_140858770 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140858770
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140858770
void* sub_0000000140858770(int nOp, Storage_140858770* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140858770*>(pDst)->pfManager = (void*)&sub_0000000140858770;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140858770*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140858770*>(pDst) = Info_140858770(sub_000000014054BA00(), sub_000000014054BA00(), Name_140858770());
        return nullptr;
    }
    }
    return nullptr;
}
