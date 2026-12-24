struct Storage_000000014056CBD0;
struct Storage_14056CBD0;
void* sub_000000014056CBD0(int nOp, Storage_14056CBD0* pSrc, void* pDst);   // 0x000000014056CBD0

int sub_00000001405713D0();   // 0x00000001405713D0

struct Name_140564D20
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140564D20() : pData(nullptr), nSize(0) {}
};
struct Info_140564D20
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140564D20 tName;                          // 0x08

    Info_140564D20(int nSignature, int nType, Name_140564D20 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140564D20
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140564D20
void* sub_0000000140564D20(int nOp, Storage_140564D20* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140564D20*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140564D20 : (void*)&sub_000000014056CBD0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140564D20*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140564D20*>(pDst) = Info_140564D20(sub_00000001405713D0(), sub_00000001405713D0(), Name_140564D20());
        return nullptr;
    }
    }
    return nullptr;
}
