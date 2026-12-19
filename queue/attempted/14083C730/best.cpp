struct Storage_000000014083C810;
void* sub_000000014083C810(int nOp, Storage_000000014083C810* pSrc, void* pDst);   // 0x000000014083C810

int sub_00000001408350C0();   // 0x00000001408350C0

struct Name_14083C730
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083C730() : pData(nullptr), nSize(0) {}
};
struct Info_14083C730
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083C730 tName;                          // 0x08

    Info_14083C730(int nSignature, int nType, Name_14083C730 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14083C730
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014083C730
void* sub_000000014083C730(int nOp, Storage_14083C730* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14083C730*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014083C730 : (void*)&sub_000000014083C810;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14083C730*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<int*>(pSrc->pFunctor) == *static_cast<int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14083C730*>(pDst) = Info_14083C730(sub_00000001408350C0(), sub_00000001408350C0(), Name_14083C730());
        return nullptr;
    }
    }
    return nullptr;
}
