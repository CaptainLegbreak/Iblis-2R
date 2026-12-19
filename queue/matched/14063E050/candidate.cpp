struct Storage_000000014063F510;
struct Storage_14063F510;
void* sub_000000014063F510(int nOp, Storage_14063F510* pSrc, void* pDst);   // 0x000000014063F510

int sub_00000001406413A0();   // 0x00000001406413A0

struct Name_14063E050
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063E050() : pData(nullptr), nSize(0) {}
};
struct Info_14063E050
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063E050 tName;                          // 0x08

    Info_14063E050(int nSignature, int nType, Name_14063E050 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14063E050
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014063E050
void* sub_000000014063E050(int nOp, Storage_14063E050* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14063E050*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014063E050 : (void*)&sub_000000014063F510;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14063E050*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14063E050*>(pDst) = Info_14063E050(sub_00000001406413A0(), sub_00000001406413A0(), Name_14063E050());
        return nullptr;
    }
    }
    return nullptr;
}
