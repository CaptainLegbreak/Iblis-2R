struct Storage_000000014085A620;
struct Storage_14085A620;
void* sub_000000014085A620(int nOp, Storage_14085A620* pSrc, void* pDst);   // 0x000000014085A620

int sub_0000000140844240();   // 0x0000000140844240

struct Name_14085A540
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14085A540() : pData(nullptr), nSize(0) {}
};
struct Info_14085A540
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14085A540 tName;                          // 0x08

    Info_14085A540(int nSignature, int nType, Name_14085A540 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14085A540
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014085A540
void* sub_000000014085A540(int nOp, Storage_14085A540* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14085A540*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014085A540 : (void*)&sub_000000014085A620;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14085A540*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14085A540*>(pDst) = Info_14085A540(sub_0000000140844240(), sub_0000000140844240(), Name_14085A540());
        return nullptr;
    }
    }
    return nullptr;
}
