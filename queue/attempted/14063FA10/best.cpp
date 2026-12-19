struct Storage_000000014063FAF0;
void* sub_000000014063FAF0(int nOp, Storage_000000014063FAF0* pSrc, void* pDst);   // 0x000000014063FAF0

int sub_00000001406383D0();   // 0x00000001406383D0

struct Name_14063FA10
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063FA10() : pData(nullptr), nSize(0) {}
};
struct Info_14063FA10
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063FA10 tName;                          // 0x08

    Info_14063FA10(int nSignature, int nType, Name_14063FA10 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_14063FA10
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x000000014063FA10
void* sub_000000014063FA10(int nOp, Storage_14063FA10* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14063FA10*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014063FA10 : (void*)&sub_000000014063FAF0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14063FA10*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<char*>(pSrc->pFunctor) == *static_cast<char*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14063FA10*>(pDst) = Info_14063FA10(sub_00000001406383D0(), sub_00000001406383D0(), Name_14063FA10());
        return nullptr;
    }
    }
    return nullptr;
}
