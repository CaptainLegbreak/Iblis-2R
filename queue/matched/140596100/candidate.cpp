struct Storage_0000000140596560;
struct Storage_140596560;
void* sub_0000000140596560(int nOp, Storage_140596560* pSrc, void* pDst);   // 0x0000000140596560

int sub_000000014052CAA0();   // 0x000000014052CAA0

struct Name_140596100
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140596100() : pData(nullptr), nSize(0) {}
};
struct Info_140596100
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140596100 tName;                          // 0x08

    Info_140596100(int nSignature, int nType, Name_140596100 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140596100
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140596100
void* sub_0000000140596100(int nOp, Storage_140596100* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140596100*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140596100 : (void*)&sub_0000000140596560;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140596100*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140596100*>(pDst) = Info_140596100(sub_000000014052CAA0(), sub_000000014052CAA0(), Name_140596100());
        return nullptr;
    }
    }
    return nullptr;
}
