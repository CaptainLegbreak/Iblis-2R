struct Storage_000000014057F220;
struct Storage_14057F220;
void* sub_000000014057F220(int nOp, Storage_14057F220* pSrc, void* pDst);   // 0x000000014057F220

int sub_000000014057EB80();   // 0x000000014057EB80

struct Name_14057F140
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14057F140() : pData(nullptr), nSize(0) {}
};
struct Info_14057F140
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14057F140 tName;                          // 0x08

    Info_14057F140(int nSignature, int nType, Name_14057F140 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14057F140
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014057F140
void* sub_000000014057F140(int nOp, Storage_14057F140* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14057F140*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014057F140 : (void*)&sub_000000014057F220;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14057F140*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14057F140*>(pDst) = Info_14057F140(sub_000000014057EB80(), sub_000000014057EB80(), Name_14057F140());
        return nullptr;
    }
    }
    return nullptr;
}
