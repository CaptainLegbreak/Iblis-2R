struct Storage_000000014056CA30;
struct Storage_14056CA30;
void* sub_000000014056CA30(int nOp, Storage_14056CA30* pSrc, void* pDst);   // 0x000000014056CA30

int sub_0000000140571490();   // 0x0000000140571490

struct Name_140564B60
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140564B60() : pData(nullptr), nSize(0) {}
};
struct Info_140564B60
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140564B60 tName;                          // 0x08

    Info_140564B60(int nSignature, int nType, Name_140564B60 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140564B60
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140564B60
void* sub_0000000140564B60(int nOp, Storage_140564B60* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140564B60*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140564B60 : (void*)&sub_000000014056CA30;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140564B60*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140564B60*>(pDst) = Info_140564B60(sub_0000000140571490(), sub_0000000140571490(), Name_140564B60());
        return nullptr;
    }
    }
    return nullptr;
}
