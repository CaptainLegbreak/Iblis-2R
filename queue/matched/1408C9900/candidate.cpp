struct Storage_00000001408CC150;
struct Storage_1408CC150;
void* sub_00000001408CC150(int nOp, Storage_1408CC150* pSrc, void* pDst);   // 0x00000001408CC150

int sub_00000001408CCBA0();   // 0x00000001408CCBA0

struct Name_1408C9900
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C9900() : pData(nullptr), nSize(0) {}
};
struct Info_1408C9900
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C9900 tName;                          // 0x08

    Info_1408C9900(int nSignature, int nType, Name_1408C9900 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1408C9900
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001408C9900
void* sub_00000001408C9900(int nOp, Storage_1408C9900* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1408C9900*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C9900 : (void*)&sub_00000001408CC150;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1408C9900*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1408C9900*>(pDst) = Info_1408C9900(sub_00000001408CCBA0(), sub_00000001408CCBA0(), Name_1408C9900());
        return nullptr;
    }
    }
    return nullptr;
}
