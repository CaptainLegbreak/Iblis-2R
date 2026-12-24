struct Storage_000000014085AD20;
struct Storage_14085AD20;
void* sub_000000014085AD20(int nOp, Storage_14085AD20* pSrc, void* pDst);   // 0x000000014085AD20

int sub_000000014085B640();   // 0x000000014085B640

struct Name_140858A90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140858A90() : pData(nullptr), nSize(0) {}
};
struct Info_140858A90
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140858A90 tName;                          // 0x08

    Info_140858A90(int nSignature, int nType, Name_140858A90 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140858A90
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140858A90
void* sub_0000000140858A90(int nOp, Storage_140858A90* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140858A90*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140858A90 : (void*)&sub_000000014085AD20;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140858A90*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140858A90*>(pDst) = Info_140858A90(sub_000000014085B640(), sub_000000014085B640(), Name_140858A90());
        return nullptr;
    }
    }
    return nullptr;
}
