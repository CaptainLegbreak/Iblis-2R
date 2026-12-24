int sub_000000014052C220();   // 0x000000014052C220

struct Name_14089A810
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14089A810() : pData(nullptr), nSize(0) {}
};
struct Info_14089A810
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14089A810 tName;                          // 0x08

    Info_14089A810(int nSignature, int nType, Name_14089A810 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14089A810
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014089A810
void* sub_000000014089A810(int nOp, Storage_14089A810* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14089A810*>(pDst)->pfManager = (void*)&sub_000000014089A810;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14089A810*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14089A810*>(pDst) = Info_14089A810(sub_000000014052C220(), sub_000000014052C220(), Name_14089A810());
        return nullptr;
    }
    }
    return nullptr;
}
