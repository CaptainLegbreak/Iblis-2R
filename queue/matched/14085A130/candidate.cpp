struct Storage_000000014085B200;
struct Storage_14085B200;
void* sub_000000014085B200(int nOp, Storage_14085B200* pSrc, void* pDst);   // 0x000000014085B200

int sub_000000014085B400();   // 0x000000014085B400

struct Name_14085A130
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14085A130() : pData(nullptr), nSize(0) {}
};
struct Info_14085A130
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14085A130 tName;                          // 0x08

    Info_14085A130(int nSignature, int nType, Name_14085A130 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14085A130
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014085A130
void* sub_000000014085A130(int nOp, Storage_14085A130* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14085A130*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014085A130 : (void*)&sub_000000014085B200;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14085A130*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14085A130*>(pDst) = Info_14085A130(sub_000000014085B400(), sub_000000014085B400(), Name_14085A130());
        return nullptr;
    }
    }
    return nullptr;
}
