struct Storage_00000001405680D0;
struct Storage_1405680D0;
void* sub_00000001405680D0(int nOp, Storage_1405680D0* pSrc, void* pDst);   // 0x00000001405680D0

int sub_000000014056B880();   // 0x000000014056B880

struct Name_14055E540
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14055E540() : pData(nullptr), nSize(0) {}
};
struct Info_14055E540
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14055E540 tName;                          // 0x08

    Info_14055E540(int nSignature, int nType, Name_14055E540 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14055E540
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014055E540
void* sub_000000014055E540(int nOp, Storage_14055E540* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14055E540*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014055E540 : (void*)&sub_00000001405680D0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14055E540*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14055E540*>(pDst) = Info_14055E540(sub_000000014056B880(), sub_000000014056B880(), Name_14055E540());
        return nullptr;
    }
    }
    return nullptr;
}
