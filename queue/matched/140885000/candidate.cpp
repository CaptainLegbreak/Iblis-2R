struct Storage_00000001408857D0;
struct Storage_1408857D0;
void* sub_00000001408857D0(int nOp, Storage_1408857D0* pSrc, void* pDst);   // 0x00000001408857D0

int sub_00000001408830A0();   // 0x00000001408830A0

struct Name_140885000
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140885000() : pData(nullptr), nSize(0) {}
};
struct Info_140885000
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140885000 tName;                          // 0x08

    Info_140885000(int nSignature, int nType, Name_140885000 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140885000
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140885000
void* sub_0000000140885000(int nOp, Storage_140885000* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140885000*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140885000 : (void*)&sub_00000001408857D0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140885000*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140885000*>(pDst) = Info_140885000(sub_00000001408830A0(), sub_00000001408830A0(), Name_140885000());
        return nullptr;
    }
    }
    return nullptr;
}
