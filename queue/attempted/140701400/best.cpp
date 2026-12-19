struct Storage_00000001407014E0;
void* sub_00000001407014E0(int nOp, Storage_00000001407014E0* pSrc, void* pDst);   // 0x00000001407014E0

int sub_0000000140599C10();   // 0x0000000140599C10

struct Name_140701400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140701400() : pData(nullptr), nSize(0) {}
};
struct Info_140701400
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140701400 tName;                          // 0x08

    Info_140701400(int nSignature, int nType, Name_140701400 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140701400
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140701400
void* sub_0000000140701400(int nOp, Storage_140701400* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140701400*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140701400 : (void*)&sub_00000001407014E0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140701400*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140701400*>(pDst) = Info_140701400(sub_0000000140599C10(), sub_0000000140599C10(), Name_140701400());
        return nullptr;
    }
    }
    return nullptr;
}
