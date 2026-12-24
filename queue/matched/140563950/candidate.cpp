struct Storage_140563A30;
void* sub_0000000140563A30(int nOp, Storage_140563A30* pSrc, void* pDst);   // 0x0000000140563A30

int sub_000000014052B580();   // 0x000000014052B580

struct Name_140563950
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140563950() : pData(nullptr), nSize(0) {}
};
struct Info_140563950
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140563950 tName;                          // 0x08

    Info_140563950(int nSignature, int nType, Name_140563950 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140563950
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140563950
void* sub_0000000140563950(int nOp, Storage_140563950* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140563950*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140563950 : (void*)&sub_0000000140563A30;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140563950*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<int*>(pSrc->pFunctor) == *static_cast<int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140563950*>(pDst) = Info_140563950(sub_000000014052B580(), sub_000000014052B580(), Name_140563950());
        return nullptr;
    }
    }
    return nullptr;
}
