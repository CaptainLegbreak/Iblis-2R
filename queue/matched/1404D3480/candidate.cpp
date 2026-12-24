int sub_00000001404D38E0();   // 0x00000001404D38E0

struct Name_1404D3480
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1404D3480() : pData(nullptr), nSize(0) {}
};
struct Info_1404D3480
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1404D3480 tName;                          // 0x08

    Info_1404D3480(int nSignature, int nType, Name_1404D3480 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1404D3480
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001404D3480
void* sub_00000001404D3480(int nOp, Storage_1404D3480* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1404D3480*>(pDst)->pfManager = (void*)&sub_00000001404D3480;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1404D3480*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1404D3480*>(pDst) = Info_1404D3480(sub_00000001404D38E0(), sub_00000001404D38E0(), Name_1404D3480());
        return nullptr;
    }
    }
    return nullptr;
}
