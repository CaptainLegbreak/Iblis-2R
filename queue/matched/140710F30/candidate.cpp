struct Storage_0000000140711630;
struct Storage_140711630;
void* sub_0000000140711630(int nOp, Storage_140711630* pSrc, void* pDst);   // 0x0000000140711630

int sub_00000001406F5860();   // 0x00000001406F5860

struct Name_140710F30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140710F30() : pData(nullptr), nSize(0) {}
};
struct Info_140710F30
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140710F30 tName;                          // 0x08

    Info_140710F30(int nSignature, int nType, Name_140710F30 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140710F30
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140710F30
void* sub_0000000140710F30(int nOp, Storage_140710F30* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140710F30*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140710F30 : (void*)&sub_0000000140711630;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140710F30*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140710F30*>(pDst) = Info_140710F30(sub_00000001406F5860(), sub_00000001406F5860(), Name_140710F30());
        return nullptr;
    }
    }
    return nullptr;
}
