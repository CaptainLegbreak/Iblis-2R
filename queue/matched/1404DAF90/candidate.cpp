struct Storage_1404DB070;
void* sub_00000001404DB070(int nOp, Storage_1404DB070* pSrc, void* pDst);   // 0x00000001404DB070

int sub_00000001404D9B10();   // 0x00000001404D9B10

struct Name_1404DAF90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1404DAF90() : pData(nullptr), nSize(0) {}
};
struct Info_1404DAF90
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1404DAF90 tName;                          // 0x08

    Info_1404DAF90(int nSignature, int nType, Name_1404DAF90 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1404DAF90
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x00000001404DAF90
void* sub_00000001404DAF90(int nOp, Storage_1404DAF90* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1404DAF90*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001404DAF90 : (void*)&sub_00000001404DB070;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1404DAF90*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<char*>(pSrc->pFunctor) == *static_cast<char*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_1404DAF90*>(pDst) = Info_1404DAF90(sub_00000001404D9B10(), sub_00000001404D9B10(), Name_1404DAF90());
        return nullptr;
    }
    }
    return nullptr;
}
