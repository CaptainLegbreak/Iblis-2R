int sub_00000001404D3A00();   // 0x00000001404D3A00

struct Name_1404D3210
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1404D3210() : pData(nullptr), nSize(0) {}
};
struct Info_1404D3210
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1404D3210 tName;                          // 0x08

    Info_1404D3210(int nSignature, int nType, Name_1404D3210 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1404D3210
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001404D3210
void* sub_00000001404D3210(int nOp, Storage_1404D3210* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1404D3210*>(pDst)->pfManager = (void*)&sub_00000001404D3210;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1404D3210*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1404D3210*>(pDst) = Info_1404D3210(sub_00000001404D3A00(), sub_00000001404D3A00(), Name_1404D3210());
        return nullptr;
    }
    }
    return nullptr;
}
