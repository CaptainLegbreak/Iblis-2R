struct Storage_000000014085B130;
struct Storage_14085B130;
void* sub_000000014085B130(int nOp, Storage_14085B130* pSrc, void* pDst);   // 0x000000014085B130

int sub_000000014085B460();   // 0x000000014085B460

struct Name_140859EA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140859EA0() : pData(nullptr), nSize(0) {}
};
struct Info_140859EA0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140859EA0 tName;                          // 0x08

    Info_140859EA0(int nSignature, int nType, Name_140859EA0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140859EA0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140859EA0
void* sub_0000000140859EA0(int nOp, Storage_140859EA0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140859EA0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140859EA0 : (void*)&sub_000000014085B130;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140859EA0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140859EA0*>(pDst) = Info_140859EA0(sub_000000014085B460(), sub_000000014085B460(), Name_140859EA0());
        return nullptr;
    }
    }
    return nullptr;
}
