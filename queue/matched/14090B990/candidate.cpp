struct Storage_000000014090BD60;
struct Storage_14090BD60;
void* sub_000000014090BD60(int nOp, Storage_14090BD60* pSrc, void* pDst);   // 0x000000014090BD60

int sub_00000001405BA470();   // 0x00000001405BA470

struct Name_14090B990
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14090B990() : pData(nullptr), nSize(0) {}
};
struct Info_14090B990
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14090B990 tName;                          // 0x08

    Info_14090B990(int nSignature, int nType, Name_14090B990 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14090B990
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014090B990
void* sub_000000014090B990(int nOp, Storage_14090B990* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14090B990*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014090B990 : (void*)&sub_000000014090BD60;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14090B990*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14090B990*>(pDst) = Info_14090B990(sub_00000001405BA470(), sub_00000001405BA470(), Name_14090B990());
        return nullptr;
    }
    }
    return nullptr;
}
