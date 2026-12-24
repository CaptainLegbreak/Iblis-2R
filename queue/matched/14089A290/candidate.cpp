struct Storage_000000014089A670;
struct Storage_14089A670;
void* sub_000000014089A670(int nOp, Storage_14089A670* pSrc, void* pDst);   // 0x000000014089A670

int sub_000000014054B3A0();   // 0x000000014054B3A0

struct Name_14089A290
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14089A290() : pData(nullptr), nSize(0) {}
};
struct Info_14089A290
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14089A290 tName;                          // 0x08

    Info_14089A290(int nSignature, int nType, Name_14089A290 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14089A290
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014089A290
void* sub_000000014089A290(int nOp, Storage_14089A290* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14089A290*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014089A290 : (void*)&sub_000000014089A670;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14089A290*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14089A290*>(pDst) = Info_14089A290(sub_000000014054B3A0(), sub_000000014054B3A0(), Name_14089A290());
        return nullptr;
    }
    }
    return nullptr;
}
