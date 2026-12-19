struct Storage_00000001408CA820;
struct Storage_1408CA820;
void* sub_00000001408CA820(int nOp, Storage_1408CA820* pSrc, void* pDst);   // 0x00000001408CA820

int sub_000000014059ABB0();   // 0x000000014059ABB0

struct Name_1408CA740
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408CA740() : pData(nullptr), nSize(0) {}
};
struct Info_1408CA740
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408CA740 tName;                          // 0x08

    Info_1408CA740(int nSignature, int nType, Name_1408CA740 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1408CA740
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001408CA740
void* sub_00000001408CA740(int nOp, Storage_1408CA740* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1408CA740*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CA740 : (void*)&sub_00000001408CA820;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1408CA740*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1408CA740*>(pDst) = Info_1408CA740(sub_000000014059ABB0(), sub_000000014059ABB0(), Name_1408CA740());
        return nullptr;
    }
    }
    return nullptr;
}
