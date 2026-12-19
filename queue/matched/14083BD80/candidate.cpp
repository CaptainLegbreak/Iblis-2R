struct Storage_000000014083CA90;
struct Storage_14083CA90;
void* sub_000000014083CA90(int nOp, Storage_14083CA90* pSrc, void* pDst);   // 0x000000014083CA90

int sub_000000014083D430();   // 0x000000014083D430

struct Name_14083BD80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083BD80() : pData(nullptr), nSize(0) {}
};
struct Info_14083BD80
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083BD80 tName;                          // 0x08

    Info_14083BD80(int nSignature, int nType, Name_14083BD80 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14083BD80
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014083BD80
void* sub_000000014083BD80(int nOp, Storage_14083BD80* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14083BD80*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014083BD80 : (void*)&sub_000000014083CA90;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14083BD80*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14083BD80*>(pDst) = Info_14083BD80(sub_000000014083D430(), sub_000000014083D430(), Name_14083BD80());
        return nullptr;
    }
    }
    return nullptr;
}
