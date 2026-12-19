struct Storage_0000000140701BD0;
struct Storage_140701BD0;
void* sub_0000000140701BD0(int nOp, Storage_140701BD0* pSrc, void* pDst);   // 0x0000000140701BD0

int sub_0000000140701DD0();   // 0x0000000140701DD0

struct Name_140701240
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140701240() : pData(nullptr), nSize(0) {}
};
struct Info_140701240
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140701240 tName;                          // 0x08

    Info_140701240(int nSignature, int nType, Name_140701240 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140701240
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140701240
void* sub_0000000140701240(int nOp, Storage_140701240* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140701240*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140701240 : (void*)&sub_0000000140701BD0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140701240*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140701240*>(pDst) = Info_140701240(sub_0000000140701DD0(), sub_0000000140701DD0(), Name_140701240());
        return nullptr;
    }
    }
    return nullptr;
}
