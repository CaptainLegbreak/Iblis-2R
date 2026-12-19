struct Storage_000000014054B2F0;
void* sub_000000014054B2F0(int nOp, Storage_000000014054B2F0* pSrc, void* pDst);   // 0x000000014054B2F0

int sub_000000014054B3C0();   // 0x000000014054B3C0

struct Name_14054B210
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14054B210() : pData(nullptr), nSize(0) {}
};
struct Info_14054B210
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14054B210 tName;                          // 0x08

    Info_14054B210(int nSignature, int nType, Name_14054B210 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14054B210
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014054B210
void* sub_000000014054B210(int nOp, Storage_14054B210* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14054B210*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014054B210 : (void*)&sub_000000014054B2F0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14054B210*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14054B210*>(pDst) = Info_14054B210(sub_000000014054B3C0(), sub_000000014054B3C0(), Name_14054B210());
        return nullptr;
    }
    }
    return nullptr;
}
