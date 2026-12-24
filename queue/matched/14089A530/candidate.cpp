struct Storage_000000014089A8E0;
struct Storage_14089A8E0;
void* sub_000000014089A8E0(int nOp, Storage_14089A8E0* pSrc, void* pDst);   // 0x000000014089A8E0

int sub_000000014052D210();   // 0x000000014052D210

struct Name_14089A530
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14089A530() : pData(nullptr), nSize(0) {}
};
struct Info_14089A530
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14089A530 tName;                          // 0x08

    Info_14089A530(int nSignature, int nType, Name_14089A530 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14089A530
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014089A530
void* sub_000000014089A530(int nOp, Storage_14089A530* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14089A530*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014089A530 : (void*)&sub_000000014089A8E0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14089A530*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14089A530*>(pDst) = Info_14089A530(sub_000000014052D210(), sub_000000014052D210(), Name_14089A530());
        return nullptr;
    }
    }
    return nullptr;
}
