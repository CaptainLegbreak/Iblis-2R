struct Storage_0000000140640520;
void* sub_0000000140640520(int nOp, Storage_0000000140640520* pSrc, void* pDst);   // 0x0000000140640520

int sub_00000001406385B0();   // 0x00000001406385B0

struct Name_140640440
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140640440() : pData(nullptr), nSize(0) {}
};
struct Info_140640440
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140640440 tName;                          // 0x08

    Info_140640440(int nSignature, int nType, Name_140640440 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140640440
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140640440
void* sub_0000000140640440(int nOp, Storage_140640440* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140640440*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140640440 : (void*)&sub_0000000140640520;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140640440*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140640440*>(pDst) = Info_140640440(sub_00000001406385B0(), sub_00000001406385B0(), Name_140640440());
        return nullptr;
    }
    }
    return nullptr;
}
