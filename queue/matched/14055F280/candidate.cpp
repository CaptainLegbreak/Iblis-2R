struct Storage_0000000140568D10;
struct Storage_140568D10;
void* sub_0000000140568D10(int nOp, Storage_140568D10* pSrc, void* pDst);   // 0x0000000140568D10

int sub_000000014056B340();   // 0x000000014056B340

struct Name_14055F280
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14055F280() : pData(nullptr), nSize(0) {}
};
struct Info_14055F280
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14055F280 tName;                          // 0x08

    Info_14055F280(int nSignature, int nType, Name_14055F280 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14055F280
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014055F280
void* sub_000000014055F280(int nOp, Storage_14055F280* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14055F280*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014055F280 : (void*)&sub_0000000140568D10;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14055F280*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14055F280*>(pDst) = Info_14055F280(sub_000000014056B340(), sub_000000014056B340(), Name_14055F280());
        return nullptr;
    }
    }
    return nullptr;
}
